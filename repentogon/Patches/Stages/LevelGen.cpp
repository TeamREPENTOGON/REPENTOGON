#include "LevelGen.h"

#include "IsaacRepentance.h"
#include "HookSystem.h"
#include "ASMDefinition.h"
#include "ASMPatcher.hpp"
#include "../ASMPatches.h"
#include "../CustomModManager.h"
#include "../Stages/StageManager.h"
#include "../../LuaInterfaces/LuaDungeonGenerator.h"
#include "../../LuaClasses.h"

// Static context we use to keep track of state, such as generation parameters, throughout the lifetime of a generate_dungeon call.
class LevelGeneratorContext {
public:
	LevelGeneratorContext(LevelGenerator* generator, int numLoops, int numDeadEnds)
		: generator(generator), params(numLoops, numDeadEnds, false) {
		assert(generator);
	}
	LevelGeneratorContext() = delete;

	LevelGenerator* GetLevelGenerator() {
		return generator;
	}
	LevelGeneratorParams& GetParams() {
		return params;
	}

	int Attempts = 0;
	int CurrentNumDeadEnds = 0;

private:
	LevelGenerator* generator;
	LevelGeneratorParams params;
};

static bool s_PendingLevelGenContext = false;  // Context initialization is delayed until the first call to LevelGenerator::Generate
static std::unique_ptr<LevelGeneratorContext> s_LevelGenContext;

static void LogError(const std::string& msg) {
	ZHL::Log("%s", msg.c_str());
	g_Game->GetConsole()->PrintError(msg.c_str());
}

static bool s_ShouldResetLilPortal = false;
static bool s_CustomDungeonGenerated = false;

HOOK_METHOD(Level, Init, (bool reset_lil_portal) -> void) {
	s_CustomDungeonGenerated = false;
	s_ShouldResetLilPortal = reset_lil_portal;
	super(reset_lil_portal);
}

HOOK_METHOD(Level, update_doors, () -> void) {
	if (s_CustomDungeonGenerated) {
		return;
	}
	super();
}

// MC_LEVEL_GENERATOR_PARAMS (1341)
void LevelGeneratorParams::RunCallback(RNG& rng) {
	this->ranCallback = true;

	const int callbackId = 1341;
	if (CallbackState.test(callbackId - 1000)) {
		lua_State* L = g_LuaEngine->_state;
		lua::LuaStackProtector protector(L);
		lua_rawgeti(L, LUA_REGISTRYINDEX, g_LuaEngine->runCallbackRegistry->key);

		int levelStage = g_Game->_stage;
		int stageType = g_Game->_stageType;

		int stageID = RoomConfig::GetStageID(levelStage, stageType, -1);
		if (StageManager::GetCurrentOverride().IsOverridden(stageID)) {
			stageID = StageManager::GetCurrentOverride().GetCustomStageID();
		}

		int floor = 1;
		if (StageManager::StageConfig* stage = StageManager::GetStage(stageID)) {
			floor = stage->GetFloor(levelStage);
		}

		lua::LuaCaller(L).push(callbackId).push(stageID)
			.pushClassPtr<LuaLevelGeneratorParams>(this)
			.pushClassPtr<LuaRNG>(&rng)
			.push(levelStage)
			.push(stageType)
			.push(stageID)
			.push(floor)
			.call(1);
	}
}

// MC_PRE_GENERATE_DUNGEON (1340)
static bool ProcessGenerateDungeonCallback(Level* level, RNG& rng, DungeonGenerationType dungeonType) {
	const int callbackId = 1340;
	if (!CallbackState.test(callbackId - 1000)) {
		return false;
	}

	lua_State* L = g_LuaEngine->_state;
	lua::LuaStackProtector protector(L);
	lua_rawgeti(L, LUA_REGISTRYINDEX, g_LuaEngine->runCallbackRegistry->key);

	DungeonGenerator generator(&rng, level, dungeonType, s_ShouldResetLilPortal);
	lua::LuaResults results = lua::LuaCaller(L)
		.push(callbackId)
		.push((int)dungeonType)
		.pushClassPtr<LuaDungeonGenerator>(&generator)
		.pushClassPtr<LuaRNG>(&rng)
		.push((int)dungeonType)
		.call(1);

	if (results || !lua_isboolean(L, -1) || !lua_toboolean(L, -1)) {
		return false;
	}

	bool correctGeneration = generator.Generate();
	s_CustomDungeonGenerated = correctGeneration;

	return correctGeneration;
}

HOOK_METHOD(Level, generate_dungeon, (RNG* rng) -> void) {
	// Check for custom levelgen first.
	if (ProcessGenerateDungeonCallback(this, *rng, DEFAULT)) {
		return;
	}

	if (s_PendingLevelGenContext || s_LevelGenContext) {
		LogError("[REPENTOGON] Unexpected internal level generation state (recursion?)\n");
		if (s_LevelGenContext) {
			ZHL::Log("Leaked LevelGeneratorContext!\n");
			s_LevelGenContext.reset();
		}
	}

	ZHL::Log("Pending LevelGeneratorContext...\n");
	s_PendingLevelGenContext = true;

	super(rng);

	ZHL::Log("LevelGeneratorContext completed.\n");
	s_PendingLevelGenContext = false;
	s_LevelGenContext.reset();
}

// Special generation hooks for MC_PRE_GENERATE_DUNGEON. LevelGeneratorContext does not get used here
HOOK_METHOD(Level, generate_blue_womb, () -> void) {
	if (!ProcessGenerateDungeonCallback(this, g_Game->_generationRNG, BLUE_WOMB)) {
		super();
	}
}
HOOK_METHOD(Level, generate_backwards_dungeon, () -> void) {
	if (!ProcessGenerateDungeonCallback(this, g_Game->_generationRNG, BACKWARDS)) {
		super();
	}
}
HOOK_METHOD(Level, generate_home_dungeon, () -> void) {
	if (!ProcessGenerateDungeonCallback(this, g_Game->_generationRNG, HOME)) {
		super();
	}
}
HOOK_METHOD(Level, generate_redkey_dungeon, () -> void) {
	if (!ProcessGenerateDungeonCallback(this, g_Game->_generationRNG, RED_REDEMPTION)) {
		super();
	}
}
HOOK_METHOD(Level, generate_greed_dungeon, () -> void) {
	if (!ProcessGenerateDungeonCallback(this, g_Game->_generationRNG, GREED)) {
		super();
	}
}

// Utilize the room filter intended for challenges to potentially block additional RoomTypes
HOOK_METHOD(Level, place_rooms, (LevelGenerator* levelGen, int minDifficulty, int maxDifficulty) -> bool) {
	if (!s_LevelGenContext || s_LevelGenContext->GetParams().roomFilter.empty()) {
		return super(levelGen, minDifficulty, maxDifficulty);
	}

	std::set<int>& roomFilter = g_Game->GetChallengeParams()->_roomset;

	// Copy the original filter so we can restore it later
	const std::set<int> unmodifiedRoomFilter = roomFilter;

	// Add our additonal blocked rooms to the filter
	for (const int roomType : s_LevelGenContext->GetParams().roomFilter) {
		roomFilter.insert(roomType);
	}

	bool result = super(levelGen, minDifficulty, maxDifficulty);;

	// Restore the original room filter
	roomFilter = unmodifiedRoomFilter;

	return result;
}

constexpr int MAX_HIGH_PRIORITY_ROOM_FAILURE = 10;
constexpr int MAX_LOW_PRIORITY_ROOM_FAILURE = 5;

void RemoveFailedRooms(std::vector<LevelGeneratorParams::ExtraSpecialRoom>& rooms) {
	rooms.erase(std::remove_if(rooms.begin(), rooms.end(), [](const LevelGeneratorParams::ExtraSpecialRoom& room) {
		return room.failed || !room.data;
	}),	rooms.end());
}

HOOK_METHOD(LevelGenerator, Generate, (int numLoops, bool isChapter6, bool isXL, bool isVoid, const unsigned int& allowedShapes, uint32_t numDeadEnds, LevelGenerator_Room* startRoom) -> void) {
	if (s_PendingLevelGenContext) {
		// Properly initialize the context now.
		s_PendingLevelGenContext = false;

		// Apply modifiers from the current custom stage
		if (auto* customStage = StageManager::GetCurrentCustomStage()) {
			numLoops += customStage->GetNumGenerationLoopsModifier();
			numLoops = std::clamp(numLoops, 1, 100);
		}

		s_LevelGenContext = std::make_unique<LevelGeneratorContext>(this, numLoops, numDeadEnds);

		// Run the MC_LEVEL_GENERATOR_PARAMS callback for lua modifications
		s_LevelGenContext->GetParams().RunCallback(s_LevelGenContext->GetLevelGenerator()->_rng);
	}
	if (s_LevelGenContext) {
		LevelGeneratorParams& params = s_LevelGenContext->GetParams();

		const int currentAttempt = ++s_LevelGenContext->Attempts;

		// If generation fails too many times start trying random shit.
		// Could probably be improved, once we figure out more potential causes.
		// Should hopefully be rare unless people are doing dumb shit.

		if (currentAttempt >= 50) {
			LogError("[REPENTOGON] Customized level generation failed too many times. Falling back to pure vanilla generation...\n");
			s_LevelGenContext.reset();
			super(numLoops, isChapter6, isXL, isVoid, allowedShapes, numDeadEnds, startRoom);
			return;
		}
		
		if (currentAttempt == 5 || currentAttempt == 10 || currentAttempt == 15) {
			params.numDeadEnds++;
			if (params.numLoops < 20) {
				params.numLoops++;
			} else if (params.numLoops > 40) {
				params.numLoops--;
			}
		}

		if (currentAttempt == 20) {
			if (!params.mediumPriorityExtraSpecialRooms.empty() || !params.lowPriorityExtraSpecialRooms.empty()) {
				LogError("[REPENTOGON] Customized level generation failing repeatedly. Some rooms may not spawn.\n");
			}
			params.lowPriorityExtraSpecialRooms.clear();
			if (params.numDeadEnds > numDeadEnds) {
				params.numDeadEnds = numDeadEnds;
			}
			if (params.numLoops > 40) {
				params.numLoops = 40;
			}
		}

		if (currentAttempt == 25) {
			params.mediumPriorityExtraSpecialRooms.clear();
		}

		RemoveFailedRooms(params.highPriorityExtraSpecialRooms);
		RemoveFailedRooms(params.mediumPriorityExtraSpecialRooms);
		RemoveFailedRooms(params.lowPriorityExtraSpecialRooms);

		// Start giving up on otherwise "high priority" special rooms.
		if (currentAttempt >= 35 && !params.highPriorityExtraSpecialRooms.empty()) {
			do {
				LogError("[REPENTOGON::LevelGen] Failed to place high-priority room '" + params.highPriorityExtraSpecialRooms.back().data->Name + "' due to generation failures.");
				params.highPriorityExtraSpecialRooms.pop_back();
			} while (params.highPriorityExtraSpecialRooms.size() > 10);
		}

		numLoops = params.numLoops;

		// Add additional dead ends for the special rooms we're trying to add
		numDeadEnds = params.numDeadEnds + params.highPriorityExtraSpecialRooms.size() + params.mediumPriorityExtraSpecialRooms.size();

		s_LevelGenContext->CurrentNumDeadEnds = numDeadEnds;
	}
	super(numLoops, isChapter6, isXL, isVoid, allowedShapes, numDeadEnds, startRoom);
}

static bool DefaultTreasureRoomsAllowed() {
	int levelstage = g_Game->_stage;
	int stagetype = g_Game->_stageType;

	if (g_Game->IsGreedMode()) {
		return levelstage < STAGE6_GREED;
	}

	if (levelstage < STAGE4_1) {
		return true;
	}
	if (levelstage < STAGE4_3 && g_Game->_playerManager.AnyoneHasTrinket(TRINKET_BLOODY_CROWN)) {
		return true;
	}
	if (levelstage == STAGE5 && stagetype == STAGETYPE_ORIGINAL && g_Game->_playerManager.AnyoneHasTrinket(TRINKET_WICKED_CROWN)) {
		return true;
	}
	if (levelstage == STAGE5 && stagetype == STAGETYPE_WOTL && g_Game->_playerManager.AnyoneHasTrinket(TRINKET_HOLY_CROWN)) {
		return true;
	}
	return false;
}
static bool __stdcall AllowTreasureRooms() {
	if (s_LevelGenContext) {
		return s_LevelGenContext->GetParams().allowTreasureRooms;
	}
	return DefaultTreasureRoomsAllowed();
}
static void ASMPatchLevelGeneratorPlaceTreasureRooms() {
	void* patchAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_CheckTreasureRooms);
	void* placeAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_PlaceTreasureRooms);
	void* skipAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_SkipTreasureRooms);

	printf("[REPENTOGON] Patching Level::place_rooms for treasure rooms @ %p\n", patchAddr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.AddInternalCall(AllowTreasureRooms)
		.AddBytes("\x84\xC0") // test al, al
		.RestoreRegisters(savedRegisters)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, placeAddr)
		.AddRelativeJump(skipAddr);
	sASMPatcher.PatchAt(patchAddr, &patch);
}

static bool DefaultShopsAllowed() {
	int levelstage = g_Game->_stage;
	int stagetype = g_Game->_stageType;

	if (g_Game->IsGreedMode()) {
		return levelstage < STAGE7_GREED;
	}

	if (levelstage < STAGE4_1) {
		return true;
	}
	if (levelstage < STAGE4_3 && g_Game->_playerManager.AnyoneHasTrinket(TRINKET_SILVER_DOLLAR)) {
		return true;
	}
	if (levelstage == STAGE5 && stagetype == STAGETYPE_ORIGINAL && g_Game->_playerManager.AnyoneHasTrinket(TRINKET_WICKED_CROWN)) {
		return true;
	}
	if (levelstage == STAGE5 && stagetype == STAGETYPE_WOTL && g_Game->_playerManager.AnyoneHasTrinket(TRINKET_HOLY_CROWN)) {
		return true;
	}
	return false;
}
static bool __stdcall AllowShops() {
	if (s_LevelGenContext) {
		return s_LevelGenContext->GetParams().allowShops;
	}
	return DefaultShopsAllowed();
}
static void ASMPatchLevelGeneratorPlaceShops() {
	void* patchAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_CheckShops);
	void* placeAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_PlaceShops);
	void* skipAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_SkipShops);

	printf("[REPENTOGON] Patching Level::place_rooms for shops @ %p\n", patchAddr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.AddInternalCall(AllowShops)
		.AddBytes("\x84\xC0") // test al, al
		.RestoreRegisters(savedRegisters)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, placeAddr)
		.AddRelativeJump(skipAddr);
	sASMPatcher.PatchAt(patchAddr, &patch);
}

static bool DefaultGeneralSpecialRoomsAllowed() {
	return !g_Game->IsGreedMode() && g_Game->_stage < STAGE6;
}
static bool __stdcall AllowGeneralSpecialRooms() {
	if (s_LevelGenContext) {
		return s_LevelGenContext->GetParams().allowGeneralSpecialRooms;
	}
	return DefaultGeneralSpecialRoomsAllowed();
}
static bool DefaultBedroomsAllowed() {
	return !g_Game->IsGreedMode() && g_Game->_stage < STAGE4_1;
}
static bool __stdcall AllowBedrooms() {
	if (s_LevelGenContext) {
		return s_LevelGenContext->GetParams().allowBedrooms;
	}
	return DefaultBedroomsAllowed();
}
static void ASMPatchLevelGeneratorPlaceGeneralSpecialRooms() {
	void* generalAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_CheckGeneralSpecialRooms);
	void* bedroomsAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_CheckBedrooms);
	void* skipAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_SkipBedrooms);

	{
		printf("[REPENTOGON] Patching Level::place_rooms for general special rooms @ %p\n", generalAddr);
		ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
		ASMPatch patch;
		patch.PreserveRegisters(savedRegisters)
			.AddInternalCall(AllowGeneralSpecialRooms)
			.AddBytes("\x84\xC0") // test al, al
			.RestoreRegisters(savedRegisters)
			.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, (char*)generalAddr + 0x9)
			.AddRelativeJump(bedroomsAddr);
		sASMPatcher.PatchAt(generalAddr, &patch);
	}
	{
		printf("[REPENTOGON] Patching Level::place_rooms for bedrooms @ %p\n", generalAddr);
		ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
		ASMPatch patch;
		patch.PreserveRegisters(savedRegisters)
			.AddInternalCall(AllowBedrooms)
			.AddBytes("\x84\xC0") // test al, al
			.RestoreRegisters(savedRegisters)
			.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, (char*)bedroomsAddr + 0x9)
			.AddRelativeJump(skipAddr);
		sASMPatcher.PatchAt(bedroomsAddr, &patch);
	}
}

static bool TryPlaceSpecialRooms(LevelGeneratorContext& context, std::vector<LevelGeneratorParams::ExtraSpecialRoom>& rooms, const bool priority) {
	if (rooms.empty()) {
		return true;
	}
	const int maxFailures = priority ? MAX_HIGH_PRIORITY_ROOM_FAILURE : MAX_LOW_PRIORITY_ROOM_FAILURE;
	KAGE::_LogMessage(0, "[REPENTOGON::LevelGen] Attempting to place %u additional special rooms...\n", rooms.size());
	bool anyfailed = false;
	for (LevelGeneratorParams::ExtraSpecialRoom& room : rooms) {
		if (!room.data) {
			continue;
		}
		if (room.failures > maxFailures) {
			if (!room.failed) {
				if (priority) {
					LogError("[REPENTOGON::LevelGen] Failed to place high-priority room '" + room.data->Name + "' too many times! Giving up.");
				}
				room.failed = true;
			}
			continue;
		}
		KAGE::_LogMessage(0, "[REPENTOGON::LevelGen] Placing extra room '%s' (StbType %d, Type %d, Variant %d, SubType %d)\n", room.data->Name.c_str(), room.data->StageId, room.data->Type, room.data->Variant, room.data->Subtype);
		LevelGenerator_Room* generatorRoom = context.GetLevelGenerator()->GetNewEndRoom(room.data->Shape, room.data->Doors);
		if (!generatorRoom) {
			KAGE::_LogMessage(1, "[REPENTOGON::LevelGen] GetNewEndRoom failed for shape %d and doors %d\n", room.data->Shape, room.data->Doors);
			anyfailed = true;
			room.failures++;
			continue;
		}
		const bool success = g_Game->GetLevel()->place_room(generatorRoom, room.data, context.GetLevelGenerator()->_rng.Next(), 0);
		if (!success) {
			KAGE::_LogMessage(1, "[REPENTOGON::LevelGen] place_room failed!\n");
			anyfailed = true;
			room.failures++;
			continue;
		}
	}
	return !anyfailed;
}
static bool __stdcall PlaceSpecialRooms(bool priority) {
	if (s_LevelGenContext) {
		LevelGeneratorParams& params = s_LevelGenContext->GetParams();
		if (priority) {
			if (!TryPlaceSpecialRooms(*s_LevelGenContext, params.highPriorityExtraSpecialRooms, true) && s_LevelGenContext->Attempts < 30) {
				KAGE::_LogMessage(2, "[REPENTOGON::LevelGen] Failed to place a high-priority special room. Generation will be restarted...\n");
				return false;
			}
			TryPlaceSpecialRooms(*s_LevelGenContext, params.mediumPriorityExtraSpecialRooms, false);
		} else {
			TryPlaceSpecialRooms(*s_LevelGenContext, params.lowPriorityExtraSpecialRooms, false);
		}
	}
	return true;
}
static void ASMPatchLevelGeneratorPlaceHighPrioritySpecialRooms() {
	void* patchAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_PlaceHighPrioritySpecialRooms);
	void* failAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_Fail);

	printf("[REPENTOGON] Patching Level::place_rooms for special rooms @ %p\n", patchAddr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny((char*)patchAddr, 0x6))  // Restore overwritten bytes
		.PreserveRegisters(savedRegisters)
		.Push(0x1)
		.AddInternalCall(PlaceSpecialRooms)
		.AddBytes("\x84\xC0") // test al, al
		.RestoreRegisters(savedRegisters)
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JZ, failAddr)
		.AddRelativeJump((char*)patchAddr + 0x6);
	sASMPatcher.PatchAt(patchAddr, &patch);
}
static void ASMPatchLevelGeneratorPlaceLowPrioritySpecialRooms() {
	void* patchAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_PlaceLowPrioritySpecialRooms);

	printf("[REPENTOGON] Patching Level::place_rooms for special rooms @ %p\n", patchAddr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.Push(0x0)
		.AddInternalCall(PlaceSpecialRooms)
		.RestoreRegisters(savedRegisters)
		.AddBytes(ByteBuffer().AddAny((char*)patchAddr, 0x6))  // Restore overwritten bytes
		.AddRelativeJump((char*)patchAddr + 0x6);
	sASMPatcher.PatchAt(patchAddr, &patch);
}

static int __stdcall GetMaxMakeNewDeadEndAttempts() {
	if (s_LevelGenContext) {
		// Attempting to add new dead ends isn't very expensive,
		// so doing it a lot really isn't a big deal so long as we give up eventually.
		// Erring on the side of being generous here, for now.
		return std::clamp(s_LevelGenContext->CurrentNumDeadEnds * 3, 5, 100);
	}
	// Vanilla stops after 5
	return 5;
}
static void ASMPatchLevelGeneratorMaxMakeNewDeadEndAttempts() {
	void* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_Generate_MaxMakeNewDeadEndAttempts);

	printf("[REPENTOGON] Patching LevelGenerator::Generate for max make_new_dead_end attempts @ %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS & ~ASMPatch::SavedRegisters::Registers::ESI, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.AddInternalCall(GetMaxMakeNewDeadEndAttempts)
		.CopyRegister(ASMPatch::Registers::ESI, ASMPatch::Registers::EAX)
		.RestoreRegisters(savedRegisters)
		.AddRelativeJump((char*)addr + 0x5);
	sASMPatcher.PatchAt(addr, &patch);
}

static RoomConfig_Room* __stdcall GetCustomStageStartingRoom() {
	if (auto* customStage = StageManager::GetCurrentCustomStage()) {
		return customStage->GetStartingRoom();
	}
	return nullptr;
}
static void ASMPatchLevelGeneratorGetStartingRoom() {
	void* addr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_PreStartingRoom);
	void* customAddr = (char*)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::LevelGenerator_PlaceRooms_PostStartingRoom);

	printf("[REPENTOGON] Patching Level::place_rooms for the starting room @ %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS & ~ASMPatch::SavedRegisters::Registers::EAX, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.AddInternalCall(GetCustomStageStartingRoom)
		.RestoreRegisters(savedRegisters)
		.AddBytes("\x85\xC0")  // test eax, eax
		.AddConditionalRelativeJump(ASMPatcher::CondJumps::JNZ, customAddr)
		.AddBytes(ByteBuffer().AddAny((char*)addr, 0x6))  // Restore overwritten bytes
		.AddRelativeJump((char*)addr + 0x6);
	sASMPatcher.PatchAt(addr, &patch);
}

void ApplyLevelGenPatches() {
	ASMPatchLevelGeneratorPlaceTreasureRooms();
	ASMPatchLevelGeneratorPlaceShops();
	ASMPatchLevelGeneratorPlaceGeneralSpecialRooms();
	ASMPatchLevelGeneratorPlaceHighPrioritySpecialRooms();
	ASMPatchLevelGeneratorPlaceLowPrioritySpecialRooms();
	ASMPatchLevelGeneratorMaxMakeNewDeadEndAttempts();
	ASMPatchLevelGeneratorGetStartingRoom();
}

LevelGeneratorParams::LevelGeneratorParams(int numLoops, int numDeadEnds, bool isCustomGen) {
	this->numLoops = numLoops;
	this->numDeadEnds = numDeadEnds;
	this->allowTreasureRooms = DefaultTreasureRoomsAllowed();
	this->allowShops = DefaultShopsAllowed();
	this->allowGeneralSpecialRooms = DefaultGeneralSpecialRoomsAllowed();
	this->allowBedrooms = DefaultBedroomsAllowed();
	this->isCustomGeneration = isCustomGen;
	this->ranCallback = false;

	if (auto* customStage = StageManager::GetCurrentCustomStage()) {
		if (auto treasureOverride = customStage->GetTreasureOverride()) {
			this->allowTreasureRooms = *treasureOverride;
		}
		if (auto shopOverride = customStage->GetShopOverride()) {
			this->allowShops = *shopOverride;
		}
		if (auto otherOverride = customStage->GetOtherSpecialRoomsOverride()) {
			this->allowGeneralSpecialRooms = *otherOverride;
		}
		if (auto bedOverride = customStage->GetBedroomsOverride()) {
			this->allowBedrooms = *bedOverride;
		}
		roomFilter = customStage->GetRoomFilter();
	}
}
