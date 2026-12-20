#include "EntitySaveStateEx.h"

#include <memory>
#include <unordered_map>
#include <fstream>

#include "IsaacRepentance.h"
#include "document.h" // rapidjson
#include "writer.h" // rapidjson
#include "stringbuffer.h" // rapidjson
#include "../Utils/StringUtils.h"
#include "../MiscFunctions.h"
#include "../Patches/EntityPlus.h"
#include "../Patches/ItemSpoofSystem.h"
#include "../Patches/CustomModManager.h"

namespace EntitySaveStateEx {

namespace {

// Map within which we store all of the current save states.
std::unordered_map<uint32_t, std::unique_ptr<EntitySaveStateEx>> ENTITY_SAVE_STATES;

// Identifies the current "format" of the json file. Incrementing this if we ever have to
// make a significant change to the format of the json file can allow us to invalidate any
// pre-existing states. Updating this is not necessary to add new types or data.
constexpr uint32_t JSON_FORMAT_VERSION = 1;

// JSON constants
constexpr char kVersion[] = "Version";
constexpr char kChecksum[] = "Checksum";
constexpr char kID[] = "ID";
constexpr char kType[] = "Type";
constexpr char kData[] = "Data";
constexpr char kEntitySaveStates[] = "EntitySaveStates";

// Fetches a pointer to the EntitySaveStateEx for the given ESSM ID, initializing it
// for the provided type if necessary. If `reset` is true, will always delete any
// existing data and re-initialize it. Result can be nullptr if the entity type is not
// supported by EntitySaveStateEx. Intended for internal use only.
EntitySaveStateEx* GetEntitySaveStateEx(const uint32_t id, const int type, const bool reset) {
	if (reset || !ENTITY_SAVE_STATES[id] || ENTITY_SAVE_STATES[id]->GetType() != type) {
		if (type == ENTITY_PLAYER) {
			ENTITY_SAVE_STATES[id] = std::make_unique<PlayerSaveStateEx>(type);
		} else if (type == ENTITY_FAMILIAR) {
			ENTITY_SAVE_STATES[id] = std::make_unique<FamiliarSaveStateEx>(type);
		} else if (type == ENTITY_PICKUP) {
			ENTITY_SAVE_STATES[id] = std::make_unique<PickupSaveStateEx>(type);
		} else {
			ENTITY_SAVE_STATES[id] = std::make_unique<EntitySaveStateEx>(type);
		}
	}
	return ENTITY_SAVE_STATES[id].get();
}

}  // namespace

// ----------------------------------------------------------------------------------------------------
// Entity (Shared)

void EntitySaveStateEx::Save(Entity& entity) {
	if (EntityPlus* entityPlus = GetEntityPlus(&entity)) {
		_minimapIconOverride = entityPlus->minimapIconOverride;
	}
}

void EntitySaveStateEx::Restore(Entity& entity) {
	if (EntityPlus* entityPlus = GetEntityPlus(&entity)) {
		entityPlus->minimapIconOverride = _minimapIconOverride;
	}
}

static void SerializeMinimapIcon(const MinimapIcon& icon, rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) {
	rapidjson::Value entry(rapidjson::kObjectType);
	entry.AddMember("group", rapidjson::StringRef(icon.GetGroup().c_str()), allocator);
	entry.AddMember("animation", rapidjson::StringRef(icon.GetAnimation().c_str()), allocator);
	entry.AddMember("frame", icon.GetFrame(), allocator);
	entry.AddMember("priority", icon.GetPriority(), allocator);
	if (!icon.GetModID().empty()) {
		entry.AddMember("mod", rapidjson::StringRef(icon.GetModID().c_str()), allocator);
	}
	node.AddMember("minimapIconOverride", entry, allocator);
}
void EntitySaveStateEx::Serialize(rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) {
	if (_minimapIconOverride.has_value()) {
		SerializeMinimapIcon(*_minimapIconOverride, node, allocator);
	}
}

static std::optional<MinimapIcon> DeserializeMinimapIcon(const rapidjson::Value& node) {
	if (!node.HasMember("minimapIconOverride") || !node["minimapIconOverride"].IsObject())
		return std::nullopt;

	auto& jsonIcon = node["minimapIconOverride"];
	const bool valid = jsonIcon.HasMember("group") && jsonIcon["group"].IsString()
		&& jsonIcon.HasMember("animation") && jsonIcon["animation"].IsString()
		&& jsonIcon.HasMember("frame") && jsonIcon["frame"].IsInt()
		&& jsonIcon.HasMember("priority") && jsonIcon["priority"].IsInt();

	if (!valid) return std::nullopt;

	ModEntry* mod = nullptr;

	if (jsonIcon.HasMember("mod")) {
		if (jsonIcon["mod"].IsString()) {
			std::string modid = jsonIcon["mod"].GetString();
			mod = GetModByXMLDataID(modid);
		}
		if (!mod) {
			return std::nullopt;
		}
	}

	MinimapIcon icon(jsonIcon["group"].GetString(), jsonIcon["animation"].GetString(), jsonIcon["frame"].GetInt(), jsonIcon["priority"].GetInt(), mod);

	if (icon.IsValid()) {
		return icon;
	}
	return std::nullopt;
}
void EntitySaveStateEx::Deserialize(const rapidjson::Value& node) {
	_minimapIconOverride = DeserializeMinimapIcon(node);
}

// ----------------------------------------------------------------------------------------------------
// EntityPlayer

void PlayerSaveStateEx::Save(Entity& entity) {
	EntitySaveStateEx::Save(entity);

	Entity_Player* player = entity.ToPlayer();
	if (!player) return;

	Entity_Player* twin = player->GetTwinPlayer();
	if (twin) {
		// The "main twin" is just whichever has the lower index.
		_mainTwinIndex = std::min(player->_playerIndex, twin->_playerIndex);
	} else {
		_mainTwinIndex = -1;
	}

    if (EntityPlayerPlus* playerPlus = GetEntityPlayerPlus(player)) {
        _innateCollectibles = playerPlus->itemSpoofs.GetCollectibleSpoof().SaveInnateItems();
        _innateTrinkets = playerPlus->itemSpoofs.GetTrinketSpoof().SaveInnateItems();
    }
}

void PlayerSaveStateEx::Restore(Entity& entity) {
	EntitySaveStateEx::Restore(entity);

	Entity_Player* player = entity.ToPlayer();
	if (!player) return;

	if (EntityPlayerPlus* playerPlus = GetEntityPlayerPlus(player)) {
		playerPlus->restoreTwinID = _mainTwinIndex;
        playerPlus->itemSpoofs.GetCollectibleSpoof().LoadInnateItems(_innateCollectibles);
        playerPlus->itemSpoofs.GetTrinketSpoof().LoadInnateItems(_innateTrinkets);
	}
}

void PlayerSaveStateEx::Serialize(rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) {
	EntitySaveStateEx::Serialize(node, allocator);

	if (_mainTwinIndex > -1) {
		node.AddMember("mainTwinIndex", _mainTwinIndex, allocator);
	}

    if (!_innateCollectibles.empty()) {
        ZHL::Log("[PlayerSaveStateEx] [INFO] - Serializing Innate Collectibles...");
        node.AddMember("innateCollectibles", ItemSpoofSystem::SerializeInnateItems(_innateCollectibles, allocator), allocator);
    }
    if (!_innateTrinkets.empty()) {
        ZHL::Log("[PlayerSaveStateEx] [INFO] - Serializing Innate Trinkets...");
        node.AddMember("innateTrinkets", ItemSpoofSystem::SerializeInnateItems(_innateTrinkets, allocator), allocator);
    }
}

void PlayerSaveStateEx::Deserialize(const rapidjson::Value& node) {
	EntitySaveStateEx::Deserialize(node);

	if (node.HasMember("mainTwinIndex") && node["mainTwinIndex"].IsInt()) {
		_mainTwinIndex = node["mainTwinIndex"].GetInt();
	} else {
		_mainTwinIndex = -1;
	}

    if (node.HasMember("innateCollectibles")) {
        ZHL::Log("[PlayerSaveStateEx] [INFO] - Deserializing Innate Collectibles...");
        _innateCollectibles = ItemSpoofSystem::DeserializeInnateItems(node["innateCollectibles"]);
    }
    if (node.HasMember("innateTrinkets")) {
        ZHL::Log("[PlayerSaveStateEx] [INFO] - Deserializing Innate Trinkets...");
        _innateTrinkets = ItemSpoofSystem::DeserializeInnateItems(node["innateTrinkets"]);
    }
}

// ----------------------------------------------------------------------------------------------------
// EntityFamiliar (stub)

void FamiliarSaveStateEx::Save(Entity& entity) {
	EntitySaveStateEx::Save(entity);
}
void FamiliarSaveStateEx::Restore(Entity& entity) {
	EntitySaveStateEx::Restore(entity);
}
void FamiliarSaveStateEx::Serialize(rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) {
	EntitySaveStateEx::Serialize(node, allocator);
}
void FamiliarSaveStateEx::Deserialize(const rapidjson::Value& node) {
	EntitySaveStateEx::Deserialize(node);
}

// ----------------------------------------------------------------------------------------------------
// EntityPickup

void PickupSaveStateEx::Save(Entity& entity) {
	EntitySaveStateEx::Save(entity);

	Entity_Pickup* pickup = entity.ToPickup();
	if (!pickup) return;

	if (EntityPickupPlus* pickupPlus = GetEntityPickupPlus(pickup)) {
		_canRerollOverride = pickupPlus->canRerollOverride;
	}
}
void PickupSaveStateEx::Restore(Entity& entity) {
	EntitySaveStateEx::Restore(entity);

	Entity_Pickup* pickup = entity.ToPickup();
	if (!pickup) return;

	if (EntityPickupPlus* pickupPlus = GetEntityPickupPlus(pickup)) {
		pickupPlus->canRerollOverride = _canRerollOverride;
	}
}

void PickupSaveStateEx::Serialize(rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) {
	EntitySaveStateEx::Serialize(node, allocator);

	if (_canRerollOverride.has_value()) {
		node.AddMember("canRerollOverride", *_canRerollOverride, allocator);
	}
}

void PickupSaveStateEx::Deserialize(const rapidjson::Value& node) {
	EntitySaveStateEx::Deserialize(node);

	if (node.HasMember("canRerollOverride") && node["canRerollOverride"].IsBool()) {
		_canRerollOverride = node["canRerollOverride"].GetBool();
	} else {
		_canRerollOverride = std::nullopt;
	}
}

// ----------------------------------------------------------------------------------------------------
// General Handling

EntitySaveStateEx* GetEntity(EntitySaveState& state) {
	if (std::optional<uint32_t> essmid = EntitySaveStateManagement::EntitySaveState_GetHijackID(state)) {
		return GetEntitySaveStateEx(*essmid, state.type, /*reset=*/false);
	}
	return nullptr;
}

PlayerSaveStateEx* GetPlayer(EntitySaveState& state) {
	return dynamic_cast<PlayerSaveStateEx*>(GetEntity(state));
}

FamiliarSaveStateEx* GetFamiliar(EntitySaveState& state) {
	return dynamic_cast<FamiliarSaveStateEx*>(GetEntity(state));
}

PickupSaveStateEx* GetPickup(EntitySaveState& state) {
	return dynamic_cast<PickupSaveStateEx*>(GetEntity(state));
}

void CopySaveStates(const std::vector<std::pair<uint32_t, uint32_t>>& idsToCopy) {
	for (const auto [sourceId, targetId] : idsToCopy) {
		if (ENTITY_SAVE_STATES[sourceId]) {
			ENTITY_SAVE_STATES[targetId] = ENTITY_SAVE_STATES[sourceId]->Copy();
		} else {
			ENTITY_SAVE_STATES.erase(targetId);
		}
	}
}

void ClearSaveStates(const std::vector<uint32_t>& idsToClear) {
	for (const uint32_t id : idsToClear) {
		ENTITY_SAVE_STATES.erase(id);
	}
}

void SaveEntity(Entity& entity, const uint32_t id) {
	if (EntitySaveStateEx* state = GetEntitySaveStateEx(id, entity._type, /*reset=*/true)) {
		state->Save(entity);
	}
}

void RestoreEntity(Entity& entity, const uint32_t id) {
	if (EntitySaveStateEx* state = GetEntitySaveStateEx(id, entity._type, /*reset=*/false)) {
		state->Restore(entity);
	}
}

// ----------------------------------------------------------------------------------------------------
// Save File Handling

static inline std::string GetSaveFilePath(const std::string& filename) {
	return REPENTOGON::StringFormat("%s/EntitySaveStateManagement/ex_%s.json", REPENTOGON::GetRepentogonDataPath(), filename.c_str());
}

void WriteSaveFile(const std::string& filename, const std::vector<EntitySaveStateManagement::detail::SaveData::SerializeIdPair>& writeEntityIdPairs) {
	std::filesystem::path filePath = GetSaveFilePath(filename);
	ZHL::Log("[EntitySaveStateEx] [INFO] - Writing state to file: %s\n", filePath.string().c_str());

	// Initialize directory, if needed
	try {
		std::filesystem::path directory = filePath.parent_path();
		if (!directory.empty() && !std::filesystem::exists(directory)) {
			std::filesystem::create_directories(directory);
		}
	} catch (const std::filesystem::filesystem_error& e) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - Filesystem error attempting to create directories for state: %s\n", e.what());
		return;
	}

	// Open file
	std::ofstream file(filePath);
	if (!file) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - Failed to open file for writing.\n");
		return;
	}

	// Initialize JSON document
	rapidjson::Document doc;
	doc.SetObject();
	doc.AddMember(kVersion, JSON_FORMAT_VERSION, doc.GetAllocator());
	doc.AddMember(kChecksum, g_Manager->_gamestate._checksum, doc.GetAllocator());

	// Create EntitySaveStates
	rapidjson::Value entityStates(rapidjson::kArrayType);
	for (const auto& idPair : writeEntityIdPairs) {
		if (EntitySaveStateEx* state = ENTITY_SAVE_STATES[idPair.realId].get()) {
			rapidjson::Value serializedData(rapidjson::kObjectType);
			state->Serialize(serializedData, doc.GetAllocator());
			if (!serializedData.ObjectEmpty()) {
				rapidjson::Value entry(rapidjson::kObjectType);
				entry.AddMember(kID, idPair.serializeId, doc.GetAllocator());
				entry.AddMember(kType, state->GetType(), doc.GetAllocator());
				entry.AddMember(kData, serializedData, doc.GetAllocator());
				entityStates.PushBack(entry, doc.GetAllocator());
			}
		}
	}
	doc.AddMember(kEntitySaveStates, entityStates, doc.GetAllocator());

	// Write the file
	rapidjson::StringBuffer buffer;
	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);
	file << buffer.GetString() << std::endl;

	ZHL::Log("[EntitySaveStateEx] [INFO] - Successfully wrote state.\n");
}

void LoadSaveFile(const std::string& filename, const std::vector<EntitySaveStateManagement::detail::SaveData::SerializeIdPair>& restoreEntityIdPairs) {
	// Clear any existing data.
	ENTITY_SAVE_STATES.clear();

	std::filesystem::path filePath = GetSaveFilePath(filename);
	if (!std::filesystem::exists(filePath)) {
		// Nothing to restore.
		return;
	}

	ZHL::Log("[EntitySaveStateEx] [INFO] - Loading state from file: %s\n", filePath.string().c_str());

	rapidjson::Document doc;

	// Open file for reading
	std::ifstream stream(filePath);
	if (!stream) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - Failed to open file for reading.\n");
		return;
	}

	// Read and parse the json from the file
	std::string content((std::istreambuf_iterator<char>(stream)), (std::istreambuf_iterator<char>()));
	doc.Parse(content.c_str());

	if (doc.HasParseError()) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - Failed to parse json file: %d\n", doc.GetParseError());
		return;
	}
	if (!doc.IsObject()) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - Root of json file is not a valid Object (actual type %d)\n", doc.GetType());
		return;
	}

	// Validate version
	if (!doc.HasMember(kVersion) || !doc[kVersion].IsUint() || doc[kVersion].GetUint() != JSON_FORMAT_VERSION) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - State version mismatch, data will not be loaded.\n");
		return;
	}

	// Validate checksum
	if (!doc.HasMember(kChecksum) || !doc[kChecksum].IsUint() || doc[kChecksum].GetUint() != g_Manager->_gamestate._checksum) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - Checksum mismatch, data will not be loaded.\n");
		return;
	}

	// Process restoreEntityIdPairs into a map to more easily reference later.
	std::unordered_map<uint32_t, uint32_t> idMap;
	for (const auto& idPair : restoreEntityIdPairs) {
		idMap[idPair.serializeId] = idPair.realId;
	}

	// Read the EntitySaveStates
	if (!doc.HasMember(kEntitySaveStates) || !doc[kEntitySaveStates].IsArray()) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - File contains no save state array!\n");
		return;
	}
	for (const auto& jsonSaveState : doc[kEntitySaveStates].GetArray()) {
		if (!jsonSaveState.IsObject()) {
			ZHL::Log("[EntitySaveStateEx] [ERROR] - Skipping non-object entry!\n");
			continue;
		}

		if (!jsonSaveState.HasMember(kID) || !jsonSaveState[kID].IsInt()) {
			ZHL::Log("[EntitySaveStateEx] [ERROR] - Skipping entry with no ID!\n");
			continue;
		}
		const int serializeId = jsonSaveState[kID].GetInt();

		if (idMap.find(serializeId) == idMap.end()) {
			ZHL::Log("[EntitySaveStateEx] [ERROR] - Skipping entry with unexpected ID!\n");
			continue;
		}
		const int realId = idMap[serializeId];

		if (!jsonSaveState.HasMember(kType) || !jsonSaveState[kType].IsInt()) {
			ZHL::Log("[EntitySaveStateEx] [ERROR] - Skipping entry with no Type!\n");
			continue;
		}
		const int type = jsonSaveState[kType].GetInt();

		if (!jsonSaveState.HasMember(kData) || !jsonSaveState[kData].IsObject()) {
			ZHL::Log("[EntitySaveStateEx] [ERROR] - Skipping entry with no Data!\n");
			continue;
		}
		const auto& jsonData = jsonSaveState[kData];

		if (EntitySaveStateEx* state = GetEntitySaveStateEx(realId, type, /*reset=*/true)) {
			state->Deserialize(jsonData);
		}
	}

	ZHL::Log("[EntitySaveStateEx] [INFO] - Successfully loaded state.\n");
}

void DeleteSaveFile(const std::string& filename) {
	try {
		std::filesystem::path filePath = GetSaveFilePath(filename);
		if (std::filesystem::exists(filePath)) {
			ZHL::Log("[EntitySaveStateEx] [INFO] - Deleting state: %s\n", filePath.string().c_str());
			std::filesystem::remove(filePath);
			ZHL::Log("[EntitySaveStateEx] [INFO] - Successfully deleted state.\n");
		}
	} catch (const std::filesystem::filesystem_error& e) {
		ZHL::Log("[EntitySaveStateEx] [ERROR] - Filesystem error attempting to delete save file: %s\n", e.what());
	}
}

}  // EntitySaveStateEx
