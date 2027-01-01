#include "VirtualGridRooms.h"

#include <Log.h>
#include <stdint.h>
#include <vector>
#include <memory>
#include <unordered_set>
#include <map>

#include "IsaacRepentance.h"
#include "HookSystem.h"
#include "ASMDefinition.h"
#include "ASMPatcher.hpp"
#include "../ASMPatches.h"
#include "../../SaveStateManagement/GameStateManagement.h"
#include "../../MiscFunctions.h"
#include "../../SaveStateManagement/EntitySaveStateManagement.h"

// Random note: Off-grid rooms do not set the "previous" room index, so using a devil card in an off-grid room will return you back to your last on-grid room when you leave.
// This is desirable for most off-grid rooms, however, so I'm glad custom indices are inheriting that, but worth keeping in mind since it may not be desirable for all usecases.

class VirtualGridRoomsRegistry {
public:
	static VirtualGridRoomsRegistry& GetInstance() {
		static VirtualGridRoomsRegistry instance;
		return instance;
	}

	inline int Register(const std::string& name, const bool persistent) {
		if (std::optional<int> existing = GetIndex(name)) {
			SetPersistent(*existing, persistent);
			return *existing;
		}
		// While the game does not actually use it as a room index, supposedly -100 and -101 are used for the mirror/mineshaft DOORS.
		// IDK if this matters for us here, not to mention needing like 80 custom off grid rooms to reach it, but whatever.
		// -99999 is stupid but the game uses that sometimes... lol?
		while (_nextIndex == -100 || _nextIndex == -101 || _nextIndex == -99999 || _byID.count(_nextIndex)) {
			_nextIndex--;
		}
		int idx = _nextIndex--;
		_byName[name] = idx;
		_byID[idx] = name;
		SetPersistent(idx, persistent);
		ZHL::Log("[VirtualGridRooms] Registered %s as %d\n", name.c_str(), idx);
		return idx;
	}

	inline bool TryRestore(const std::string& name, const bool persistent, const int idx) {
		if (std::optional<int> existing = GetIndex(name)) {
			if (idx == *existing) {
				return true;
			}
			ZHL::Log("[VirtualGridRooms] ERROR: Tried to restore %s as %d, already registered as %d\n", name.c_str(), idx, *existing);
			return false;
		}
		_byName[name] = idx;
		_byID[idx] = name;
		SetPersistent(idx, persistent);
		ZHL::Log("[VirtualGridRooms] Restored %s as %d\n", name.c_str(), idx);
		return true;
	}

	inline std::optional<int> GetIndex(const std::string& name) {
		if (auto it = _byName.find(name); it != _byName.end()) {
			return it->second;
		}
		return std::nullopt;
	}

	inline std::optional<std::string> GetName(const int idx) {
		if (auto it = _byID.find(idx); it != _byID.end()) {
			return it->second;
		}
		return std::nullopt;
	}

	inline bool HasName(const std::string& name) {
		return GetIndex(name).has_value();
	}

	inline bool HasIndex(const int idx) {
		return GetName(idx).has_value();
	}

	inline bool IsPersistentIndex(const int idx) {
		return _persistent.count(idx);
	}

	inline const std::map<int, std::string, std::greater<int>>& GetNames() {
		return _byID;
	}

	inline const std::map<std::string, int>& GetIndices() {
		return _byName;
	}

private:
	VirtualGridRoomsRegistry() = default;
	~VirtualGridRoomsRegistry() = default;

	inline void SetPersistent(const int idx, const bool persistent) {
		if (persistent) {
			_persistent.insert(idx);
		} else {
			_persistent.erase(idx);
		}
	}

	int _nextIndex = -(NUM_OFF_GRID_ROOMS + 1);
	std::map<int, std::string, std::greater<int>> _byID;
	std::map<std::string, int> _byName;
	std::unordered_set<int> _persistent;
};

// Active set of custom off-grid rooms.
static VirtualGridRoomsMap s_Rooms;

// Save state slots for custom off-grid rooms (the primary save data and the two glowing hourglass slots).
static VirtualGridRoomSaveState s_SaveStates[3];

VirtualGridRoomsMap& VirtualGridRooms::GetVirtualRoomDescs() {
    return s_Rooms;
}

int VirtualGridRooms::RegisterIndex(const std::string& name, const bool persistent) {
	return VirtualGridRoomsRegistry::GetInstance().Register(name, persistent);
}

std::optional<int> VirtualGridRooms::GetIndex(const std::string& name) {
	return VirtualGridRoomsRegistry::GetInstance().GetIndex(name);
}

std::optional<std::string> VirtualGridRooms::GetName(const int idx) {
	return VirtualGridRoomsRegistry::GetInstance().GetName(idx);
}

RoomDescriptor* VirtualGridRooms::InitRoom(const int idx, RoomConfig_Room* roomData, RNG* rng) {
	if (VirtualGridRoomsRegistry::GetInstance().HasIndex(idx)) {
		if (s_Rooms.count(idx)) {
			EntitySaveStateManagement::ResetSingleRoom(s_Rooms[idx]);
			s_Rooms.erase(idx);
		}
		RoomDescriptor* roomDesc = &s_Rooms.try_emplace(idx).first->second;
		roomDesc->GridIndex = idx;
		roomDesc->SafeGridIndex = idx;
		roomDesc->ListIndex = idx;
		if (rng) {
			roomDesc->InitSeeds(rng);
		} else {
			roomDesc->InitSeeds(&g_Game->_generationRNG);
		}
		roomDesc->Data = roomData;
		roomDesc->OverrideData = nullptr;
		return roomDesc;
	}
	return nullptr;
}

RoomDescriptor* VirtualGridRooms::GetRoom(const int idx) {
	if (VirtualGridRoomsRegistry::GetInstance().HasIndex(idx)) {
		if (auto it = s_Rooms.find(idx); it != s_Rooms.end()) {
			return &it->second;
		}
	}
	return nullptr;
}

bool VirtualGridRooms::IsValidGridIdx(int idx)
{
    if (idx < 0)
    {
        return idx >= -NUM_OFF_GRID_ROOMS ||
            VirtualGridRoomsRegistry::GetInstance().HasIndex(idx);
    }

    return idx < NUM_DIMENSION_GRID_ROOMS;
}

bool VirtualGridRooms::IsPersistentRoom(const int idx) {
	return VirtualGridRoomsRegistry::GetInstance().IsPersistentIndex(idx);
}

void StoreVirtualGridRoomsState(GameState& state) {
	int slot = GetGameStateSlot(&state);

	ZHL::Log("[VirtualGridRooms] Storing slot %d\n", slot);

	s_SaveStates[slot].rooms.clear();

	for (const auto& [idx, roomDesc] : s_Rooms) {
		std::optional<std::string> name = VirtualGridRoomsRegistry::GetInstance().GetName(idx);
		if (!name) {
			ZHL::Log("[VirtualGridRooms] ERROR: Unregistered index encountered during store!\n");
			continue;
		}
		VirtualGridRoomSaveState::Room& roomState = s_SaveStates[slot].rooms.emplace_back();
		if (roomDesc.Data) {
			Level::write_room_config(roomDesc.Data, &roomState.data, nullptr);
		} else {
			ZHL::Log("[VirtualGridRooms] WARNING: Storing room with no data!\n");
		}
		if (roomDesc.OverrideData) {
			Level::write_room_config(roomDesc.OverrideData, &roomState.overrideData.emplace(), nullptr);
		}
		roomState.name = *name;
		roomState.desc = roomDesc;
		roomState.desc.Data = nullptr;
		roomState.desc.OverrideData = nullptr;
		roomState.persistent = VirtualGridRoomsRegistry::GetInstance().IsPersistentIndex(idx);
	}
}

void RestoreVirtualGridRoomsState(GameState& state) {
	int slot = GetGameStateSlot(&state);

	ZHL::Log("[VirtualGridRooms] Restoring slot %d\n", slot);

	if (!s_Rooms.empty()) {
		ZHL::Log("[VirtualGridRooms] ERROR: Rooms list was not cleared prior to restore!\n");
		s_Rooms.clear();
	}

	for (auto& roomState : s_SaveStates[slot].rooms) {
		std::optional<int> idx = VirtualGridRoomsRegistry::GetInstance().GetIndex(roomState.name);
		if (!idx) {
			ZHL::Log("[VirtualGridRooms] ERROR: Unregistered name encountered during restore!\n");
			continue;
		}
		RoomConfig_Room* data = Level::read_room_config(&roomState.data, nullptr);
		if (!data) {
			ZHL::Log("[VirtualGridRooms] Failed to restore a room (stage %d, mode %d, type %d, variant %d)\n", roomState.data.GetStageID(), roomState.data.GetMode(), roomState.data._type, roomState.data._variant);
		}
		RoomConfig_Room* overrideData = nullptr;
		if (roomState.overrideData.has_value()) {
			overrideData = Level::read_room_config(&roomState.overrideData.value(), nullptr);
			if (!overrideData) {
				ZHL::Log("[VirtualGridRooms] Failed to restore override room (stage %d, mode %d, type %d, variant %d)\n", roomState.overrideData->GetStageID(), roomState.overrideData->GetMode(), roomState.overrideData->_type, roomState.overrideData->_variant);
			}
		}
		RoomDescriptor* loadedDesc = &s_Rooms.try_emplace(*idx, roomState.desc).first->second;
		loadedDesc->Data = data;
		loadedDesc->OverrideData = overrideData;
		if (loadedDesc->GridIndex != *idx) {
			// Should be handled during save file load.
			ZHL::Log("[VirtualGridRooms] ERROR: Index shift detected during restore!\n");
		}
		loadedDesc->GridIndex = *idx;
		loadedDesc->SafeGridIndex = *idx;
	}
}

// Validates a custom off-grid room index. If invalid, repairs with provided backup values.
template<typename T>
void SafetyCheckOffGridRoomIdx(int& roomIdx, T& dimension, const int backupRoomIdx, const int backupDimension) {
	if (roomIdx < -20 && g_Game->GetRoomByIdx(roomIdx, dimension)->Data == nullptr) {
		roomIdx = backupRoomIdx;
		dimension = backupDimension;
	}
}

// In Level::RestoreGameState, we need to restore custom off-grid rooms after reset_room_list, but before the game tried to access the current room.
// Doing it contextually in reset_room_list was an easy way to do that and also has the benefit of also being early enough to "fix" invalid indexes,
// just in case the write/read of the rooms failed somehow. If this ever needed to be replaced it might need to be an ASM patch.

GameState* s_RestoringGameState = nullptr;
bool s_ResetRoomList_KeepCustomOffGridRooms = false;

HOOK_METHOD(Level, reset_room_list, (bool resetLilPortalRoom) -> void) {
	super(resetLilPortalRoom);

	if (s_ResetRoomList_KeepCustomOffGridRooms) {
		s_ResetRoomList_KeepCustomOffGridRooms = false;
		return;
	}

	if (resetLilPortalRoom) {
		s_Rooms.clear();
	} else {
		for (const auto& [_, idx] : VirtualGridRoomsRegistry::GetInstance().GetIndices()) {
			if (!VirtualGridRooms::IsPersistentRoom(idx)) {
				s_Rooms.erase(idx);
			}
		}
	}

	if (GameState* state = s_RestoringGameState) {
		RestoreVirtualGridRoomsState(*state);

		if (state->_dimension == 2) {  // Only for Death Certificate dimension
			SafetyCheckOffGridRoomIdx(state->_backupLastRoomIdx, state->_backupLastDimension, g_Game->_startingRoomIdx, 0);
			SafetyCheckOffGridRoomIdx(state->_backupRoomIdx, state->_backupDimension, state->_backupLastRoomIdx, state->_backupLastDimension);
		}
		SafetyCheckOffGridRoomIdx(state->_lastRoomIdx, state->_lastDimension, g_Game->_startingRoomIdx, 0);
		SafetyCheckOffGridRoomIdx(state->_roomIdx, state->_dimension, state->_lastRoomIdx, state->_lastDimension);
	}
}

void VirtualGridRooms::ResetRoomList_KeepCustomOffGridRooms(bool resetLilPortalRoom) {
	s_ResetRoomList_KeepCustomOffGridRooms = true;
	g_Game->GetLevel()->reset_room_list(resetLilPortalRoom);
	s_ResetRoomList_KeepCustomOffGridRooms = false;
}

HOOK_METHOD(Level, RestoreGameState, (GameState* state) -> void) {
	s_RestoringGameState = state;
	super(state);
	s_RestoringGameState = nullptr;
}

HOOK_METHOD(Level, StoreGameState, (GameState* state) -> void) {
	StoreVirtualGridRoomsState(*state);
	super(state);
}

// Make GetRoomByIdx return custom off-grid rooms, if applicable for indices <= -21
HOOK_METHOD(Level, GetRoomByIdx, (int32_t idx, int32_t dimension) -> RoomDescriptor*) {
    if (idx < -NUM_OFF_GRID_ROOMS) {
		if (!VirtualGridRoomsRegistry::GetInstance().HasIndex(idx)) {
			// ZHL::Log("[VirtualGridRooms::GetRoomByIdx] Attempt to access unregistered index %d\n", idx);
		} else if (auto it = s_Rooms.find(idx); it != s_Rooms.end()) {
			if (!it->second.Data) {
				ZHL::Log("[VirtualGridRooms::GetRoomByIdx] Attempt to access index with no data %d\n", idx);
			}
			return &it->second;
		} else {
			ZHL::Log("[VirtualGridRooms::GetRoomByIdx] Attempt to access uninitialized index %d\n", idx);
		}
    }
    return super(idx, dimension);
}

// If ChangeRoom manages to get an invalid index, the game will crash.
// Redirect to the starting room instead, since... anything's better than crashing.
static void FixChangeRoomTarget(int& targetRoomIdx, int& targetDimension) {
	if (g_Game->GetRoomByIdx(targetRoomIdx, targetDimension)->Data == nullptr) {
		std::string roomname = "";
		if (auto name = VirtualGridRoomsRegistry::GetInstance().GetName(targetRoomIdx)) {
			roomname = " (" + *name + ")";
		}
		const std::string err = REPENTOGON::StringFormat("ERROR: Attempt to load invalid or uninitialized room @ index %d%s - returning to starting room to prevent a crash!\n", targetRoomIdx, roomname.c_str());
		ZHL::Log("[VirtualGridRooms::ChangeRoom] %s", err.c_str());
		g_Game->GetConsole()->PrintError(err);
		targetRoomIdx = g_Game->_startingRoomIdx;
		targetDimension = 0;
	}
}
HOOK_METHOD(Level, ChangeRoom, (int targetRoomIdx, int dimension) -> void) {
	FixChangeRoomTarget(targetRoomIdx, dimension);
	super(targetRoomIdx, dimension);
}
HOOK_METHOD(RoomTransition, ChangeRoom, () -> void) {
	FixChangeRoomTarget(this->_roomIndex, this->_roomDimension);
	super();
}

std::vector<VirtualGridRoomSaveState::Room>& VirtualGridRooms::GetVirtualRoomDescsFromGameState(GameState& state) {
	int slot = GetGameStateSlot(&state);
	if (slot == GameStateSlot::NULL_SLOT) {
		static std::vector<VirtualGridRoomSaveState::Room> s_EmptyRoomsList;
		return s_EmptyRoomsList;
	}
	return s_SaveStates[slot].rooms;
}

HOOK_METHOD(GameState, Clear, () -> void) {
	super();

	int slot = GetGameStateSlot(this);
	if (slot != GameStateSlot::NULL_SLOT) {
		ZHL::Log("[VirtualGridRooms] Clearing state for slot: %d\n", slot);
		s_SaveStates[slot].rooms.clear();
	}
}

static inline std::string GetSaveDataRoot() {
	return REPENTOGON::StringFormat("%sVirtualGridRooms/", REPENTOGON::GetRepentogonDataPath());
}

static inline std::string GetSaveFilePath(const std::string& filename) {
    return REPENTOGON::StringFormat("%s%s.dat", GetSaveDataRoot().c_str(), filename.c_str());
}

// Helper class wrapped around the functions to read/write room data to a file.
class VirtualGridRoomsFileHelper{
public:
	VirtualGridRoomsFileHelper() = delete;
	VirtualGridRoomsFileHelper(KAGE_Filesys_File& file) {
		// TODO: Need to clean up some stuff related to GameStateIO
		fakeGameState._saveFile = (GameStateIO*)&file;
		fakeGameState._gameStateVersion = ISAAC_GAME_STATE_VERSION;

		gameStateIO._file = &file;
		gameStateIO._version = ISAAC_GAME_STATE_VERSION;
	}

	~VirtualGridRoomsFileHelper() {
		// Not necessary atm since these don't have destructors, but still wipe these for good measure.
		// This class doesn't own the file.
		fakeGameState._saveFile = nullptr;
		gameStateIO._file = nullptr;
	}

	bool WriteRoom(const VirtualGridRoomSaveState::Room& room) {
		uint32_t nameLength = room.name.size();
		if (nameLength > VirtualGridRooms::MAX_NAME_SIZE) {
			ZHL::Log("[VirtualGridRooms::WriteRoom] ERROR: Room name length exceeds limit\n");
			return false;
		}
		gameStateIO._file->Write(&nameLength, 4, 1);
		gameStateIO._file->Write(room.name.data(), 1, nameLength);
		char persistent = room.persistent;
		gameStateIO._file->Write(&persistent, 1, 1);
		char hasOverride = room.overrideData.has_value();
		gameStateIO._file->Write(&hasOverride, 1, 1);
		if (!fakeGameState.write_room(&room.data, &room.desc, &gameStateIO)) {
			ZHL::Log("[VirtualGridRooms::WriteRoom] ERROR: Failed to write room\n");
			return false;
		}
		if (hasOverride && !fakeGameState.write_room(&room.overrideData.value(), &room.desc, &gameStateIO)) {
			ZHL::Log("[VirtualGridRooms::WriteRoom] ERROR: Failed to write override room\n");
			return false;
		}
		return true;
	}
	
	bool ReadRoom(VirtualGridRoomSaveState::Room& room) {
		uint32_t nameLength = 0;
		gameStateIO._file->Read(&nameLength, 4, 1);
		if (nameLength == 0) {
			ZHL::Log("[VirtualGridRooms::ReadRoom] ERROR: Failed to read name length\n");
			return false;
		}
		if (nameLength > VirtualGridRooms::MAX_NAME_SIZE) {
			ZHL::Log("[VirtualGridRooms::ReadRoom] ERROR: Room name length exceed limit\n");
			return false;
		}
		room.name.resize(nameLength);
		if (gameStateIO._file->Read(room.name.data(), 1, nameLength) != nameLength) {
			ZHL::Log("[VirtualGridRooms::ReadRoom] ERROR: Failed to read room name\n");
			room.name.clear();
			return false;
		}
		char persistent = 0;
		gameStateIO._file->Read(&persistent, 1, 1);
		if (persistent != 0 && persistent != 1) {
			ZHL::Log("[VirtualGridRooms::ReadRoom] ERROR: Unexpected persistent value %d\n", persistent);
			return false;
		}
		room.persistent = persistent;
		char hasOverride = 0;
		gameStateIO._file->Read(&hasOverride, 1, 1);
		if (hasOverride != 0 && hasOverride != 1) {
			ZHL::Log("[VirtualGridRooms::ReadRoom] ERROR: Unexpected hasOverride value %d\n", hasOverride);
			return false;
		}
		if (!fakeGameState.read_room(&room.data, &room.desc, &gameStateIO)) {
			ZHL::Log("[VirtualGridRooms::ReadRoom] ERROR: Failed to read room\n");
			return false;
		}
		if (!hasOverride) {
			room.overrideData.reset();
		} else if (!fakeGameState.read_room(&room.overrideData.emplace(), &room.desc, &gameStateIO)) {
			ZHL::Log("[VirtualGridRooms::ReadRoom] ERROR: Failed to read override room\n");
			return false;
		}
		return true;
	}

	uint32_t GetChecksum() {
		return gameStateIO._checksum._checksum;
	}

private:
	GameState fakeGameState{};
	GameStateIO gameStateIO{};
};

bool TryWriteGameState(KAGE_Filesys_File& file) {
	file.Write(&VirtualGridRooms::SAVE_DATA_VERSION, 4, 1);

	const VirtualGridRoomSaveState& state = s_SaveStates[0];
	int numRooms = state.rooms.size();
	file.Write(&numRooms, 4, 1);

	auto helper = std::make_unique<VirtualGridRoomsFileHelper>(file);

	for (const VirtualGridRoomSaveState::Room& room : state.rooms) {
		if (room.name.size() > VirtualGridRooms::MAX_NAME_SIZE) {
			ZHL::Log("[VirtualGridRooms::WriteGameState] ERROR: Room name exceeds size limit!\n");
			continue;
		}
		if (!helper->WriteRoom(room)) {
			ZHL::Log("[VirtualGridRooms::WriteGameState] ERROR: write_room failed\n");
			return false;
		}
	}
	uint32_t checksum = helper->GetChecksum();
	file.Write(&checksum, 4, 1);

	file.Close();
	return true;
}

void VirtualGridRooms::WriteGameState(const std::string& fileName) {
    const std::string filePath = GetSaveFilePath(fileName);

    std::filesystem::create_directories(REPENTOGON::StringFormat("%s/VirtualGridRooms/", REPENTOGON::GetRepentogonDataPath()));

	ZHL::Log("[VirtualGridRooms::WriteGameState] Writing state to %s\n", filePath.c_str());

    KAGE_Filesys_File file;
    file.OpenWrite(filePath.c_str());

    if (!file.IsOpen()) {
		ZHL::Log("[VirtualGridRooms::WriteGameState] Failed to open file for writing.\n");
        return;
    }

    if (!TryWriteGameState(file)) {
		ZHL::Log("[VirtualGridRooms::WriteGameState] ERROR: Write failed, rooms may not be persisted.\n");
    }
}

bool TryReadGameState(KAGE_Filesys_File& file) {
	uint32_t version = -1;
	file.Read(&version, 4, 1);
	if (version != VirtualGridRooms::SAVE_DATA_VERSION) {
		ZHL::Log("[VirtualGridRooms::ReadGameState] ERROR: Failed to validate version (expected %u, got %u)\n", VirtualGridRooms::SAVE_DATA_VERSION, version);
		return false;
	}

    int numRooms = -1;
	file.Read(&numRooms, 4, 1);
    if (numRooms < 0) {
        ZHL::Log("[VirtualGridRooms::ReadGameState] ERROR: Failed to read numRooms\n");
        return false;
    }

    VirtualGridRoomSaveState& state = s_SaveStates[0];
	// The GameState is always expected to have been cleared before reading, but just in case.
	if (!state.rooms.empty()) {
		ZHL::Log("[VirtualGridRooms::ReadGameState] ERROR: State was not cleared!\n");
		state.rooms.clear();
	}

	auto helper = std::make_unique<VirtualGridRoomsFileHelper>(file);

    for (int i = 0; i < numRooms; i++) {
        VirtualGridRoomSaveState::Room& room = state.rooms.emplace_back();
        if (!helper->ReadRoom(room)) {
            ZHL::Log("[VirtualGridRooms::ReadGameState] ERROR: read_room failed\n");
            return false;
        }
    }

	uint32_t checksum = 0xFFFFFFFF;
	file.Read(&checksum, 4, 1);

	uint32_t expectedChecksum = helper->GetChecksum();

    if (checksum != expectedChecksum) {
        ZHL::Log("[VirtualGridRooms::ReadGameState] ERROR: Checksum mismatch\n");
        return false;
    }

    if (!file.IsEof()) {
		ZHL::Log("[VirtualGridRooms::ReadGameState] ERROR: Didn't reach end of file???\n");
    }

	file.Close();

	// Validate that loaded rooms are registered and have the correct index.
	for (auto& room : state.rooms) {
		auto& registry = VirtualGridRoomsRegistry::GetInstance();
		if (!registry.TryRestore(room.name, room.persistent, room.desc.GridIndex)) {
			// We try to AVOID index shifts by restoring registered indexes from ongoing runs BEFORE lua code can run.
			// If this somehow happens due to a bug, it's not the end of the world, but can lead to other bugs, such as
			// the player resuming their run in a different custom off-grid room or the starting room.
			if (const auto idx = registry.GetIndex(room.name)) {
				ZHL::Log("[VirtualGridRooms] ERROR: Index of %d shifted (%d to %d)\n", room.name.c_str(), room.desc.GridIndex, idx);
				room.desc.GridIndex = *idx;
				room.desc.SafeGridIndex = *idx;
				room.desc.ListIndex = *idx;
			}
		}
	}
    return true;
}

void VirtualGridRooms::ReadGameState(const std::string& fileName) {
    const std::string filePath = GetSaveFilePath(fileName);

	if (!std::filesystem::exists(filePath)) {
		return;
	}

	ZHL::Log("[VirtualGridRooms::ReadGameState] Reading state from %s\n", filePath.c_str());

    KAGE_Filesys_File file;
    file.OpenRead(filePath.c_str());

    if (!file.IsOpen()) {
		ZHL::Log("[VirtualGridRooms::ReadGameState] Failed to open file: %s\n", filePath.c_str());
        return;
    }

    if (!TryReadGameState(file)) {
        ZHL::Log("[VirtualGridRooms::ReadGameState] ERROR: Read failed, rooms will be cleared.\n");
		// In case we read incomplete state.
		s_SaveStates[0].rooms.clear();
	}
}

void VirtualGridRooms::DeleteGameState(const std::string& fileName) {
    const std::string filePath = GetSaveFilePath(fileName);
	try {
		std::filesystem::remove(filePath);
	} catch (const std::filesystem::filesystem_error& e) {
		ZHL::Log("[VirtualGridRooms::DeleteGameState] ERROR: Filesystem error attempting to delete save file: %s\n", e.what());
	}
}


// Parse all save files earlier than normal so that we can re-reserve existing IDs before
// lua code gets a chance to reserve any. This helps prevent ID shifting.
static void RestoreRunIds() {
	std::filesystem::path folderPath = GetSaveDataRoot();

	if (std::filesystem::exists(folderPath) && std::filesystem::is_directory(folderPath)) {
		ZHL::Log("[VirtualGridRooms] Reading all save data on startup to restore IDs from ongoing runs...\n");
		for (const auto& entry : std::filesystem::directory_iterator(folderPath)) {
			if (entry.is_regular_file()) {
				VirtualGridRooms::ReadGameState(entry.path().stem().string());
				s_SaveStates[0].rooms.clear();
			}
		}
		ZHL::Log("[VirtualGridRooms] ID restoration completed.\n");
	}
}
HOOK_GLOBAL(IsaacStartup, (int param1, int param2, int param3) -> void, _X86_) {
	RestoreRunIds();
	super(param1, param2, param3);
}

bool __stdcall asm_is_valid_grid_index(int idx) {
    return VirtualGridRooms::IsValidGridIdx(idx);
}
static void Patch_GameStartRoomTransition_GridIndexCheck() {
    void* addr = sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Game_StartRoomTransition_GridIndexCheck);
    ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);

    ASMPatch patch;
    patch.PreserveRegisters(savedRegisters)
        .Push(ASMPatch::Registers::EBX)
        .AddInternalCall(asm_is_valid_grid_index)
        .AddBytes("\x84\xc0") // TEST AL, AL
        .RestoreRegisters(savedRegisters)
        .AddRelativeJump((char*)addr + 0x5);
    sASMPatcher.PatchAt(addr, &patch);

    sASMPatcher.FlatPatch((char*)addr + 0x5, "\x0f\x84", 2); // convert JA into a JZ
}

static bool __stdcall IsAnyOffGridRoom(RoomDescriptor* room) {
	return room->GridIndex < 0;
}
static void PatchLoadRoomInitDoorsA() {
	void* addr = sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Level_LoadRoom_OffGridRoomDoors_A);

	ZHL::Log("[REPENTOGON] Patching Level::LoadRoom to properly load custom off-grid room doors @ %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::ESI)
		.AddInternalCall(IsAnyOffGridRoom)
		.AddBytes("\x3C\x01") // cmp al, 0x1
		.RestoreRegisters(savedRegisters)
		.AddRelativeJump((char*)addr + 0x7);
	sASMPatcher.PatchAt(addr, &patch);
}

static bool __stdcall IsDevilRoomOrCustomOffGridRoom(int idx) {
	return idx == -1 || idx < -NUM_OFF_GRID_ROOMS;
}
static void PatchLoadRoomInitDoorsB() {
	void* addr = sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Level_LoadRoom_OffGridRoomDoors_B);

	ZHL::Log("[REPENTOGON] Patching Level::LoadRoom to properly load custom off-grid room doors @ %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.AddBytes(ByteBuffer().AddAny((char*)addr, 0x3))
		.PreserveRegisters(savedRegisters)
		.Push(ASMPatch::Registers::EAX)
		.AddInternalCall(IsDevilRoomOrCustomOffGridRoom)
		.AddBytes("\x3C\x01") // cmp al, 0x1
		.RestoreRegisters(savedRegisters)
		.AddRelativeJump((char*)addr + 0x6);
	sASMPatcher.PatchAt(addr, &patch);
}

void VirtualGridRooms::ApplyPatches() {
	// Allows "invalid" negative GridRoom indices to pass a check in ChangeRoom.
	sASMPatcher.FlatPatch(sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Level_ChangeRoom_NegativeGridRoomCheck), "\x90\x90\x90", 3);

    Patch_GameStartRoomTransition_GridIndexCheck();
	PatchLoadRoomInitDoorsA();
	PatchLoadRoomInitDoorsB();
}
