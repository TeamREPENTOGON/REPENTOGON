#include "Exception.h"
#include "HookSystem_private.h"
#include "mologie_detours.h"
#include "Log.h"
#include "SigScan.h"
#include <unordered_map>
#include <map>
#include <string>
#include <sstream>

#include "document.h"
#include "filereadstream.h"
#include "rapidjson.h"

#include "Zydis/Encoder.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

static std::map<std::string, FunctionDefinition*> s_internalNameToDefinition;

void ZHL::Init()
{
	static bool initialized = false;
	if(initialized) return;

	if(!FunctionHook_private::Init())
	{
		MessageBox(0, FunctionHook_private::GetLastError(), "Error", MB_ICONERROR);
		ExitProcess(1);
	}

	initialized = true;
}

//#define HOOK_LOG

static void Log(const char *format, ...)
{
	static FILE *hookLog = 0;
	if(!hookLog) fopen_s(&hookLog, "zhl.log", "w");

	va_list va;
	va_start(va, format);
	vfprintf(hookLog, format, va);
	fflush(hookLog);
	va_end(va);
}

template <size_t Size> static const char *ConvertToUniqueName(char (&dst)[Size], const char *name, const char *type)
{
	char tmp[256];
	strcpy_s(tmp, type);

	const char *p = tmp;
	if(p[0] == '.')
	{
		++p;
		if(p[0] == 'P' && p[1] == '8')
		{
			p += 2;
			while(p[0] && (p[0] != '@' || p[1] != '@')) ++p;
		}
	}

	sprintf_s(dst, "%s%s", name, p);
	return dst;
}

// ArgData

bool HookSystem::ArgData::IsRegister() const {
	return _size == 0;
}

bool HookSystem::ArgData::IsGPRegister() const {
	return IsRegister() && std::holds_alternative<GPRegisters>(_register);
}

bool HookSystem::ArgData::IsXMMRegister() const {
	return IsRegister() && std::holds_alternative<XMMRegisters>(_register);
}

//================================================================================
// Definition

static std::vector<Definition*> &Defs()
{
	static std::vector<Definition*> defs;
	return defs;
}

static std::unordered_map<std::string, Definition*> &DefsByName()
{
	static std::unordered_map<std::string, Definition*> defsByName;
	return defsByName;
}

static char g_defLastError[1024] = {0};
static std::vector<std::tuple<bool, const char*>> g_missing;

const char *Definition::GetLastError() {return g_defLastError;}

const std::vector<std::tuple<bool, const char*>>& Definition::GetMissing() {
	return g_missing;
}

void FunctionDefinition::SetName(const char *name, const char *type)
{
	ConvertToUniqueName(_name, name, type);
	ZHL::Log("[HOOKSYS] FunctionDefinition::SetName: %s -> %s\n", name, _name);
	strcpy_s(_shortName, name);
}

Definition::Definition(const char* sig) : _sig(sig) { }

bool Definition::Init()
{
	bool ok = true;
	SigScan::Init();

	for(Definition* definition: Defs())
	{
		if (!definition->Load()) {
			g_missing.push_back(std::make_tuple(definition->IsFunction(), definition->GetName()));
			ok = false;
		}
	}

	return ok;
}

void Definition::OfflineInit(std::vector<SigScanEntry>& result)
{
	SigScan::Init();

	for (Definition* definition: Defs())
	{
		const char* signature = definition->GetSignature();
		if (!strcmp(signature, ""))
			continue;

		SigScan scanner(signature);
		bool found = scanner.Scan(false, true, NULL);

		SigScanEntry entry;
		entry.name = definition->GetName();
		entry.signature = signature;
		entry.isFunction = definition->IsFunction();

		if (found) {
			entry.locations = scanner.GetAddresses();
		}

		result.push_back(std::move(entry));
	}
}

Definition *Definition::Find(const char *name)
{
	auto it = DefsByName().find(name);
	if(it != DefsByName().end())
		return (*it).second;
	else
		return NULL;
}

void Definition::Add(const char *name, const char internalName[HookSystem::FUNCTION_INTERNAL_NAME_MAX_LEN],
	Definition *def)
{
	Defs().push_back(def);
	DefsByName().insert(std::pair<std::string, Definition*>(name, def));

	if (!strcmp(internalName, ""))
		return;

	std::string asString(internalName);
	auto iter = s_internalNameToDefinition.find(asString);

	if (iter != s_internalNameToDefinition.end()) {
		ZHL::Throw<std::runtime_error>("Error while adding definition for function"
			"%s: internal name %s already in use\n", name, internalName);
	}

	s_internalNameToDefinition[asString] = dynamic_cast<FunctionDefinition*>(def);
}

//================================================================================
// VariableDefinition

VariableDefinition::VariableDefinition(const char *name, const char *sig, void *outvar) :
	Definition(sig),
	_name(name),
	_outVar(outvar)
{
	Add(_name, "", this);
}

int VariableDefinition::Load()
{
	SigScan sig(_sig);
	if(!sig.Scan())
	{
		sprintf_s(g_defLastError, "Failed to find value for variable %s, address could not be found", _name);
		return 0;
	}

	if(sig.GetMatchCount() == 0)
	{
		sprintf_s(g_defLastError, "Failed to find address for variable %s, no capture in input signature", _name);
		return 0;
	}

	const SigScan::Match &m = sig.GetMatch();
	memcpy(_outVar, m.address, m.length);

	ZHL::Log("[HOOKSYS] Found value for %s:", _name);
	for(int i=0 ; i<m.length ; ++i) ZHL::Log(" %02x", ((unsigned char*)_outVar)[i]);
	ZHL::Log("\n");

	return 1;
}

const char* VariableDefinition::GetName() const {
	return _name;
}

bool VariableDefinition::IsFunction() const {
	return false;
}

//================================================================================
// FunctionDefinition

FunctionDefinition::FunctionDefinition(const char *name,
	const char internalName[HookSystem::FUNCTION_INTERNAL_NAME_MAX_LEN], const type_info &type,
	const char *sig, const HookSystem::ArgData *argdata, int nArgs,
	unsigned int flags, void **outfunc, bool canHook) :
	Definition(sig),
	_argdata(argdata),
	_nArgs(nArgs),
	_flags(flags),
	_outFunc(outfunc),
	_canHook(canHook)
{
	ZHL::Log("[HOOKSYS] Adding function %s\n", name);
	SetName(name, type.raw_name());
	ZHL::Log("[HOOKSYS] Set function name %s\n", _name);
	Add(_name, internalName, this);
	ZHL::Log("[HOOKSYS] Added function %s\n", _name);
}

FunctionDefinition::FunctionDefinition(const char* name,
	const char internalName[HookSystem::FUNCTION_INTERNAL_NAME_MAX_LEN], const type_info& type,
	void* addr, const HookSystem::ArgData* argdata, int nArgs,
	unsigned int flags, void** outfunc, bool canHook) :
	Definition(""),
	_address(addr),
	_argdata(argdata),
	_nArgs(nArgs),
	_flags(flags),
	_outFunc(outfunc),
	_canHook(canHook)
{
	SetName(name, type.raw_name());
	Add(_name, internalName, this);
}

FunctionDefinition* FunctionDefinition::Find(const char* name, const type_info& type) {
	char uniqueName[256] = { '\0' };
	ConvertToUniqueName(uniqueName, name, type.raw_name());

	auto iter = DefsByName().find(uniqueName);
	if (iter == DefsByName().end()) {
		return nullptr;
	} else {
		return static_cast<FunctionDefinition*>(iter->second);
	}
}

FunctionDefinition* FunctionDefinition::FindByInternalName(const char* name) {
	std::string asString(name);
	auto iter = s_internalNameToDefinition.find(asString);
	if (iter != s_internalNameToDefinition.end()) {
		return iter->second;
	} else {
		return nullptr;
	}
}

int FunctionDefinition::Load()
{
	if (!_address) {
		// There should be no instance where this isn't set but just in case
		if (_sig) {
			SigScan sig(_sig);
			if (!sig.Scan())
			{
				sprintf_s(g_defLastError, "Failed to find address for function %s", _name);
				return 0;
			}

			_address = sig.GetAddress<void*>();
			*_outFunc = _address;
			ZHL::Log("[HOOKSYS] Found address for %s: %08x, dist %d\n", _name, (unsigned int)_address, sig.GetDistance());
		}
		else {
			sprintf_s(g_defLastError, "No signature or addresss defined for function %s", _name);
			return 0;
		}
	}
	else {
		*_outFunc = _address;
		ZHL::Log("[HOOKSYS] Address for %s already defined or manually specified: %08x\n", _name, (unsigned int)_address);
	}

	return 1;
}

const char* FunctionDefinition::GetName() const {
	return _name;
}

bool FunctionDefinition::IsFunction() const {
	return true;
}

void FunctionDefinition::UpdateHooksStateFromJSON(const char* json) {
	FILE* file = fopen(json, "rb");
	if (!file) {
		ZHL::Log("[WARN] Unable to open hooks json file %s\n", json);
		return;
	}

	char buffer[4096];
	rapidjson::FileReadStream stream(file, buffer, sizeof(buffer));
	rapidjson::Document document;
	document.ParseStream(stream);

	if (!document.IsArray()) {
		ZHL::Log("[ERROR] Malformed hooks json file: top value is not an array\n");
		fclose(file);
		return;
	}

	auto const& jsonHooks = document.GetArray();
	for (int i = 0; i < jsonHooks.Size(); ++i) {
		auto const& hook = jsonHooks[i];
		if (!hook.HasMember("function")) {
			ZHL::Log("[ERROR] Skipping %d-th object in hooks json file: no function field\n", i);
			continue;
		}

		if (!hook.HasMember("hook")) {
			ZHL::Log("[ERROR] Skipping %d-th object in hooks json file: no hook field\n", i);
			continue;
		}

		std::string fullName = "unk";
		if (hook.HasMember("fullName")) {
			fullName = hook["fullName"].GetString();
		}
		const char* name = hook["function"].GetString();
		const char* canHookStr = hook["hook"].GetString();

		Definition* definition = FunctionDefinition::FindByInternalName(name);
		if (!definition) {
			ZHL::Log("[ERROR] Skipping %d-th object in hooks json file: no definition for function %s\n", i, name);
			continue;
		}

		if (!definition->IsFunction()) {
			ZHL::Log("[ERROR] Skipping %d-th object in hooks json file: definition %s is not a function\n", i, name);
			continue;
		}

		FunctionDefinition* asFunction = dynamic_cast<FunctionDefinition*>(definition);
		bool canHook = false;
		if (!strcmp(canHookStr, "yes") || !strcmp(canHookStr, "1")) {
			ZHL::Log("[INFO] Enabling hooks on %s (internal name %s)\n", fullName.c_str(), name);
			asFunction->SetCanHook(true);
		} else if (!strcmp(canHookStr, "no") || !strcmp(canHookStr, "0")) {
			ZHL::Log("[INFO] Disabling hooks on %s (internal name %s)\n", fullName.c_str(), name);
			asFunction->SetCanHook(false);
		} else {
			ZHL::Log("[ERROR] Skipping %d-th object in hooks json file: invalid hook value %s", i, canHookStr);
		}
	}

	fclose(file);
}

//================================================================================
// FunctionHook

#ifdef HOOK_LOG
static FILE *g_hookLog = NULL;
#endif

static std::multimap<int, FunctionHook_private*, std::greater<int>> &FuncHooks()
{
	static std::multimap<int, FunctionHook_private*, std::greater<int>> funcHooks;
	return funcHooks;
}

static char g_hookLastError[1024] = {0};

const char *FunctionHook_private::GetLastError() {return g_hookLastError;}

void FunctionHook_private::SetName(const char *name, const char *type)
{
	ConvertToUniqueName(_name, name, type);
	ZHL::Log("[HOOKSYS] FunctionHook_private::SetName %s -> %s\n", name, _name);
	strcpy_s(_shortName, name);
}

int FunctionHook_private::Init()
{
	for(auto it = FuncHooks().begin() ; it != FuncHooks().end() ; ++it)
	{
		if(!it->second->Install()) return 0;
	}
	return 1;
}

void FunctionHook_private::Add(FunctionHook_private *hook)
{
	FuncHooks().insert(std::pair<int, FunctionHook_private*>(hook->_priority, hook));
}

#define P(x) *(ptr++) = (x)
#define PS(x) *(((unsigned short*&)ptr)++) = (x)
#define PL(x) *(((unsigned int*&)ptr)++) = (x)

FunctionHook_private::~FunctionHook_private()
{
	if(_detour)
		delete (MologieDetours::Detour<void*>*)_detour;
}

unsigned char* FunctionHook_private::Push(HookSystem::GPRegisters reg, unsigned char* text) {
	*text = 0x50 + reg;
	++text;
	return text;
}

unsigned char* FunctionHook_private::Pop(HookSystem::GPRegisters reg, unsigned char* text) {
	*text = 0x58 + reg;
	++text;
	return text;
}

unsigned char* FunctionHook_private::Mov(HookSystem::GPRegisters dst, HookSystem::GPRegisters src, unsigned char* text) {
	*text = 0x89;
	++text;
	*text = 0xC0 | src << 3 | dst;
	++text;
	return text;
}

unsigned char* FunctionHook_private::Ret(unsigned short size, unsigned char* ptr) {
	if (size == 0) {
		*ptr = 0xC3;
		ptr++;
	}
	else {
		*ptr = 0xC2;
		ptr++;
		*(unsigned short*)ptr = size;
		ptr += 2;
	}

	return ptr;
}

unsigned char* FunctionHook_private::IncrESP(unsigned char size, unsigned char* text) {
	if (size == 0) {
		return text;
	}

	*text = 0x83;
	text++;
	*text = 0xC4;
	text++;
	*text = size;
	text++;

	return text;
}

unsigned char* FunctionHook_private::DecrESP(unsigned char size, unsigned char* text) {
	if (size == 0) {
		return text;
	}

	*text = 0x83;
	text++;
	*text = 0xEC;
	text++;
	*text = size;
	text++;

	return text;
}

unsigned char* FunctionHook_private::Push(HookSystem::XMMRegisters reg, unsigned char* text) {
	text = DecrESP(16, text);

	// movups [esp], reg
	*text = 0x0F;
	++text;
	*text = 0x11;
	++text;
	*text = 0x04 | reg << 3;
	++text;
	*text = 0x24;
	++text;

	return text;
}

unsigned char* FunctionHook_private::Pop(HookSystem::XMMRegisters reg, unsigned char* text) {
	// movups reg, [esp]
	*text = 0x0F;
	++text;
	*text = 0x10;
	++text;
	*text = 0x04 | reg << 3;
	++text;
	*text = 0x24;
	++text;

	return IncrESP(16, text);
}

unsigned char* FunctionHook_private::EmitPrologue(FunctionDefinition const* def, bool preserveXMM, unsigned char* ptr) {
	using namespace HookSystem;
	ptr = Push(EBP, ptr);
	ptr = Mov(EBP, ESP, ptr);

	/// Preserve registers

	// If the function doesn't return a value, eax must be preserved
	if (def->IsVoid()) {
		ptr = Push(EAX, ptr);
	}

	// If the function needs less than 32 bits to return a value, or if the function doesn't return anything preserve edx
	if (!def->IsLongLong() || def->IsVoid()) {
		ptr = Push(EDX, ptr);
	}

	// Preserve ebx, ecx, edi, esi in all cases
	ptr = Push(EBX, ptr);
	ptr = Push(ECX, ptr);
	ptr = Push(EDI, ptr);
	ptr = Push(ESI, ptr);

	// Preserve xmm0-xmm7 around the hook
	if (preserveXMM) {
		ptr = Push(XMM0, ptr);
		ptr = Push(XMM1, ptr);
		ptr = Push(XMM2, ptr);
		ptr = Push(XMM3, ptr);
		ptr = Push(XMM4, ptr);
		ptr = Push(XMM5, ptr);
		ptr = Push(XMM6, ptr);
		ptr = Push(XMM7, ptr);
	}

	return ptr;
}

unsigned char* FunctionHook_private::EmitEpilogue(FunctionDefinition const* def, bool preserveXMM, unsigned char stackPos, unsigned char* ptr) {
	using namespace HookSystem;

	if (preserveXMM) {
		ptr = Pop(XMM7, ptr);
		ptr = Pop(XMM6, ptr);
		ptr = Pop(XMM5, ptr);
		ptr = Pop(XMM4, ptr);
		ptr = Pop(XMM3, ptr);
		ptr = Pop(XMM2, ptr);
		ptr = Pop(XMM1, ptr);
		ptr = Pop(XMM0, ptr);
	}

	ptr = Pop(ESI, ptr);
	ptr = Pop(EDI, ptr);
	ptr = Pop(ECX, ptr);
	ptr = Pop(EBX, ptr);

	if (!def->IsLongLong() || def->IsVoid()) {
		ptr = Pop(EDX, ptr);
	}

	if (def->IsVoid()) {
		ptr = Pop(EAX, ptr);
	}

	ptr = Mov(ESP, EBP, ptr);
	ptr = Pop(EBP, ptr);

	// If the function is **callee** cleanup, clean the stack
	if (stackPos > 0 && !def->NeedsCallerCleanup()) {
		ptr = Ret(stackPos, ptr);
	}
	else {
		ptr = Ret(0, ptr);
	}

	return ptr;
}

int FunctionHook_private::Install()
{
	using namespace HookSystem;
	ZHL::Log("[HOOKSYS] Installing hook for function %s\n", _name);

	FunctionDefinition* def = dynamic_cast<FunctionDefinition*>(Definition::Find(_name));
	if (!def)
	{
		sprintf_s(g_hookLastError, "Failed to install hook for %s: function not found", _name);
		return 0;
	}

	if (!def->CanHook())
		return 1;

	const HookSystem::ArgData* args = def->GetArgData();
	int argc = def->GetArgCount();

	/// Create the hook caller.
	/// _internalHook will contain the code that will call the hook and place the
	/// arguments on the stack, minus the this pointer, if any (in ecx).
	/// Detours will be used to redirect the original function to the hook caller.

	unsigned char* ptr = _internalHook;
	ptr = EmitPrologue(def, true, ptr);

	/// Call the hook

	// Compute the size of the stack. Stack arguments must be pushed in reverse order
	// so we need to find the "bottom" of the call stack for the active frame.
	uint8_t stackPos = 8;  // Start at 8 because we need to ignore the ebp that was saved in the prologue
							// and we need to ignore the return address below.
	for (int i = 0; i < argc; ++i) {
		if (!args[i].IsRegister()) {
			uint8_t orig = stackPos;
			stackPos += 4 * (uint8_t)args[i]._size;

			if (stackPos <= orig) {
				std::ostringstream str;
				str << "[FATAL] Function " << _name << " takes more than 255 bytes on the stack" << std::endl;
				throw std::runtime_error(str.str());
			}
		}
	}

	// Position of the next stack argument
	uint8_t k = stackPos;

	// Number of bytes pushed on the stack to call the hook
	// This may be different than the amount pushed on the stack to call
	// the original function as function parameters are also pushed on
	// the stack when calling the hook.
	uint32_t pushed = 0;

	// Arguments in registers are moved on the stack, arguments on the stack are pushed on the stack
	// Iterate in reverse order as arguments need to be pushed in reverse order.
	// Farthest argument of the call to the original function must be pushed first.
	for (int i = argc - 1; i >= 0; --i) {
		/* if (i == 0 && def->IsThiscall()) {
			continue; // Just assume "this" is already in the appropriate register
		} */

		HookSystem::ArgData const& data = args[i];
		// Arg passed in register, push it onto the stack
		if (data.IsRegister()) {
			if (data.IsGPRegister()) {
				HookSystem::GPRegisters reg = std::get<HookSystem::GPRegisters>(data._register);
				ptr = Push(reg, ptr);
			}
			else {
				HookSystem::XMMRegisters reg = std::get<HookSystem::XMMRegisters>(data._register);
				// With GP registers push decrements the stack pointer and writes the value at
				// the new position of the stack pointer. With XMM registers, decrement the stack
				// pointer and movd from the XMM register into the position of the stack pointer

				ptr = DecrESP(4, ptr);
				// movd [esp], xmmX
				P(0x66); P(0x0F); P(0x7E); P(reg << 3 | GPRegisters::ESP); P(0x24);
			}

			pushed += 4;
		}
		else {
			for (size_t j = 0; j < data._size; ++j) {
				// push dword ptr ss:[ebp+8+k]
				k -= 4;
				P(0xFF); P(0x75); P(k);
			}

			pushed += 4 * data._size;
		}
	}

	// Call the hook
	// Offset = target - offset of next instruction
	// offset of next instruction = (ptr + 5)
	// (5 is the length of a relative jump instruction)
	int offset = (unsigned int)_hook - (unsigned int)ptr - 5;
	P(0xE8); PL(offset);

	// If the function needs caller cleanup, we clean the stack
	if (def->NeedsCallerCleanup() && pushed > 0) {
		ptr = IncrESP(pushed, ptr); // add esp, pushed
		// Use pushed because the hook takes everything on the stack
	}

	/// Clean after the hook has been called
	// Use stackPos - 8 because the calling convention may not have passed all arguments on the stack
	ptr = EmitEpilogue(def, true, stackPos - 8, ptr);

	DWORD oldProtect = 0;
	_hSize = ptr - _internalHook;
	VirtualProtect(_internalHook, _hSize, PAGE_EXECUTE_READWRITE, &oldProtect);

	/// Detour the original function

	try {
		_detour = new MologieDetours::Detour<void*>(def->GetAddress(), _internalHook);
	}
	catch (MologieDetours::DetourException& e) {
		sprintf_s(g_hookLastError, "Failed to install hook for %s: %s", _name, e.what());
		return 0;
	}

	/// Call the original function

	void* originalFunction = _detour->GetOriginalFunction();

	ptr = _internalSuper;

	ptr = EmitPrologue(def, false, ptr);

	// Start at 8 to ignore the prologue and return address
	stackPos = 8;

	// Compute the amount of stack space used for super.
	// All parameters are assumed to be on the stack.
	for (int i = 0; i < argc; ++i) {
		if (args[i].IsRegister()) {
			// Skip "this", already in ecx, not on the stack
			/* if (i == 0 && def->IsThiscall()) {
				continue;
			} */

			stackPos += 4;
		}
		else {
			stackPos += 4 * (uint8_t)args[i]._size;
		}
	}

	/// Place function parameters in their appropriate location

	k = stackPos;
	pushed = 0;
	// Iterate in reverse order as arguments need to be pushed on the stack in reverse order
	for (int i = argc - 1; i >= 0; --i) {
		HookSystem::ArgData const& data = args[i];

		// Thiscall function, "this" parameter -> do nothing, this is already in ecx
		/* if (i == 0 && def->IsThiscall()) {
			continue;
		} */

		// All arguments of super are on the stack, retrieve them and put them in the appropriate place
		if (data.IsRegister()) {
			k -= 4;
			if (data.IsGPRegister()) {
				// mov reg, [ebp + k]
				P(0x8B); /* Mod R/M = b(01 reg 101) */ P(0x45 | std::get<GPRegisters>(data._register) << 3); P(k);
			}
			else {
				// movd reg, [ebp + k]
				P(0x66); P(0x0F); P(0x6E); /* Mod R/M = b(01 reg 101) */ P(0x45 | std::get<XMMRegisters>(data._register) << 3); P(k);
			}
		}
		else {
			for (size_t j = 0; j < data._size; ++j) {
				// push [ebp + k]
				k -= 4;
				P(0xFF); P(0x75); P(k);
				pushed += 4;
			}
		}
	}

	/// Call original function

	int diff = (unsigned int)originalFunction - (unsigned int)ptr - 5;
	// call originalFunction
	P(0xE8); PL(diff);

	if (def->NeedsCallerCleanup() && pushed > 0) {
		ptr = IncrESP(pushed, ptr);
		// Use pushed because the super function may not take everything on the stack
	}

	// Use stackPos - 8 because the trampoline takes everything on the stack
	ptr = EmitEpilogue(def, false, stackPos - 8, ptr);

	_sSize = ptr - _internalSuper;
	VirtualProtect(_internalSuper, _sSize, PAGE_EXECUTE_READWRITE, &oldProtect);

	*_outInternalSuper = _internalSuper;

	ZHL::Log("[HOOKSYS] Successfully hooked function %s\n", _name);

	return 1;
}

/* int FunctionHook_private::Install()
{
	FunctionDefinition *def = dynamic_cast<FunctionDefinition*>(Definition::Find(_name)); // function definition
	if(!def)
	{
		sprintf_s(g_hookLastError, "Failed to install hook for %s: Function not found", _name);
		return 0;
	}

	struct ArgData
	{
		char r;
		char s;
	};

	const ArgData *argd = (const ArgData*)def->GetArgData();
	int argc = def->GetArgCount();
	unsigned char *ptr;
	int stackPos;
	int k;
	DWORD oldProtect;

	//==================================================
	// Internal hook
	// Converts userpurge to thiscall to call the user
	// defined hook
	ptr = _internalHook;

	// Prologue
	P(0x55);					// push ebp
	P(0x89); P(0xe5);			// mov ebp, esp

	// Compute stack size
	stackPos = 8;
	for(int i=0 ; i<argc ; ++i)
	{
		if(argd[i].r < 0)
			stackPos += 4 * argd[i].s;
	}

	// Push general purpose registers
	if(def->IsVoid() || !def->IsLongLong())
		P(0x52);	// push edx
	if(def->IsVoid())
		P(0x50);	// push eax
	P(0x51);	// push ecx
	P(0x53);	// push ebx
	P(0x56);	// push esi
	P(0x57);	// push edi

	// Copy arguments to their appropriate location
	k = stackPos;
	for(int i=argc-1 ; i>=0 ; --i)
	{
		if(def->IsThiscall() && i == 0)
		{
			// special case: this (shouldn't be pushed to the stack but copied to ecx)
			if(argd[i].r >= 0)
			{
				if(argd[i].r != 1) // no need to do mov ecx, ecx
				{
					P(0x89); P(0xc1 | ((argd[i].r & 7) << 3));	// mov ecx, XXX
				}
			}
			else
			{
				k -= 4;
				P(0x8b); P(0x4d); P(k);							// mov ecx, [ebp+8+4*X]
			}
		}
		else
		{
			if(argd[i].r >= 0)
			{
				P(0x50 + argd[i].r);							// push XXX
			}
			else
			{
				for(int j=0 ; j<argd[i].s ; ++j)
				{
					k -= 4;
					P(0xff); P(0x75); P(k);						// push [ebp+8+4*X]
				}
			}
		}
	}

	// Call the hook
	P(0xE8); PL((unsigned int)_hook - (unsigned int)ptr - 4);	// call _hook
	if (stackPos > 8 && def->NeedsCallerCleanup()) {
		P(0x81);
		P(0xC4);
		PL(stackPos - 8);
	}

	// Restore all saved registers
	P(0x5f);	// pop edi
	P(0x5e);	// pop esi
	P(0x5b);	// pop ebx
	P(0x59);	// pop ecx
	if(def->IsVoid())
		P(0x58);	// pop eax
	if(def->IsVoid() || !def->IsLongLong())
		P(0x5a);	// pop edx

	// Epilogue
	P(0x89); P(0xec);				// mov esp, ebp
	P(0x5d);						// pop ebp
	if(stackPos > 8 && !def->NeedsCallerCleanup())
	{
		P(0xc2); PS(stackPos - 8);	// ret 4*N
	}
	else
		P(0xc3);					// ret

	_hSize = ptr - _internalHook;
	VirtualProtect(_internalHook, _hSize, PAGE_EXECUTE_READWRITE, &oldProtect);

	// Install the hook with MologieDetours
	try
	{
		_detour = new MologieDetours::Detour<void*>(def->GetAddress(), _internalHook);
	}
	catch(MologieDetours::DetourException &e)
	{
		sprintf_s(g_hookLastError, "Failed to install hook for %s: %s", _name, e.what());
		return 0;
	}
	void *original = ((MologieDetours::Detour<void*>*)_detour)->GetOriginalFunction();

	//==================================================
	// Internal super
	// Converts thiscall to userpurge to call the
	// original function from the user defined hook
	ptr = _internalSuper;

	// Prologue
	P(0x55);					// push ebp
	P(0x89); P(0xe5);			// mov ebp, esp

	// Push general purpose registers
	if(def->IsVoid() || !def->IsLongLong())
		P(0x52);	// push edx
	if(def->IsVoid())
		P(0x50);	// push eax
	P(0x51);	// push ecx
	P(0x53);	// push ebx
	P(0x56);	// push esi
	P(0x57);	// push edi

	// Copy arguments to their appropriate location
	stackPos = 8;
	for(int i=0 ; i<argc ; ++i)
	{
		if(!def->IsThiscall() || i != 0)
			stackPos += 4 * argd[i].s;
	}

	// Stack arguments first
	int sizePushed = 0;
	k = stackPos;
	for(int i=argc-1 ; i>=0 ; --i)
	{
		if(def->IsThiscall() && i == 0)
		{
			if(argd[i].r < 0)
			{
				// special case: this (shouldn't be taken from the stack but copied from ecx)
				P(0x51);								// push ecx
				sizePushed += 4;
			}
		}
		else
		{
			if(argd[i].r < 0)
			{
				for(int j=0 ; j<argd[i].s ; ++j)
				{
					k -= 4;
					P(0xff); P(0x75); P(k);				// push [ebp+8+4*X]
					sizePushed += 4;
				}
			}
			else
				k -= 4 * argd[i].s;
		}
	}

	// Now register based arguments
	k = 8;
	for(int i=0 ; i<argc ; ++i)
	{
		if(def->IsThiscall() && i == 0)
		{
			// special case: this (shouldn't be taken from the stack but copied from ecx)
			if(argd[i].r >= 0 && argd[i].r != 1) // no need to do mov ecx, ecx
			{
				P(0x89); P(0xc8 | (argd[i].r & 7));		// mov XXX, ecx
			}
		}
		else
		{
			if(argd[i].r >= 0)
			{
				P(0x8b); P(0x45 | ((argd[i].r & 7)<<3));
				P(k);							// mov XXX, [ebp+8+4*X]
			}
			k += 4 * argd[i].s;
		}
	}

	// Call the original function
	P(0xE8); PL((unsigned int)original - (unsigned int)ptr - 4);	// call original

	// If the function requires caller cleanup, increment the stack pointer here
	if(def->NeedsCallerCleanup())
	{
		if(sizePushed < 128)	{ P(0x83); P(0xc4); P(sizePushed); }	// add esp, N8
		else					{ P(0x81); P(0xc4); PL(sizePushed); }	// add esp, N32
	}

	// Pop general purpose registers
	P(0x5f);	// pop edi
	P(0x5e);	// pop esi
	P(0x5b);	// pop ebx
	P(0x59);	// pop ecx
	if(def->IsVoid())
		P(0x58);	// pop eax
	if(def->IsVoid() || !def->IsLongLong())
		P(0x5a);	// pop edx

	// Epilogue
	P(0x89); P(0xec);				// mov esp, ebp
	P(0x5d);						// pop ebp
	if(stackPos > 8 && !def->NeedsCallerCleanup())
	{
		P(0xc2); PS(stackPos - 8);	// ret 4*N
	}
	else
		P(0xc3);					// ret

	_sSize = ptr - _internalSuper;
	VirtualProtect(_internalSuper, _sSize, PAGE_EXECUTE_READWRITE, &oldProtect);

	// Set the external reference to internalSuper so it can be used inside the user defined hook
	*_outInternalSuper = _internalSuper;

	Log("Successfully hooked function %s\n", _name);

#ifdef HOOK_LOG
	if(!g_hookLog) g_hookLog = fopen("hooks.log", "w");

	Log("%s\ninternalHook:\n", _name);
	for(unsigned int i=0 ; i<_hSize ; ++i)
		Log("%02x ", _internalHook[i]);

	Log("\ninternalSuper:\n", _name);

	for(unsigned int i=0 ; i<_sSize ; ++i)
		Log("%02x ", _internalSuper[i]);

	Log("\n\n");
#endif

	return 1;
} */

//================================================================================
// FunctionHook

void FunctionHook::Add(const char *name, const type_info &type, void *hook, void **outInternalSuper, int priority)
{
	new FunctionHook_private(name, type, hook, outInternalSuper, priority);
}

void FunctionHookCustom::Add(const char* name, const type_info& type, void* hook, void** outInternalSuper, int priority)
{
	new FunctionHookCustom_private(name, type, hook, outInternalSuper, priority);
}

//================================================================================
// FunctionHook

int FunctionHookCustom_private::Install() {
	FunctionDefinition* def = dynamic_cast<FunctionDefinition*>(Definition::Find(_name)); // function definition
	if (!def)
	{
		sprintf_s(g_hookLastError, "Failed to install hook for %s: Function not found", _name);
		return 0;
	}

	if (!def->CanHook())
		return 1;

	struct ArgData
	{
		char r;
		char s;
	};

	const ArgData* argd = (const ArgData*)def->GetArgData();
	int argc = def->GetArgCount();
	unsigned char* ptr;
	int stackPos;
	int k;
	DWORD oldProtect;

	//==================================================
	// Internal hook
	ptr = _internalHook;

	// Prologue
	P(0x55);					// push ebp
	P(0x89); P(0xe5);			// mov ebp, esp

	// In original this only computes how many bytes are pushed on the stack.
	// As the hook needs to be called with a cdecl style convention, all arguments
	// are pushed on the stack regardless in this case.
	stackPos = 8;
	for (int i = 0; i < argc; ++i) {
		stackPos += 4 * argd[i].s;
	}

	// Push general purpose registers
	if (def->IsVoid() || !def->IsLongLong())
		P(0x52);	// push edx
	if (def->IsVoid())
		P(0x50);	// push eax
	P(0x51);	// push ecx
	P(0x53);	// push ebx
	P(0x56);	// push esi
	P(0x57);	// push edi

	// Copy arguments to their appropriate location
	k = stackPos;
	for (int i = argc - 1; i >= 0; --i) {
		// Removed the case where the function is thiscall.
		// The calling convention bug cannot occur on thiscall functions.
		if (argd[i].r >= 0)
		{
			P(0x50 + argd[i].r);							// push XXX
		}
		else
		{
			for (int j = 0; j < argd[i].s; ++j)
			{
				k -= 4;
				P(0xff); P(0x75); P(k);						// push [ebp+8+4*X]
			}
		}
	}

	// Call the hook
	P(0xE8); PL((unsigned int)_hook - (unsigned int)ptr - 4);	// call _hook
	if (stackPos > 8 && def->NeedsCallerCleanup()) {
		P(0x81);
		P(0xC4);
		PL(stackPos - 8);
	}

	// Restore all saved registers
	P(0x5f);	// pop edi
	P(0x5e);	// pop esi
	P(0x5b);	// pop ebx
	P(0x59);	// pop ecx
	if (def->IsVoid())
		P(0x58);	// pop eax
	if (def->IsVoid() || !def->IsLongLong())
		P(0x5a);	// pop edx

	// Epilogue
	P(0x89); P(0xec);				// mov esp, ebp
	P(0x5d);						// pop ebp
	if (stackPos > 8 && !def->NeedsCallerCleanup())
	{
		P(0xc2); PS(stackPos - 8);	// ret 4*N
	}
	else
		P(0xc3);					// ret

	_hSize = ptr - _internalHook;
	VirtualProtect(_internalHook, _hSize, PAGE_EXECUTE_READWRITE, &oldProtect);

	// Install the hook with MologieDetours
	try
	{
		_detour = new MologieDetours::Detour<void*>(def->GetAddress(), _internalHook);
	}
	catch (MologieDetours::DetourException& e)
	{
		sprintf_s(g_hookLastError, "Failed to install hook for %s: %s", _name, e.what());
		return 0;
	}
	void* original = ((MologieDetours::Detour<void*>*)_detour)->GetOriginalFunction();

	//==================================================
	// Internal super
	ptr = _internalSuper;

	// Prologue
	P(0x55);					// push ebp
	P(0x89); P(0xe5);			// mov ebp, esp

	// Push general purpose registers
	if (def->IsVoid() || !def->IsLongLong())
		P(0x52);	// push edx
	if (def->IsVoid())
		P(0x50);	// push eax
	P(0x51);	// push ecx
	P(0x53);	// push ebx
	P(0x56);	// push esi
	P(0x57);	// push edi

	// In the original version, this would perform a check for thiscall
	// In this version it is not necessary because thiscall functions don't
	// suffer from the same problem.
	stackPos = 8;
	for (int i = 0; i < argc; ++i)
		stackPos += 4 * argd[i].s;

	// Stack arguments first
	int sizePushed = 0;
	k = stackPos;
	for (int i = argc - 1; i >= 0; --i)
	{
		if (argd[i].r < 0)
		{
			for (int j = 0; j < argd[i].s; ++j)
			{
				k -= 4;
				P(0xff); P(0x75); P(k);				// push [ebp+8+4*X]
				sizePushed += 4;
			}
		}
		else
			k -= 4 * argd[i].s;
	}

	// Now register based arguments
	k = 8;
	for (int i = 0; i < argc; ++i)
	{
		if (argd[i].r >= 0)
		{
			P(0x8b); P(0x45 | ((argd[i].r & 7) << 3));
			P(k);							// mov XXX, [ebp+8+4*X]
		}
		k += 4 * argd[i].s;
	}

	// Call the original function
	P(0xE8); PL((unsigned int)original - (unsigned int)ptr - 4);	// call original

	// If the function requires caller cleanup, increment the stack pointer here
	if (def->NeedsCallerCleanup())
	{
		if (sizePushed < 128) { P(0x83); P(0xc4); P(sizePushed); }	// add esp, N8
		else { P(0x81); P(0xc4); PL(sizePushed); }	// add esp, N32
	}

	// Pop general purpose registers
	P(0x5f);	// pop edi
	P(0x5e);	// pop esi
	P(0x5b);	// pop ebx
	P(0x59);	// pop ecx
	if (def->IsVoid())
		P(0x58);	// pop eax
	if (def->IsVoid() || !def->IsLongLong())
		P(0x5a);	// pop edx

	// Epilogue
	P(0x89); P(0xec);				// mov esp, ebp
	P(0x5d);						// pop ebp
	if (stackPos > 8 && !def->NeedsCallerCleanup())
	{
		P(0xc2); PS(stackPos - 8);	// ret 4*N
	}
	else
		P(0xc3);					// ret

	_sSize = ptr - _internalSuper;
	VirtualProtect(_internalSuper, _sSize, PAGE_EXECUTE_READWRITE, &oldProtect);

	// Set the external reference to internalSuper so it can be used inside the user defined hook
	*_outInternalSuper = _internalSuper;

	ZHL::Log("[HOOKSYS] Successfully hooked function %s\n", _name);

#ifdef HOOK_LOG
	if (!g_hookLog) g_hookLog = fopen("hooks.log", "w");

	Log("%s\ninternalHook:\n", _name);
	for (unsigned int i = 0; i < _hSize; ++i)
		Log("%02x ", _internalHook[i]);

	Log("\ninternalSuper:\n", _name);

	for (unsigned int i = 0; i < _sSize; ++i)
		Log("%02x ", _internalSuper[i]);

	Log("\n\n");
#endif

	return 1;
}
