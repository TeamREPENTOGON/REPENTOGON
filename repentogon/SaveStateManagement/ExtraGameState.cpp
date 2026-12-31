#include "ExtraGameState.h"

#include <optional>
#include <memory>
#include <filesystem>
#include <fstream>
#include <Log.h>

#include "document.h" // rapidjson
#include "writer.h" // rapidjson
#include "stringbuffer.h" // rapidjson

#include "IsaacRepentance.h"
#include "HookSystem.h"
#include "GameStateManagement.h"
#include "../MiscFunctions.h"
#include "../Patches/MinimapPatches.h"
#include "../Patches/Stages/VirtualGridRooms.h"
#include "../LogUtility.h"
#include "../Patches/Stages/StageManager.h"

namespace ExtraGameState {
namespace {

struct ExState {
	std::map<int, RoomDescriptorEx> Rooms;

	void Clear() {
		Rooms.clear();
	}
};

static ExState s_Data;  // Current state
static ExState s_SaveStates[3];  // Save states

constexpr uint32_t JSON_FORMAT_VERSION = 1;
constexpr char kVersion[] = "Version";
constexpr char kListIndex[] = "ListIndex";
constexpr char kCustomStage[] = "CustomStage";
constexpr char kRoomData[] = "RoomData";

}  // namespace

// ---------- Room Data Management ----------

RoomDescriptorEx* GetRoomData(const int listIndex, const bool init) {
	if (init) {
		return &s_Data.Rooms[listIndex];
	}
	if (auto it = s_Data.Rooms.find(listIndex); it != s_Data.Rooms.end()) {
		return &it->second;
	}
	return nullptr;
}

RoomDescriptorEx* GetRoomData(RoomDescriptor* room, const bool init) {
	return GetRoomData(room->ListIndex, init);
}

static void ResetRoomData(const bool resetLilPortalRoom) {
	if (resetLilPortalRoom) {
		s_Data.Rooms.clear();
	} else {
		for (auto it = s_Data.Rooms.begin(); it != s_Data.Rooms.end(); ) {
			// Custom off-grid rooms use their (negative) GridIndex as their ListIndex too, since that is still unique.
			constexpr int LIL_PORTAL_LIST_IDX = 506 - ROOM_LIL_PORTAL_IDX;
			const int listidx = it->first;
			const bool persistent = listidx == LIL_PORTAL_LIST_IDX || VirtualGridRooms::IsPersistentRoom(listidx);
			if (!persistent) {
				it = s_Data.Rooms.erase(it);
			} else {
				++it;
			}
		}
	}
}

static std::optional<RoomDescriptorEx> GetRoomDataCopy(RoomDescriptor* room) {
	RoomDescriptorEx* data = GetRoomData(room, false);
	if (data) {
		return *data;
	}
	return std::nullopt;
}

static void SwapRoomData(RoomDescriptor* left, RoomDescriptor* right) {
	std::optional<RoomDescriptorEx> leftdata = GetRoomDataCopy(left);
	std::optional<RoomDescriptorEx> rightdata = GetRoomDataCopy(right);

	if (leftdata) {
		s_Data.Rooms[right->ListIndex] = *leftdata;
	} else {
		s_Data.Rooms.erase(right->ListIndex);
	}

	if (rightdata) {
		s_Data.Rooms[left->ListIndex] = *rightdata;
	} else {
		s_Data.Rooms.erase(left->ListIndex);
	}
}

// ---------- State Management ----------

static void ClearState(GameState& state) {
	int slot = GetGameStateSlot(&state);
	s_SaveStates[slot].Clear();
}

static void StoreState(GameState& state) {
	int slot = GetGameStateSlot(&state);
	s_SaveStates[slot] = s_Data;
}

static void RestoreState(GameState& state) {
	int slot = GetGameStateSlot(&state);
	s_Data = s_SaveStates[slot];
}

// ---------- JSON Serialization / Deserialization / IO ----------

static std::string GetSaveFilePath(const std::string& filename) {
	return REPENTOGON::StringFormat("%sExtraGameState/%s.json", REPENTOGON::GetRepentogonDataPath(), filename.c_str());
}

void RoomDescriptorEx::Serialize(rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) const {
	if (_minimapIconOverride.has_value()) {
		SerializeMinimapIcon(*_minimapIconOverride, node, allocator);
	}
}
void RoomDescriptorEx::Deserialize(const rapidjson::Value& node) {
	_minimapIconOverride = DeserializeMinimapIcon(node);
}

void WriteGameState(const std::string& fileName, const int slot) {
	const std::filesystem::path filePath = GetSaveFilePath(fileName);

	ZHL::Log("[ExtraGameState] [INFO] - Writing state to file: %s\n", filePath.string().c_str());

	// Initialize directory, if needed
	try {
		std::filesystem::path directory = filePath.parent_path();
		if (!directory.empty() && !std::filesystem::exists(directory)) {
			std::filesystem::create_directories(directory);
		}
	} catch (const std::filesystem::filesystem_error& e) {
		ZHL::Log("[ExtraGameState] [ERROR] - Filesystem error attempting to create directories for state: %s\n", e.what());
		return;
	}

	// Open file
	std::ofstream file(filePath);
	if (!file) {
		ZHL::Log("[ExtraGameState] [ERROR] - Failed to open file for writing.\n");
		return;
	}

	// Initialize JSON document
	rapidjson::Document doc;
	doc.SetObject();
	doc.AddMember(kVersion, JSON_FORMAT_VERSION, doc.GetAllocator());

	// Write the CustomStage value
	if (auto& stageOverride = StageManager::GetOverride(slot); stageOverride.HasOverride()) {
		if (auto* customStage = StageManager::GetStage(stageOverride.GetCustomStageID()); customStage && customStage->IsCustom()) {
			rapidjson::Value v;
			v.SetString(customStage->GetName().c_str(), customStage->GetName().length(), doc.GetAllocator());
			doc.AddMember(kCustomStage, v, doc.GetAllocator());
		}
	}

	// Write the RoomDescriptorEx data
	rapidjson::Value roomStates(rapidjson::kArrayType);
	for (const auto& [listidx, data] : s_SaveStates[0].Rooms) {
		rapidjson::Value serializedData(rapidjson::kObjectType);
		data.Serialize(serializedData, doc.GetAllocator());
		if (!serializedData.ObjectEmpty()) {
			serializedData.AddMember(kListIndex, listidx, doc.GetAllocator());
			roomStates.PushBack(serializedData, doc.GetAllocator());
		}
	}
	doc.AddMember(kRoomData, roomStates, doc.GetAllocator());

	// Write the file
	rapidjson::StringBuffer buffer;
	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);
	file << buffer.GetString() << std::endl;

	ZHL::Log("[ExtraGameState] [INFO] - Successfully wrote state.\n");
}

void ReadGameState(const std::string& fileName, const int slot) {
	const std::string filePath = GetSaveFilePath(fileName);

	ExState& state = s_SaveStates[0];

	// Clear any existing data.
	state.Clear();

	if (!std::filesystem::exists(filePath)) {
		// Nothing to restore.
		return;
	}

	ZHL::Log("[ExtraGameState] [INFO] - Loading state from file: %s\n", filePath.c_str());

	rapidjson::Document doc;

	// Open file for reading
	std::ifstream stream(filePath);
	if (!stream) {
		ZHL::Log("[ExtraGameState] [ERROR] - Failed to open file for reading.\n");
		return;
	}

	// Read and parse the json from the file
	std::string content((std::istreambuf_iterator<char>(stream)), (std::istreambuf_iterator<char>()));
	doc.Parse(content.c_str());

	if (doc.HasParseError()) {
		ZHL::Log("[ExtraGameState] [ERROR] - Failed to parse json file: %d\n", doc.GetParseError());
		return;
	}
	if (!doc.IsObject()) {
		ZHL::Log("[ExtraGameState] [ERROR] - Root of json file is not a valid Object (actual type %d)\n", doc.GetType());
		return;
	}

	std::optional<std::string> err;

	// Validate version
	std::optional<uint32_t> version = REPENTOGON::Json::ReadIntegerMember<uint32_t>(doc, kVersion, err);
	if (!version || *version != JSON_FORMAT_VERSION) {
		ZHL::Log("[ExtraGameState] [ERROR] - State version mismatch, data will not be loaded.\n");
		return;
	}

	// Read the CustomStage value
	if (auto& json_customstage = REPENTOGON::Json::ReadStringMember(doc, kCustomStage, err)) {
		if (auto* customStage = StageManager::GetStageByName(json_customstage.value())) {
			if (customStage->IsCustom()) {
				StageManager::GetOverride(slot).Load(*customStage);
			} else {
				ZHL::Log("[ExtraGameState] [ERROR] - CustomStage value seemingly refers to a vanilla stage: \"%s\"\n", json_customstage.value().c_str());
			}
		} else {
			ZHL::Log("[ExtraGameState] [ERROR] - CustomStage value does not map to any loaded stage: \"%s\"\n", json_customstage.value().c_str());
		}
	}

	if (!doc.HasMember(kRoomData) || !doc[kRoomData].IsArray()) {
		ZHL::Log("[ExtraGameState] [ERROR] - File contains no room data array!\n");
	} else {
		// Read the RoomDescriptorEx data
		for (const auto& jsonSaveState : doc[kRoomData].GetArray()) {
			if (!jsonSaveState.IsObject()) {
				ZHL::Log("[ExtraGameState] [ERROR] - Skipping non-object entry!\n");
				continue;
			}

			std::optional<int> listIndex = REPENTOGON::Json::ReadIntegerMember<int>(jsonSaveState, kListIndex, err);
			if (!listIndex) {
				ZHL::Log("[ExtraGameState] [ERROR] - Skipping entry with no ID! (%s)\n", err.has_value() ? err->c_str() : "");
				continue;
			}
			if (state.Rooms.count(*listIndex)) {
				ZHL::Log("[ExtraGameState] [ERROR] - Duplicate ListIndex!\n");
			}
			state.Rooms[*listIndex].Deserialize(jsonSaveState);
		}
	}

	ZHL::Log("[ExtraGameState] [INFO] - Successfully loaded state.\n");
}

void DeleteGameState(const std::string& fileName) {
	const std::string filePath = GetSaveFilePath(fileName);
	try {
		std::filesystem::remove(filePath);
	} catch (const std::filesystem::filesystem_error& e) {
		ZHL::Log("[ExtraGameState] ERROR: Filesystem error attempting to delete save file: %s\n", e.what());
	}
}

}  // ExtraGameState

// ---------- Hooks ----------

HOOK_METHOD(Level, reset_room_list, (bool resetLilPortalRoom) -> void) {
	super(resetLilPortalRoom);
	ExtraGameState::ResetRoomData(resetLilPortalRoom);
}

HOOK_METHOD(GameState, Clear, () -> void) {
	super();
	ExtraGameState::ClearState(*this);
}

HOOK_METHOD(Level, RestoreGameState, (GameState* state) -> void) {
	super(state);
	ExtraGameState::RestoreState(*state);
}

HOOK_METHOD(Level, StoreGameState, (GameState* state) -> void) {
	ExtraGameState::StoreState(*state);
	super(state);
}

HOOK_METHOD(Level, swap_rooms, (int leftIdx, int rightIdx) -> void) {
	RoomDescriptor* left = this->GetRoomByIdx(leftIdx, DIMENSION_CURRENT);
	RoomDescriptor* right = this->GetRoomByIdx(rightIdx, DIMENSION_CURRENT);

	ExtraGameState::SwapRoomData(left, right);

	super(leftIdx, rightIdx);
}
