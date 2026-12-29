#include <Windows.h>
#undef ERROR // Defined in the depths of Windows.h, conflicts with antlr

#include "CodeEmitter.h"
#include "ParserCore.h"
#include "SymbolNameReader.h"
#include "TypeUnifier.h"

#include <fstream>
#include <iostream>
#include <regex>

static Logger parserLogger(LOG_INFO, "ZHL Generator", {
    new StdoutLogOutput(),
    new StderrLogOutput(),
    new FileLogOutput("libzhlgen.log", "w")
});

Logger* ParserLogger() {
    return &parserLogger;
}

CodeEmitter::TypeGenerator::TypeGenerator(CodeEmitter* emitter) : _emitter(emitter) {

}

template<typename T>
std::string CodeEmitter::TypeGenerator::operator()(T const& t) {
    return _emitter->GenerateType(t);
}

CodeEmitter::CodeEmitter(TypeMap* types, AsmDefMap* asmDefs, std::string const& outputHeader,
    std::string const& outputHeaderBase,
    std::string const& outputImpl, std::string const& outputHooks,
    std::optional<std::string> outputAsmImpl, std::string const& asmLibFile,
    std::string const& genLibCmd, std::string const& genLibTc,
    std::string const& stubObj) :
    _types(types), _asmDefs(asmDefs), _emitAssembly(outputAsmImpl),
    _outputHeaderFilename(outputHeader), _outputHeaderBasename(outputHeaderBase),
    _asmLibFile(asmLibFile),
    _genLibCmd(genLibCmd), _genLibTc(genLibTc), _stubObj(stubObj) {
    _decls.open(outputHeader);
    _impl.open(outputImpl);
    _json.open(outputHooks);
    if (outputAsmImpl) {
	_asmImpl.open(*outputAsmImpl);
    }
}

bool CodeEmitter::ProcessZHLFiles(fs::path const& base) {
	bool ok = true;

	for (fs::directory_entry const& entry : fs::directory_iterator(base)) {
		//std::cout << "File " << entry.path() << std::endl;
		if (!entry.is_regular_file())
			continue;

		//std::cout << "Ext " << entry.path().extension() << std::endl;
		if (entry.path().extension() != std::string(".zhl"))
			continue;

		if (!ProcessFile(entry.path())) {
			ok = false;
		}
	}

    return ok;
}

bool CodeEmitter::ProcessFile(fs::path const& file) {
    std::ifstream stream(file);

    if (!stream.is_open()) {
        return false;
    }

    // std::cout << "Visiting " << path << std::endl;
    antlr4::ANTLRInputStream input_stream(stream);
    ZHLLexer lexer(&input_stream);
    antlr4::CommonTokenStream tokens(&lexer);
    ZHLParser parser(&tokens);

    antlr4::tree::ParseTree* tree = parser.zhl();

    if (lexer.getNumberOfSyntaxErrors() != 0 || parser.getNumberOfSyntaxErrors() != 0) {
        if constexpr (std::is_same_v<char, fs::path::value_type>) {
            ParserLogger()->Fatal("Errors encountered while parsing %s\n", file.c_str());
        } else if constexpr (std::is_same_v<wchar_t, fs::path::value_type>) {
            ParserLogger()->Fatal("Errors encountered while parsing %ls\n", file.c_str());
        } else {
            ParserLogger()->Fatal("Errors encountered while parsing input\n");
        }

        return false;
    }

    Parser p2(&_global, _types, _asmDefs, file.string());
    bool result = std::any_cast<bool>(p2.visit(tree));

    if (!result) {
        if constexpr (std::is_same_v<char, fs::path::value_type>) {
            ParserLogger()->Fatal("Errors encountered while visting %s\n", file.c_str());
        } else if constexpr (std::is_same_v<wchar_t, fs::path::value_type>) {
            ParserLogger()->Fatal("Errors encountered while visting %ls\n", file.c_str());
        } else {
            ParserLogger()->Fatal("Errors encountered while visiting input\n");
        }
    }

    return result;
}

void CodeEmitter::EmitHeader() {
    EmitDecl();
    EmitGlobalPrologue();
    EmitForwardDecl();

    for (GenericCode const& code: _global._generic) {
Emit(code);
	EmitNL();
    }

    for (VariableSignature const& sig: _global._references) {
	EmitHeader(sig);
    }

    for (auto const& [_, type]: *_types) {
	if (type->IsStruct() && !type->_pending) {
	    EmitHeader(type->GetStruct());
	}
    }

    for (Signature const& sig : _global._signatures) {
        EmitHeader(sig, false);
    }

    for (auto const& [name, _]: _externals) {
	EmitNamespaceHeader(name);
    }

    EmitAsmDefinitions_Decl();
    _decls.close();
}

void CodeEmitter::EmitImplementation() {
    EmitImpl();

    EmitImplPrologue();

    for (VariableSignature const& sig: _global._references) {
	EmitImpl(sig);
    }

    for (auto const& [_, type]: *_types) {
	if (type->IsStruct() && !type->_pending) {
	    EmitImpl(type->GetStruct());
	}
    }

    for (Signature const& sig : _global._signatures) {
        EmitImpl(sig, false);
    }

    for (auto const& [name, _]: _externals) {
	EmitNamespaceImpl(name);
    }

    EmitAsmDefinitions_Impl();
}

void CodeEmitter::EmitAssemblyFilePrologue() {
    std::ofstream* original = _emitContext;
    EmitAsmImpl();
    Emit("bits 32\n\n");
    Emit("segment .rdata\n");
    Emit("global debug_fmt\ndebug_fmt db \"%p\", 0xa, 0\n");
    Emit("global debug_file\ndebug_file db \"hook_debug.log\", 0\n");
    Emit("global debug_mode\ndebug_mode db \"a\", 0\n");
    Emit("segment .text\n");
    Emit("extern _abort\n");
    Emit("extern _fopen\nextern _fprintf\nextern _fclose\n");

    _emitContext = original;
}

void CodeEmitter::EmitJsonFile() {
    EmitJson();
    EmitJsonPrologue();
    for (FunctionJsonData const& data: _functionJsonData) {
	EmitJson(data);
    }
    EmitJsonEpilogue();
}

void CodeEmitter::Emit() {
    BuildExternalNamespaces();
    EmitHeader();
    if (_emitAssembly) {
	EmitAssemblyFilePrologue();
	ComputeMangledNames();
    }
    EmitImplementation();
    EmitJsonFile();
}

void CodeEmitter::EmitAsmDefinitions_Decl() {
    uint32_t depth = ResetDepth();
    Emit("namespace AsmDefinitions {");
    EmitNL();
    IncrDepth();

    for (auto const& [name, _] : *_asmDefs) {
        EmitTab();
        std::ostringstream stream;
        stream << "extern LIBZHL_API char " << name << ";";
        Emit(stream.str());
        EmitNL();
    }

    DecrDepth();
    Emit("}");
    EmitNL();

    RestoreDepth(depth);
}

void CodeEmitter::EmitAsmDefinitions_Impl() {
    uint32_t depth = ResetDepth();
    Emit("namespace AsmDefinitions {");
    EmitNL();
    IncrDepth();

    for (auto const& [name, signature] : *_asmDefs) {
        EmitTab();
        std::ostringstream stream;
        stream << "char " << name << ";";
        Emit(stream.str());
        EmitNL();
    }

    EmitNL();

    for (auto const& [name, signature] : *_asmDefs) {
        EmitTab();
        std::ostringstream stream;
        stream << "ASMDefinition asm_" << name << "(&" << name << ", \"" << name <<
            "\", " << signature << ");";
        Emit(stream.str());
        EmitNL();
    }

    DecrDepth();
    Emit("}");
    RestoreDepth(depth);
}

void CodeEmitter::EmitForwardDecl() {
    for (auto const& [_, type] : *_types) {
        if (type->IsStruct() && !type->_pending) {
            Emit("struct ");
            Emit(type->GetStruct()._name);
            Emit(";");
            EmitNL();
        }
    }
}

void CodeEmitter::EmitJsonPrologue() {
    Emit("[\n");
}

void CodeEmitter::EmitJsonEpilogue() {
    Emit("\t{ \"function\": \"\", \"hook\": \"no\" }\n");
    Emit("]");
}

void CodeEmitter::EmitJson(FunctionJsonData const& data) {
    Emit("\t{ \"function\": \"");
    Emit(data.internalName);
    Emit("\", \"fullName\": \"");
    Emit(data.fullName);
    Emit("\", \"hook\": ");
    if (data.canHook) {
        Emit("\"yes\"");
    } else {
        Emit("\"no\"");
    }
    Emit(" },\n");
}

std::string CodeEmitter::GenerateType(Type const& type) {
    std::string result = "";

    if (type._synonym) {
        return GenerateType(*type._synonym);
    }

    if (type._base) {
        result = GenerateType(*type._base);
        if (type._const) {
            result += " const";
        } else if (type.IsPointer()) {
            result += GenerateType(type._pointerDecl.front());
        }
    } else {
        result = std::visit(TypeGenerator(this), type._value);
    }

    return result;
}

void CodeEmitter::Emit(Type const& type) {
    Emit(GenerateType(type));
}

void CodeEmitter::EmitHeader(Struct const& s) {
    if (InProcessing(s) || Emitted(s)) {
        return;
    }

    _processingStructures.insert(s._name);

    EmitDependencies(s);

    _currentStructure = &s;

    EmitTab();
    Emit("struct ");
    Emit(s._name);
    if (!s._parents.empty()) {
        Emit(" : ");
        for (size_t i = 0; i < s._parents.size(); ++i) {
            Emit(VisibilityToString(std::get<Visibility>(s._parents[i])));
            Emit(" ");
            Emit(std::get<Type*>(s._parents[i])->GetStruct()._name);
            if (i != s._parents.size() - 1) {
                Emit(", ");
            }
        }
    }
    Emit(" {");
    EmitNL();
    IncrDepth();

    for (Variable const& var : s._namespace._fields) {
        EmitHeader(var);
    }

    for (Signature const& sig : s._namespace._signatures) {
        EmitHeader(sig, false);
    }

    for (Signature const& sig : s._overridenVirtualFunctions) {
        EmitHeader(sig, true);
    }

    for (VTableEntry const& sig : s._virtualFunctions) {
        EmitHeader(sig);
    }

    for (GenericCode const& code : s._namespace._generic) {
        Emit(code);
        EmitNL();
    }

    DecrDepth();
    Emit("};");
    char buffer[100];
    sprintf(buffer, " // %#zx", s.size());
    Emit(buffer);
    EmitNL();
    EmitNL();

    _processingStructures.erase(s._name);
    _emittedStructures.insert(s._name);

    _currentStructure = nullptr;
}

void CodeEmitter::EmitImpl(Struct const& s) {
    _currentStructure = &s;

    for (Signature const& sig : s._namespace._signatures) {
        EmitImpl(sig, false);
    }

    for (Signature const& sig : s._overridenVirtualFunctions) {
        EmitImpl(sig, true);
    }

    for (VTableEntry const& sig : s._virtualFunctions) {
        EmitImpl(sig);
    }

    _currentStructure = nullptr;
}

void CodeEmitter::Dump() {
    std::set<std::string> pending;
    ParserLogger()->Debug("CodeEmitter: Dumping TypeMap\n");
    for (auto const& [name, type] : *_types) {
        std::ostringstream stream;
        stream << name << " => " << type->ToString(true) << " (size = ";
        try {
            stream << type->size();
        }
        catch (std::exception&) {
            stream << " ERROR";
        }

        stream << ")" << std::endl;

        if (!type->IsResolved()) {
            if (type->IsEmpty()) {
                stream << "EMPTY TYPE" << std::endl;
            }
            else {
                pending.insert(std::get<std::string>(type->_value));
            }
        }

        ParserLogger()->Debug("%s", stream.str().c_str());
    }

    std::ostringstream stream;
    stream << "UNRESOLVED TYPES: ";
    for (std::string const& s : pending) {
        stream << s << " ";
    }
    stream << std::endl;
    ParserLogger()->Debug("%s", stream.str().c_str());
}

std::string CodeEmitter::GenerateType(BasicType const& t) {
    std::string result;
    if (t._sign) {
        result += SignednessToString(*t._sign) + " ";
    }

    if (t._length) {
        result += LengthToString(*t._length) + " ";
    }

    result += BasicTypeToString(t._type);
    return result;
}

std::string CodeEmitter::GenerateType(Struct const& s) {
    std::string result = s._name;

    if (s._template) {
        result += "<";

        for (size_t i = 0; i < s._templateParams.size(); ++i) {
            result += GenerateType(*s._templateParams[i]);
            if (i != s._templateParams.size() - 1) {
                result += ", ";
            }
        }
        result += ">";
    }

    return result;
}

std::string CodeEmitter::GenerateType(FunctionPtr* ptr) {
    std::string result = "";
    if (_variableContext) {
        result += GenerateType(*ptr->_ret) + " (";

        if (ptr->_convention) {
            result += "";   // TODO: why did I write that already ? Shouldn't I
                            // be emitting the calling convention here ?
        }

        if (ptr->_scope) {
            result += GenerateType(*ptr->_scope) + "::";
        }

        result += "*" + _variableContext->_name + ")(";

        for (size_t i = 0; i < ptr->_parameters.size(); ++i) {
            result += GenerateType(*(ptr->_parameters[i]));
            if (i != ptr->_parameters.size()) {
                result += ", ";
            }
        }

        result += ")";
    }

    return result;
}

std::string CodeEmitter::GenerateType(std::string const& t) {
    return t;
}

std::string CodeEmitter::GenerateType(EmptyType const&) {
    throw std::runtime_error("[FATAL] Attempting to generate empty type");
}

void CodeEmitter::EmitTab() {
    for (size_t i = 0; i < _emitDepth; ++i) {
        *_emitContext << "\t";
    }
}

void CodeEmitter::Emit(std::string const& s) {
    *_emitContext << s;
}

void CodeEmitter::EmitNL() {
    *_emitContext << std::endl;
}

void CodeEmitter::EmitDecl() {
    _emitContext = &_decls;
}

void CodeEmitter::EmitImpl() {
    _emitContext = &_impl;
}

void CodeEmitter::EmitJson() {
    _emitContext = &_json;
}

void CodeEmitter::EmitAsmImpl() {
    _emitContext = &_asmImpl;
}

void CodeEmitter::EmitDependencies(Struct const& s) {
    for (Type* dep : s._deps) {
        if (dep->IsStruct()) {
            EmitHeader(std::get<Struct>(dep->_value));
        }
        else {
            std::ostringstream str;
            str << "[ERROR] Structure " << s._name << " specifies unresolved dependency " << dep->_name << std::endl;
            throw std::runtime_error(str.str());
        }
    }

    for (auto const& [dep, vis] : s._parents) {
        if (dep->IsStruct()) {
            EmitHeader(dep->GetStruct());
        }
        else {
            std::ostringstream str;
            str << "[ERROR] Structure " << s._name << " specified unresolved parent " << dep->_name << std::endl;
            throw std::runtime_error(str.str());
        }
    }
}

bool CodeEmitter::Emitted(Struct const& s) const {
    return _emittedStructures.find(s._name) != _emittedStructures.end();
}

bool CodeEmitter::InProcessing(Struct const& s) const {
    return _processingStructures.find(s._name) != _processingStructures.end();
}

void CodeEmitter::EmitHeader(Variable const& var) {
    _variableContext = &var;

    EmitTab();
    Emit(*var._type);
    Emit(" ");

    if (!std::holds_alternative<FunctionPtr*>(var._type->_value)) {
        Emit(var._name);
    }

    if (var._type->IsArray()) {
        Emit("[");
        if (var._name.substr(0, 3) != "pad") {
            Emit(std::to_string(var._type->_arraySize));
        } else {
	    char buffer[100];
	    sprintf(buffer, "%#zx", var._type->_arraySize);
            Emit(buffer);
        }
        Emit("]");
    }

    Emit(";");
    if (var._offset) {
        std::ostringstream offsetStream;
        offsetStream << " // 0x" << std::hex << *var._offset;
        Emit(offsetStream.str());
    }
    EmitNL();

    _variableContext = nullptr;
}

void CodeEmitter::EmitHeader(Signature const& sig, bool isVirtual) {
    Function const& fun = sig._function;

    if (fun.IsDebug()) {
        Emit("#ifdef DEBUG");
        EmitNL();
    }
    EmitTab();
    Emit("LIBZHL_API ");

    /* Do not emit 'virtual' here. The virtual functions are implemented in
     * such a way that they naturally call the appropriate function in the
     * vtable. If the function was explicitly flagged as virtual, the compiler
     * could generate a different vtable and we do not want that.
     *
     * FIXME: I'm not sure about this.
     */

    EmitFunction(fun);

    if (fun.IsDebug()) {
        Emit("#endif");
        EmitNL();
    }

    /* Emit function twice, one with the vtable, one without.
     * This allows parent calls, otherwise only virtual calls would be possible
     * as the parent call would enter a virtual call.
     */
    if (isVirtual) {
        Signature copy(sig);
        copy._function._name.append("_Original");
        EmitHeader(copy, false);
    }
}

void CodeEmitter::EmitImpl(Signature const& sig, bool isVirtual) {
    EmitAssembly(sig, isVirtual, false);

    if (isVirtual) {
	Signature copy(sig);
	copy._function._name.append("_Original");
	EmitImpl(copy, false);
    }
}

void CodeEmitter::EmitFunction(Function const& fun, bool withPrefix) {
    if (withPrefix) {
        EmitTab();
        Emit("LIBZHL_API ");
    }

    uint32_t qualifiers = fun._qualifiers;
    if (qualifiers & STATIC) {
        Emit("static ");
    }

    Emit(*fun._ret);
    Emit(" ");

    if (fun._convention) {
        if (*fun._convention == CallingConventions::THISCALL && _currentStructure) {
            // Nop
        }
        else {
            Emit(CallingConventionToString(*fun._convention));
            Emit(" ");
        }
    }
    else {
        if (fun._kind == FUNCTION && !fun.IsCleanup()) {
            Emit("__stdcall ");
        }
    }

    Emit(fun._name);
    Emit("(");
    for (size_t i = 0; i < fun._params.size(); ++i) {
        Emit(*(fun._params[i]._type));
        Emit(" ");
        Emit(fun._params[i]._name);
        if (i != fun._params.size() - 1) {
            Emit(", ");
        }
    }
    Emit(");");
    EmitNL();
}

void CodeEmitter::EmitHeader(VTableEntry const& sig) {
    if (std::holds_alternative<Skip>(sig)) {
        EmitTab();
        Emit("void virtual_unk");
        Emit(std::to_string(_virtualFnUnk));
        Emit("() { }");
        EmitNL();
        ++_virtualFnUnk;
    }
    else if (std::holds_alternative<Signature>(sig)) {
        EmitHeader(std::get<Signature>(sig), true);
    }
    else {
        Function const& fn = std::get<Function>(sig);
        EmitFunction(fn, true);

        Function copy = fn;
        copy._name.append("_Original");
        EmitFunction(copy, true);
    }
}

void CodeEmitter::EmitImpl(VTableEntry const& sig) {
    if (std::holds_alternative<Skip>(sig)) {
	// Skip
    } else if (std::holds_alternative<Signature>(sig)) {
	EmitImpl(std::get<Signature>(sig), true);
    } else {
	Function const& fn = std::get<Function>(sig);
	EmitAssembly(fn, true, false);

	Function copy = fn;
	copy._name.append("_Original");
	EmitAssembly(copy, true, true);
    }
}

std::string CodeEmitter::GenerateType(const PointerDecl& ptr) {
    std::string result = "";
    switch (ptr._kind) {
    case LREF:
        result = " &";
        break;

    case RREF:
        result = " &&";
        break;

    case POINTER:
        result = " *";
        break;
    }

    if (ptr._const) {
        result += " const";
    }

    return result;
}

void CodeEmitter::Emit(PointerDecl const& ptr) {
    Emit(GenerateType(ptr));
}

enum FunctionDefFlags {
    DEF_THISCALL = 1 << 0,
    DEF_CLEANUP = 1 << 1,
    DEF_VOID = 1 << 2,
    DEF_LONGLONG = 1 << 3
};

Function const* CodeEmitter::FunctionFromSigOrFunc(SigOrFunc const& sig) {
    if (std::holds_alternative<Signature>(sig)) {
        return &std::get<Signature>(sig)._function;
    } else {
        return &std::get<Function>(sig);
    }
}

void CodeEmitter::EmitAssemblyDeclaration(Function const& fn) {
    Emit("__declspec(naked) ");
    Emit(*fn._ret);
    Emit(" ");
    if (fn._convention) {
	if (*fn._convention != CallingConventions::THISCALL &&
		*fn._convention != CallingConventions::X86_64 &&
		*fn._convention != CallingConventions::X86_64_OUTPUT) {
	    Emit(CallingConventionToString(*fn._convention));
	    Emit(" ");
	}
    }
    else {
	if (fn._kind == FUNCTION && !fn.IsCleanup()) {
	    Emit("__stdcall ");
	}
    }

    if (_currentStructure) {
	Emit(_currentStructure->_name);
	Emit("::");
    }

    Emit(fn._name);
    Emit("(");
    for (size_t i = 0; i < fn._params.size(); ++i) {
	FunctionParam const& param = fn._params[i];
	Emit(*param._type);
	Emit(" ");
	Emit(param._name);

	if (i != fn._params.size() - 1) {
	    Emit(", ");
	}
    }
    Emit(") {");
    EmitNL();

    IncrDepth();
    EmitInstruction("__asm {");
    IncrDepth();
}

void CodeEmitter::EndAssemblyDeclaration() {
    DecrDepth();
    EmitTab();
    Emit("}");
    EmitNL();
    DecrDepth();
    Emit("}");
}

std::string CodeEmitter::GetMangledName(Function const& fn) {
    std::ostringstream fullNameStream;
    if (_currentStructure)
	fullNameStream << _currentStructure->_name << "::";
    fullNameStream << fn._name;

    std::string fullName = fullNameStream.str();
    auto iter = _stubSymbolsMap.find(fullName);
    if (iter == _stubSymbolsMap.end()) {
	fprintf(stderr, "[FATAL] Cannot find mangled name for '%s'\n", fullName.c_str());
	exit(-1);
    }

    if (iter->second.size() == 1) {
	return iter->second.front()._mangledName;
    } else {
	// fprintf(stderr, "[ERROR] Multiple definitions for '%s'\n", fullName.c_str());
	// return iter->second.front()._mangledName;
	
	/* Despair heuristic: try to disambiguate using only parameter count. */
	size_t count = fn._params.size();
	std::vector<SymbolName> candidates;
	for (SymbolName const& name: iter->second) {
	    /* Both llvm-nm and dumpbin report the unmangled name as taking a
	     * single 'void' parameter for 0 parameters functions. We may have
	     * a mismatch between ZHL and disassemblers in that case.
	     */
	    if (name._args.size() == count ||
	       (count == 0 && name._args.size() == 1 && name._args[0] == "void")) {
		candidates.push_back(name);
	    }
	}

	if (candidates.size() == 1) {
	    return candidates.front()._mangledName;
	} else {
	    for (SymbolName const& name: candidates) {
		bool ok = true;
		for (int i = 0; i < name._args.size(); ++i) {
		    if (!TypeUnifier::AreTypesUnified(*fn._params[i]._type, name._args[i])) {
			ok = false;
			break;
		    }

		    printf("Unified %s with %s\n", name._args[i].c_str(),
			    fn._params[i]._type->ToString(true).c_str());
		}

		if (ok) {
		    return name._mangledName;
		}
	    }

	    fprintf(stderr, "[FATAL] Unable to properly unify types for");
	    if (_currentStructure) {
		fprintf(stderr, "%s::", _currentStructure->_name.c_str());
	    }
	    fprintf(stderr, "%s\n", fn._name.c_str());
	    exit(-1);
	}
    }
}

void CodeEmitter::EmitAssembly(SigOrFunc const& sig, bool isVirtual, bool isPure) {
    uint32_t depth = _emitDepth;
    _emitDepth = 0;
    EmitImpl();

    Function const* fnPtr = FunctionFromSigOrFunc(sig);

    Function const& fn = *fnPtr;
    bool emittingPureVirtual = std::holds_alternative<Function>(sig);

    if (!isPure) {
        // Start namespace
        Emit("namespace _fun");
        Emit(std::to_string(_nEmittedFuns));
        Emit(" { //");
	if (_currentStructure) {
	    Emit(_currentStructure->_name);
	    Emit("::");
	}
	Emit(fn._name);
        EmitNL();
        IncrDepth();

        // Function pointer
	if (_emitAssembly) {
	    // Emit an extern version to silence warnings
	    EmitTab();
	    Emit("extern void* func;");
	    EmitNL();
	}
	EmitTab();
        Emit("void* func = 0;");
        EmitNL();
        EmitTab();
    }

    // Parameters
    uint32_t flags = GetFlags(fn);
    bool hasImplicitOutput;
    uint32_t stackSize, fnStackSize;
    if (!isPure) {
        std::tie(hasImplicitOutput, stackSize, fnStackSize) = EmitArgData(fn);
    }

    // Function definition object
    if (!isPure) {
        if (!emittingPureVirtual) {
            std::string internalName = "_fun" + std::to_string(_nEmittedFuns);

            EmitTab();
            Emit("static FunctionDefinition fn(\"");
            if (_currentStructure) {
                Emit(_currentStructure->_name);
                Emit("::");
            }
            Emit(fn._name);
            Emit("\", \"");
            Emit(internalName);
            Emit("\", ");
            EmitTypeID(fn);
            Emit(", \"");
            Emit(std::get<Signature>(sig)._sig);
            Emit("\", args, ");
            Emit(std::to_string(fn._params.size() + (hasImplicitOutput ? 1 : 0)));

            Emit(", ");
            Emit(std::to_string(flags));
            Emit(", &func, ");
            if (fn.CanHook()) {
                Emit("true");
            } else {
                Emit("false");
            }
            Emit("); ");
            EmitNL();

	    FunctionJsonData data;
	    data.canHook = fn.CanHook();
	    data.internalName = std::move(internalName);
            std::string fullName = GenerateFunctionPrototype(fn, true, false, true, false);
	    data.fullName = std::move(fullName);
	    _functionJsonData.push_back(std::move(data));
        }

        // End namespace
        DecrDepth();
        Emit("}");
        EmitNL();
        EmitNL();
    }

    std::string comment("//");
    if (!_emitAssembly) {
	EmitAssemblyDeclaration(fn);
    } else {
	comment = ";";
	EmitAsmImpl();
    }

    if (!isPure) {
        // Prologue
	if (_emitAssembly) {
	    std::string const& name = GetMangledName(fn);
	    Emit("segment .data");
	    EmitNL();
	    std::ostringstream func;
	    func << "  extern ?func@_fun" << _nEmittedFuns << "@@3PAXA\n"
		    "  global func_name_" << _nEmittedFuns << std::endl << 
		    "  func_name_" << _nEmittedFuns << " db \"" << (_currentStructure ? (_currentStructure->_name + "::") : "") << fn._name <<
		    "\", 0\n";
	    Emit(func.str());
	    EmitNL();
	    Emit("segment .drectve info");
	    EmitNL();
	    std::ostringstream drectve;
	    drectve << "  db ' /EXPORT:" << name << "'";
	    Emit(drectve.str());
	    EmitNL();
	    Emit("segment .text");
	    EmitNL();
	    Emit("  global ");
	    Emit(name);
	    EmitNL();
	    Emit(name);
	    Emit(":");
	    EmitNL();
	}

	std::vector<std::string> savedRegisters;

        EmitInstruction("push ebp");
        EmitInstruction("mov ebp, esp");
        // Save parameters
        if (flags & FunctionDefFlags::DEF_VOID) {
            EmitInstruction("push eax");
	    savedRegisters.push_back("eax");
        }

        if (flags & FunctionDefFlags::DEF_VOID || !(flags & FunctionDefFlags::DEF_LONGLONG)) {
            EmitInstruction("push edx");
	    savedRegisters.push_back("edx");
        }

        EmitInstruction("push ebx");
        EmitInstruction("push ecx");
        EmitInstruction("push esi");
        EmitInstruction("push edi");

	savedRegisters.push_back("ebx");
	savedRegisters.push_back("ecx");
	savedRegisters.push_back("esi");
	savedRegisters.push_back("edi");

	std::ostringstream debugIns;
	/* FILE* eax = fopen(debug_file, debug_mode);
	 * fprintf(eax, debug_fmt, func_name...);
	 * restore eax
	 * fclose(eax);
	 *
	 * Registers are saved before. We restore them all and save them again
	 * before continuing with the hook.
	 */
	debugIns <<     "lea ebx, [debug_mode]\n"
			"push ebx\n"
			"lea ebx, [debug_file]\n"
			"push ebx\n"
			"call _fopen\n"
			"add esp, 8\n"
			"push eax\n"
			"lea ebx, [func_name_" << _nEmittedFuns << "]\n"
			"push ebx\n"
			"lea ebx, [debug_fmt]\n"
			"push ebx\n"
			"push eax\n"
			"call _fprintf\n"
			"add esp, 12\n"
			"call _fclose\n"
			"add esp, 4\n";

	for (std::vector<std::string>::reverse_iterator rit = savedRegisters.rbegin();
		rit != savedRegisters.rend(); ++rit) {
	    debugIns << "pop " << *rit << std::endl;
	}

	for (std::string const& reg: savedRegisters) {
	    debugIns << "push " << reg << std::endl;
	}

	// Emit(debugIns.str());

        // Analyze position of arguments
        std::vector<std::optional<Registers>> placement(fn._params.size());
        if (fn._convention && *fn._convention == CallingConventions::FASTCALL) {
            Registers next = Registers::ECX;
            int i = 0;
            for (FunctionParam const& param : fn._params) {
                Type* type = param._type;
                if (!param._reg && next != Registers::EAX && (type->IsPointer() || (type->IsBasic() && std::get<BasicType>(type->_value).size() <= 4))) {
                    placement[i] = next;

                    switch (next) {
                    case Registers::ECX:
                        next = Registers::EDX;
                        break;

                    case Registers::EDX:
                        next = Registers::EAX;
                        break;

                    default:
                        break;
                    }
                }
                ++i;
            }
        }

        // Call function
        // Iterate through arguments in reverse order
        size_t k = stackSize + 8;
        for (int i = fn._params.size() - 1; i >= 0; --i) {
            FunctionParam const& param = fn._params[i];
            if (param._reg) {
                Registers reg = *param._reg;
                std::string regStr = RegisterToString(reg);
                std::ostringstream ins;
                if (reg < XMM0) {
                    ins << "mov ";
                }
                else {
                    ins << "movd ";
                }

                k -= 4;
                ins << regStr << ", [ebp + " << k << "] " << comment << " " << param._name;

                EmitInstruction(ins.str());

            }
            else if (placement[i]) {
                // Do nothing, value already in register
            }
            else {
                int count = (int)std::ceil(param._type->size() / 4.f);
                for (int j = 0; j < count; ++j) {
                    k -= 4;
                    std::ostringstream ins;
                    ins << "push [ebp + " << k << "] " << comment << " " << param._name;
                    EmitInstruction(ins.str());
                }
            }
        }

        if (hasImplicitOutput) {
            k -= 4;
            std::ostringstream ins;
            if (fn._convention && *fn._convention == CallingConventions::X86_64_OUTPUT) {
                ins << "mov ecx, [ebp + " << k << "] " << comment << " implicit_output";
            }
            else {
                ins << "push [ebp + " << k << "] " << comment << " implicit_output";
            }
            EmitInstruction(ins.str());
        }

        if (k != 8) {
            std::cerr << "[WARN] Expected to have 8 bytes remaining on stack, but " << k << " bytes remain" << std::endl;
        }

        if (isVirtual) {
            std::ostringstream mov, call;
            mov << "mov eax, [ecx]";
            EmitInstruction(mov.str());

            uint32_t position;
            if (std::holds_alternative<Signature>(sig)) {
                position = _currentStructure->GetVirtualFunctionSlot(&(std::get<Signature>(sig)), true);
            }
            else {
                position = _currentStructure->GetVirtualFunctionSlot(&(std::get<Function>(sig)));
            }
            call << "call [eax + " << position * 4 << "]";
            EmitInstruction(call.str());
        }
        else {
            std::ostringstream callIns;
	    if (_emitAssembly) {
		/* For future reference, mangling the type information of data
		 * is: Access Level, Data type, CV-class modifier. Data type
		 * is a compoung of Type Modifier, CV-class modifier, Type.
		 *
		 * For void* outside any context, this yields:
		 * 3, PAX, A.
		 * Acces level: 3 (none)
		 * Data type: P (pointer), A (no cv modifier), X (void)
		 * CV-class modifier: A
		 *
		 * Yes, CV-class modifier appears twice. Stop asking questions.
		 */
		// callIns << "mov eax, 0\ncall eax\n";
		callIns << "call [?func@_fun" << _nEmittedFuns << "@@3PAXA]";
	    } else {
		callIns << "call _fun" << _nEmittedFuns << "::func";
	    }
            EmitInstruction(callIns.str());
        }

        if (flags & FunctionDefFlags::DEF_CLEANUP && fnStackSize > 0) {
            std::ostringstream retIns;
            retIns << "add esp, " << fnStackSize;
            EmitInstruction(retIns.str());
        }

        // Epilogue
        EmitInstruction("pop edi");
        EmitInstruction("pop esi");
        EmitInstruction("pop ecx");
        EmitInstruction("pop ebx");

        if (flags & FunctionDefFlags::DEF_VOID || !(flags & FunctionDefFlags::DEF_LONGLONG)) {
            EmitInstruction("pop edx");
        }

        if (flags & FunctionDefFlags::DEF_VOID) {
            EmitInstruction("pop eax");
        }

        EmitInstruction("mov esp, ebp");
        EmitInstruction("pop ebp");

        if (!fn.IsCleanup()) {
            EmitInstruction("ret " + std::to_string(stackSize));
        }
        else {
            EmitInstruction("ret");
        }
    }
    else {
        // Call the function regardless, so the pure call handler can react
        std::ostringstream mov, call;
        mov << "mov eax, 0";
        EmitInstruction(mov.str());

        // uint32_t position = _currentStructure->GetVirtualFunctionSlot(std::get<Function>(sig));
        // call << "call [eax + " << position * 4 << "]";
        call << "call eax";
        EmitInstruction(call.str());
    }

    if (!_emitAssembly) {
	EndAssemblyDeclaration();
    }

    EmitNL();
    EmitNL();

    EmitDecl();
    _emitDepth = depth;
    ++_nEmittedFuns;
}

void CodeEmitter::EmitInstruction(std::string const& ins) {
    EmitTab();
    Emit(ins);
    EmitNL();
}

void CodeEmitter::EmitHeader(VariableSignature const& sig) {
    std::string refName("__ptr_" + sig._variable._name);

    Emit("extern LIBZHL_API ");
    Emit(*sig._variable._type);
    Emit("* ");
    Emit(refName);;
    Emit(";");
    EmitNL();
    Emit("#define ");
    Emit(sig._variable._name);
    Emit(" (*");
    Emit(refName);
    Emit(")");
    EmitNL();
}

void CodeEmitter::EmitImpl(VariableSignature const& sig) {
    std::string refName("__ptr_" + sig._variable._name);

    Emit("namespace _var");
    Emit(std::to_string(_nEmittedVars));
    Emit(" {");
    EmitNL();
    IncrDepth();
    EmitTab();
    Emit("static VariableDefinition varObj(\"");
    Emit(sig._variable._name);
    Emit("\", \"");
    Emit(sig._sig);
    Emit("\", &");
    Emit(refName);
    Emit(");");
    EmitNL();
    DecrDepth();
    Emit("}");
    EmitNL();
    Emit(*sig._variable._type);
    Emit(" ");
    Emit(sig._variable._name);
    Emit(";");
    EmitNL();
    EmitNL();

    ++_nEmittedVars;
}

void CodeEmitter::EmitGlobalPrologue() {
    Emit("#pragma once\n");
    EmitNL();
    Emit("#include \"libzhl.h\"\n"
        "#include <map>\n"
        "#include <vector>\n");
    EmitNL();
}

void CodeEmitter::EmitImplPrologue() {
	Emit("#include \"ASMDefinition.h\"\n");
	Emit("#include \"HookSystem_private.h\"\n");
	Emit("#include \"IsaacRepentance.h\"\n");
    EmitNL();
}

void CodeEmitter::BuildExternalNamespaces() {
    for (ExternalFunction const& fn : _global._externs) {
        _externals[fn._namespace].push_back(&fn);
    }
}

void CodeEmitter::EmitNamespaceHeader(std::string const& name) {
    EmitNL();
    std::vector<const ExternalFunction*> const& funcs = _externals[name];
    EmitDecl();
    Emit("namespace ");
    Emit(name);
    Emit(" {");
    EmitNL();
    IncrDepth();
    for (const ExternalFunction* fn : funcs) {
        if (fn->_fn.IsDebug()) {
            Emit("#ifdef DEBUG");
            EmitNL();
        }
        EmitTab();
        EmitFunction(fn->_fn);
        EmitNL();
        if (fn->_fn.IsDebug()) {
            Emit("#endif");
            EmitNL();
        }
    }
    DecrDepth();
    Emit("}");
}

void CodeEmitter::EmitNamespaceImpl(std::string const& name) {
    std::vector<const ExternalFunction*> const& funcs = _externals[name];
    for (const ExternalFunction* fn: funcs) {
	Emit(*fn);
    }
}

void CodeEmitter::Emit(const ExternalFunction& fn) {
    uint32_t depth = _emitDepth;
    _emitDepth = 0;
    EmitImpl();
    if (fn._fn.IsDebug()) {
        Emit("#ifdef DEBUG");
        EmitNL();
    }
    Emit("namespace _extFun");
    Emit(std::to_string(_nEmittedExternal));
    Emit(" {");
    EmitNL();
    IncrDepth();
    EmitTab();
    Emit("static void* ptr = GetProcAddress(GetModuleHandle(\"");
    Emit(fn._dll);
    Emit("\"), \"");
    Emit(fn._name);
    Emit("\");");
    EmitNL();
    EmitTab();
    Emit("static void* func = 0;");
    EmitNL();
    EmitTab();
    auto [hasImplicitOutput, _, __] = EmitArgData(fn._fn);
    EmitTab();
    Emit("static FunctionDefinition fn(\"");
    Emit(fn._namespace);
    Emit("::");
    Emit(fn._fn._name);
    Emit("\", \"\", "); // Empty internal name
    EmitTypeID(fn._fn);
    Emit(", ptr, args, ");
    Emit(std::to_string(fn._fn._params.size() + (hasImplicitOutput ? 1 : 0)));
    Emit(", ");
    Emit(std::to_string(GetFlags(fn._fn)));
    Emit(", &func, ");
    if (fn._fn.CanHook()) {
        Emit("true");
    } else {
        Emit("false");
    }
    Emit("); ");
    EmitNL();
    DecrDepth();
    Emit("}");
    EmitNL();
    if (fn._fn.IsDebug()) {
        Emit("#endif");
        EmitNL();
    }
    EmitNL();
    ++_nEmittedExternal;

    _emitDepth = depth;
}

std::tuple<bool, uint32_t, uint32_t> CodeEmitter::EmitArgData(Function const& fn) {
    bool hasImplicitOutput = fn._ret->size() > 8 ||
      (fn._ret->IsStruct() && fn._kind == METHOD) ||
      fn._convention == CallingConventions::X86_64_OUTPUT;
    uint32_t stackSize = 0; // How much the trampoline takes on the stack
    uint32_t fnStackSize = 0; // How much the trampoline should pop after calling the function

    if (!hasImplicitOutput && fn._params.size() == 0) {
        Emit("static HookSystem::ArgData* args = nullptr;");
    }
    else {
        Emit("static HookSystem::ArgData args[] = {");
        EmitNL();
        IncrDepth();
        if (fn._convention &&
	    (*fn._convention == CallingConventions::FASTCALL ||
	     *fn._convention == CallingConventions::X86_64 ||
	     *fn._convention == CallingConventions::X86_64_OUTPUT)) {
            if (*fn._convention == CallingConventions::FASTCALL) {
                Registers next = ECX;
                for (size_t i = 0; i < fn._params.size(); ++i) {
                    FunctionParam const& param = fn._params[i];
                    EmitTab();
                    if (next != EAX && (param._type->IsPointer() || (param._type->IsBasic() && std::get<BasicType>(param._type->_value).size() <= 4))) {
                        Emit("{ HookSystem::GPRegisters::");
                        if (next == ECX) {
                            Emit("ECX");
                            next = EDX;
                        }
                        else {
                            Emit("EDX");
                            next = EAX;
                        }

                        Emit(", 0 }");

                        if (i != fn._params.size() - 1) {
                            Emit(",");
                        }

                        Emit("/* " + param._name + " */");
                        /* Do not actually increase the size of the stack here :
                         * because the trampoline is generated as a fastcall
                         * function, parameters are already placed in registers
                         * and not on the stack.
                         */

                         // stackSize += 4;
                    }
                    else {
                        EmitParamData(fn, param, &fnStackSize, &stackSize, fn._params.size() - 1);
                    }

                    /* if (hasImplicitOutput || i != fn._params.size() - 1) {
                        Emit(", ");
                    } */
                    EmitNL();
                }
            }
            else {
                size_t position = 0;
                if (hasImplicitOutput) {
                    EmitTab();
                    Emit("{ HookSystem::GPRegisters::ECX } ");
                    ++position;

                    if (fn._params.size() != 0) {
                        Emit(", ");
                    }

                    Emit(" // implicit_output");
                    EmitNL();

                    stackSize += 4;
                }

                for (size_t i = 0; i < fn._params.size(); ++i) {
                    FunctionParam const& param = fn._params[i];
                    EmitTab();

                    if (position < 2) {
                        if (param._type->size() > 4) {
                            std::ostringstream s;
                            s << "[FATAL] While emitting code for function " << fn.ToString() <<
                                " with x86-64 like calling convention, encountered parameter"
                                "that does not fit in register (parameter " << position + 1 << ")" << std::endl;
                            throw std::runtime_error(s.str());
                        }
                    }

                    if (param.IsX8664Valid(position)) {
                        Registers reg;
                        std::string category;
                        if (param._type->IsBasic()) {
                            BasicType basic = std::get<BasicType>(param._type->_value);

                            if (basic._type == BasicTypes::INT || basic._type == BasicTypes::BOOL || basic._type == BasicTypes::CHAR) {
                                reg = position == 0 ? Registers::ECX : Registers::EDX;
                                category = "GPRegisters";
                            }
                            else {
                                category = "XMMRegisters";
                                switch (position) {
                                case 0:
                                    reg = Registers::XMM0;
                                    break;

                                case 1:
                                    reg = Registers::XMM1;
                                    break;

                                case 2:
                                    reg = Registers::XMM2;
                                    break;

                                case 3:
                                    reg = Registers::XMM3;
                                    break;
                                }

                                Emit("{ HookSystem::XMMRegisters::");
                            }
                        }
                        else {
                            reg = position == 0 ? Registers::ECX : Registers::EDX;
                            category = "GPRegisters";
                        }

                        const_cast<FunctionParam&>(param)._reg = reg;

                        Emit("{ HookSystem::");
                        Emit(category);
                        Emit("::");
                        auto regStr = RegisterToString(reg);
                        std::transform(regStr.begin(), regStr.end(), regStr.begin(), ::toupper);
                        Emit(regStr);
                        Emit(" }");

                        stackSize += 4;
                        ++position;

                        if (i != fn._params.size() - 1) {
                            Emit(", ");
                        }

                        Emit(" /* ");
                        Emit(param._name);
                        Emit(" */");
                    }
                    else {
                        EmitParamData(fn, param, &fnStackSize, &stackSize, i != fn._params.size() - 1);
                    }

                    EmitNL();
                }
            }
        }
        else {
            if (hasImplicitOutput &&
		(!fn._convention || fn._convention != CallingConventions::X86_64_OUTPUT)) {
                EmitTab();
                Emit("{ HookSystem::NoRegister(), 1 }"); // 1: pointer
                if (fn._params.size() != 0) {
                    Emit(",");
                }
                Emit(" /* implicit_output */");
                EmitNL();

                stackSize += 4; // Pointer
                fnStackSize += 4;
            }

            for (size_t i = 0; i < fn._params.size(); ++i) {
                EmitTab();
                FunctionParam const& param = fn._params[i];

                if (param._reg) {
                    Registers reg = *param._reg;
                    if (reg < XMM0) {
                        Emit("{ HookSystem::GPRegisters::");
                    }
                    else {
                        Emit("{ HookSystem::XMMRegisters::");
                    }

                    std::string regStr = RegisterToString(reg);
                    std::transform(regStr.begin(), regStr.end(), regStr.begin(), ::toupper);
                    Emit(regStr);
                    Emit(", 0 }");

                    if (i != fn._params.size() - 1) {
                        Emit(", ");
                    }

                    Emit("/* " + param._name + " */");

                    stackSize += 4;
                }
                else {
                    EmitParamData(fn, param, &fnStackSize, &stackSize, i != fn._params.size() - 1);
                }

                EmitNL();
            }
        }

        DecrDepth();
        EmitTab();
        Emit("};");
    }

    EmitNL();

    return std::make_tuple(hasImplicitOutput, stackSize, fnStackSize);
}

void CodeEmitter::EmitTypeID(Function const& fn) {
    std::ostringstream stream;
    if (_currentStructure) {
	// typeid(auto (class::*convention)(args...) -> ret)
	stream << "typeid(auto (";
	stream << _currentStructure->_name << "::*";
	if (fn._convention) {
	    if (*fn._convention != CallingConventions::THISCALL) {
		stream << CallingConventionToString(*fn._convention);
	    }
	} else if (fn.IsStatic()) {
	    /* Static functions are difficult to handle, due to legacy
	     * decisions in the design of the ZHL DSL.
	     *
	     * By default, static functions are assumed to be __stdcall.
	     * This breaks the MSVC ABI which assumes that static functions
	     * are __cdecl.
	     *
	     * Functions that are marked cleanup usually have an esoteric
	     * convention, but we cannot translate that in any way on the
	     * hooks and definitions side. We will assume they have a __cdecl
	     * convention, even though it's not the case.
	     */
	    stream << (fn.IsCleanup() ? "__cdecl" : "__stdcall");
	}
	stream << ")(";
    } else {
	// typeid(ret (*convention)(args...))
	stream << "typeid(" << GenerateType(*fn._ret) << "(";
	if (fn._convention) {
	    stream << CallingConventionToString(*fn._convention);
	}
	stream << "*)(";
    }

    for (size_t i = 0; i < fn._params.size(); ++i) {
	stream << GenerateType(*fn._params[i]._type);
	if (i != fn._params.size() - 1) {
	    stream << ", ";
	}
    }
    stream << ")";

    if (_currentStructure) {
	stream << " -> " << GenerateType(*fn._ret);
    }

    stream << ")";
    Emit(stream.str());
}

std::string CodeEmitter::GenerateFunctionPrototype(Function const& fn, bool includeName,
    bool includeCallingConvention, bool protectName, bool link) {
    std::string result;
    if (link)
	result = "__declspec(dllexport) ";

    result += GenerateType(*fn._ret) + " ";

    if (includeCallingConvention) {
	if (fn._convention) {
	    if (_currentStructure && *fn._convention == CallingConventions::THISCALL) {
		// Skip
	    } else {
		result += CallingConventionToString(*fn._convention) + " ";
	    }
	} else if (fn._kind == FUNCTION && !fn.IsCleanup()) {
	    result += "__stdcall ";
	}
    }

    if (protectName) {
	result += "(";
    }

    if (_currentStructure) {
        result += _currentStructure->_name + "::";
    }
    if (includeName) {
        result += fn._name;
    } else {
        result += "*";
    }

    if (protectName)
	result += ")";

    result += "(";
    for (size_t i = 0; i < fn._params.size(); ++i) {
        FunctionParam const& param = fn._params[i];
        result += GenerateType(*param._type);
        if (i != fn._params.size() - 1) {
            result += ", ";
        }
    }
    result += ")";
    return result;
}

void CodeEmitter::EmitFunctionPrototype(Function const& fn, bool includeName,
    bool includeCallingConvention, bool protectName, bool link) {
    Emit(GenerateFunctionPrototype(fn, includeName, includeCallingConvention,
	  protectName, link));
}

uint32_t CodeEmitter::GetFlags(Function const& fn) const {
    uint32_t flags = 0;
    if (fn._kind == METHOD) {
        flags |= FunctionDefFlags::DEF_THISCALL;
    }

    if (fn.IsCleanup()) {
        flags |= FunctionDefFlags::DEF_CLEANUP;
    }

    if (fn._ret->IsBasic() && std::get<BasicType>(fn._ret->_value)._type == BasicTypes::TVOID) {
        flags |= FunctionDefFlags::DEF_VOID;
    }

    if (fn._ret->size() == 8) {
        flags |= FunctionDefFlags::DEF_LONGLONG;
    }

    return flags;
}

void CodeEmitter::EmitParamData(Function const& fn, FunctionParam const& param, uint32_t* fnStackSize, uint32_t* stackSize, bool comma) {
    int paramSize = (int)std::ceil(param._type->size() / 4.f);
    if (paramSize == 0) {
        std::cerr << "Got a size of 0 for param " << param._name << " of type " << param._type->ToString(false) << " of function " << fn._name << ", true size is " << param._type->size() << std::endl;
    }
    Emit("{ HookSystem::NoRegister(), ");
    Emit(std::to_string(paramSize));
    Emit(" }");

    if (comma) {
        Emit(",");
    }
    Emit("/* " + param._name + " */");

    *stackSize += paramSize * 4;
    *fnStackSize += paramSize * 4;
}

void CodeEmitter::EmitStub(FILE* f, SigOrFunc const& fn) {
    Function const* func = FunctionFromSigOrFunc(fn);
    std::string fullName = GenerateFunctionPrototype(*func, true, true, false, true);
    fprintf(f, "%s { abort(); }\n", fullName.c_str());
}

void CodeEmitter::ComputeMangledNames() {
    GenerateStubLibrary();
    DWORD clExitCode = CompileStubLibrary();
    if (clExitCode != 0) {
	fprintf(stderr, "[FATAL] Unable to compile the base ZHLgen library: %lu\n", clExitCode);
	exit(-1);
    }
    ExtractMangledNames();
}

void CodeEmitter::GenerateStubLibrary() {
    FILE* f = fopen(_asmLibFile.c_str(), "w");
    if (!f) {
	fprintf(stderr, "[FATAL] Unable to open base file to create dynamic "
	    "library to compute mangled names (%s)\n", _asmLibFile.c_str());
	exit(-1);
    }

    fprintf(f, "#include \"%s\"\n", _outputHeaderBasename.c_str());

    for (auto const& [_, type]: *_types) {
	if (type->IsStruct() && !type->_pending) {
	    Struct const& s = type->GetStruct();

	    _currentStructure = &s;
	    for (Signature const& sig: s._namespace._signatures) {
		EmitStub(f, sig);
	    }

	    for (Signature const& sig: s._overridenVirtualFunctions) {
		EmitStub(f, sig);

		Signature copy = sig;
		copy._function._name.append("_Original");
		EmitStub(f, copy);
	    }

	    for (VTableEntry const& entry: s._virtualFunctions) {
		if (std::holds_alternative<Skip>(entry)) {
		    // Skip
		} else if (std::holds_alternative<Signature>(entry)) {
		    Signature const& sig = std::get<Signature>(entry);
		    EmitStub(f, sig);

		    Signature copy = sig;
		    copy._function._name.append("_Original");
		    EmitStub(f, copy);
		} else {
		    Function const& fun = std::get<Function>(entry);
		    EmitStub(f, fun);

		    Function copy = fun;
		    copy._name.append("_Original");
		    EmitStub(f, copy);
		}
	    }
	}
    }

    _currentStructure = nullptr;
    for (Signature const& sig: _global._signatures) {
	EmitStub(f, sig);
    }

    fclose(f);
}

static void SetupStartupInfo(STARTUPINFOW* startupInfo) {
    memset(startupInfo, 0, sizeof(*startupInfo));
    startupInfo->cb = sizeof(*startupInfo);
    startupInfo->hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startupInfo->hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    startupInfo->hStdError = GetStdHandle(STD_ERROR_HANDLE);
}

static std::wstring Quote(std::wstring const& src) {
  return L"\"" + src + L"\"";
}

static std::wstring NarrowUTF8ToWide(std::string const& s) {
    if (s.empty())
      return std::wstring();

    int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
	s.c_str(), -1, NULL, 0);
    DWORD lastError = GetLastError();
    if (len == 0 && lastError != 0) {
	fprintf(stderr, "[ERROR] Unable to convert %s to a wide char (%lu)\n",
	    s.c_str(), lastError);
	throw std::runtime_error("Unable to convert");
    }

    wchar_t* wide = (wchar_t*)calloc(len + 1, sizeof(wchar_t));
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(), -1,
	wide, len);
    std::wstring w(wide);
    return w;
}

DWORD CodeEmitter::CompileStubLibrary() {
    STARTUPINFOW startupInfo;
    SetupStartupInfo(&startupInfo);
    PROCESS_INFORMATION processInfo;

    std::wstring tc = NarrowUTF8ToWide(_genLibTc);
    std::wstring cl = tc + L"\\cl.exe";

    std::wstring cmd = NarrowUTF8ToWide(_genLibCmd);
    cmd = Quote(cl) + L" " + cmd;
    wchar_t cmdStr[32767];
    wcscpy(cmdStr, cmd.c_str());
    wchar_t* cmdPtr = cmdStr;
    while (*cmdPtr) {
	wchar_t c = *cmdPtr;
	if (c == L'\\') {
	    wchar_t next = *(cmdPtr + 1);
	    if (next == L' ') {
	       *cmdPtr = L' ';
	    }
	}
	++cmdPtr;
    }


    printf("Running cl as %ls with params %ls\n", cl.c_str(), cmdStr);
    fflush(stdout);
    BOOL ok = CreateProcessW(cl.c_str(), cmdStr, NULL, NULL, FALSE,
			     0, NULL, NULL, &startupInfo, &processInfo);
    if (!ok) {
	fprintf(stderr, "[FATAL] Unable to invoke compiler for the base ZHLgen library: %lu\n",
	    GetLastError());
	exit(-1);
    }

    WaitForSingleObject(processInfo.hProcess, INFINITE);
    DWORD clExitCode = -1;
    GetExitCodeProcess(processInfo.hProcess, &clExitCode);
    CloseHandle(processInfo.hProcess);
    CloseHandle(processInfo.hThread);

    return clExitCode;
}

void CodeEmitter::ExtractMangledNames() {
    STARTUPINFOW startupInfo;
    PROCESS_INFORMATION processInfo;
    memset(&processInfo, 0, sizeof(processInfo));
    SetupStartupInfo(&startupInfo);

    SECURITY_ATTRIBUTES sa;
    sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = true;

    HANDLE readPipe, writePipe;
    if (CreatePipe(&readPipe, &writePipe, &sa, 0) == 0) {
	fprintf(stderr, "[FATAL] Error while creating pipe between parser and dumpbin: %lu\n",
	    GetLastError());
	exit(-1);
    }
    SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT, 0);

    startupInfo.dwFlags |= STARTF_USESTDHANDLES;
    startupInfo.hStdOutput = writePipe;
    startupInfo.hStdError = writePipe;

    std::wstring tc = NarrowUTF8ToWide(_genLibTc);
    std::wstring dumpbin = tc + L"\\dumpbin.exe";
    std::wstring cmd = Quote(dumpbin) + L" /SYMBOLS " + Quote(NarrowUTF8ToWide(_stubObj));

    printf("Running dumpbin as %ls with params %ls\n", dumpbin.c_str(), cmd.c_str());
    fflush(stdout);
    BOOL ok = CreateProcessW(dumpbin.c_str(), cmd.data(), NULL, NULL, TRUE,
			     0, NULL, NULL, &startupInfo, &processInfo);
    CloseHandle(writePipe);
    if (!ok) {
	CloseHandle(readPipe);
	fprintf(stderr, "[FATAL] Unable to invoke dumpbin for the base ZHLgen library: %lu\n",
	    GetLastError());
	exit(-1);
    }

    std::string out;
    char buf[4096];
    DWORD n = 0;

    while (ReadFile(readPipe, buf, sizeof(buf), &n, NULL) && n > 0) {
	out.append(buf, n);
    }

    WaitForSingleObject(processInfo.hProcess, INFINITE);
    DWORD dumpbinExitCode = -1;
    GetExitCodeProcess(processInfo.hProcess, &dumpbinExitCode);
    CloseHandle(processInfo.hProcess);
    CloseHandle(processInfo.hThread);
    CloseHandle(readPipe);

    if (dumpbinExitCode != 0) {
	fprintf(stderr, "[FATAL] Error while invoking dumpbin: %lu\n", dumpbinExitCode);
	exit(-1);
    }

    _ExtractMangledNames(out);
}

/* C++ can and will burn in a fire (\\|). I'm not using R"()". */
static const std::regex MangledSymbolRegex(
    "^[0-9A-F]+ [0-9A-F]+ ([A-Z0-9]+).*External.*\\| (\\?[^ ]+) \\((.*)\\)$",
    std::regex_constants::extended
);

void CodeEmitter::_ExtractMangledNames(std::string const& s) {
    // printf("_ExtractMangledNames: '%s'\n", s.c_str());
    char* ptr = (char*)malloc(s.size() + 1);
    char* orig = ptr;
    strcpy(ptr, s.c_str());
    char* current = ptr;
    bool error = false;

    while ((current = strchr(ptr, '\n'))) {
	*current = '\0';

	if (*(current - 1) == '\r')
	    *(current - 1) = 0;

	printf("_ExtractMangledNames: '%s'\n", ptr);
	std::match_results<const char*> result;
	if (std::regex_search(ptr, result, MangledSymbolRegex)) {
	    std::string sect(result[1].first, result[1].second);
	    std::string mangled(result[2].first, result[2].second);
	    std::string demangled(result[3].first, result[3].second);

	    printf("  > %s\n  > %s\n  > %s\n", sect.c_str(), mangled.c_str(), demangled.c_str());
	    fflush(stdout);
	    if (sect == "UNDEF") {
		ptr = current + 1;
		continue;
	    }

	    SymbolName symbol;
	    SymbolNameRead result = SymbolNameReader::ReadSymbolName(
		mangled.c_str(), demangled.c_str(), symbol);
	    switch (result) {
	    case SYMBOL_READ_ERR:
		fprintf(stderr, "Error while processing %s\n", ptr);
		error = true;
		break;

	    case SYMBOL_READ_NOT_FUNCTION:
		fprintf(stderr, "Warning: %s is not a function\n", ptr);
		ptr = current + 1;
		continue;

	    default:
		break;
	    }

	    printf("Mapping: '%s' => '%s'\n", symbol._mangledName.c_str(), symbol._name.c_str());
	    fflush(stdout);
	    _stubSymbols.push_back(symbol);
	    _stubSymbolsMap[symbol._name].push_back(symbol);
	}

	ptr = current + 1;
    }
    free(orig);

    if (error) {
	fprintf(stderr, "[FATAL] Errors encountered while extracting mangled names\n");
	exit(-1);
    }
}
