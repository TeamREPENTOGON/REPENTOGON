#pragma once

#include <string>
#include <unordered_map>

#include "IsaacRepentance.h"
#include "../XMLData.h"
#include "../../VirtualRoomConfig/VirtualRoomSetManager.h"

namespace StageManager {

static const std::unordered_map<int, int> s_VanillaStageAchievements = {
	{ STB_CELLAR, 86 },
	{ STB_CATACOMBS, 87 },
	{ STB_NECROPOLIS, 88 },
	{ STB_BURNING_BASEMENT, 342 },
	{ STB_FLOODED_CAVES, 343 },
	{ STB_DANK_DEPTHS, 344 },
	{ STB_SCARRED_WOMB, 345 },
	{ STB_DROSS, 412 },
	{ STB_ASHPIT, 413 },
	{ STB_GEHENNA, 414 },
};

static void ParseOptionalBoolean(const std::string& attr, std::optional<bool>& out) {
	if (attr == "true") {
		out = true;
	} else if (attr == "false") {
		out = false;
	}
}

static std::vector<std::string> SplitString(const std::string& s, char delimiter = ',') {
	std::vector<std::string> tokens;
	std::string token;
	std::istringstream stream(s);

	while (std::getline(stream, token, delimiter)) {
		tokens.push_back(token);
	}
	return tokens;
}

class StageConfig {
public:
	static void PostLoadStages();

	StageConfig() = delete;

	// Note that the constructor does not currently populate _stageType, _levelStage, or _greedLevelStage (and _mode for vanilla stages).
	// These are computed in PostLoadStages.
	StageConfig(uint32_t stageId) {
		_stageId = stageId;
		_configStage._id = stageId;
		XMLAttributes xmlData = XMLStuff.StageData->GetNodeById(stageId);
		XMLAttributes baseXmlData = xmlData;

		_baseStageId = _stageId;
		_hidden = stageId == STB_MORTIS;
		_disableQuests = false;

		_isFlooded = stageId == STB_DOWNPOUR || stageId == STB_DROSS;
		_isRainy = stageId == STB_DOWNPOUR || stageId == STB_DROSS;
		_hasThunder = stageId == STB_DOWNPOUR;
		_dripChance = 0.0f;  // Not bothering to deduce all the vanilla values for this, don't need it.
		_emberChance = 0.0f;
		_hasDustStorm = stageId == STB_ASHPIT;
		_noBugs = false;
		_isVoidLike = stageId == STB_THE_VOID;
		_mode = -1;
		_singleFloor = false;  // Special behaviour, for custom stages only
		_singleSecondFloor = false;
		_numGenerationLoopsModifier = 0;
		_noHorsemen = false;

		if (stageId >= NUM_STB) {
			// Custom Stage
			int baseStage = std::atoi(xmlData["basestage"].c_str());
			if (baseStage <= STB_SPECIAL_ROOMS || (baseStage >= STB_UNUSED1 && baseStage <= STB_ULTRA_GREED) || baseStage >= NUM_STB) {
				g_Game->GetConsole()->PrintError("stages.xml ERROR: Invalid basestage " + std::to_string(baseStage) + " defined for custom stage: " + xmlData["name"]);
				baseStage = 1;
				_hidden = true;
			} else {
				_hidden = xmlData["hidden"] == "true";
			}
			baseXmlData = XMLStuff.StageData->GetNodeById(baseStage);
			_baseStageId = baseStage;

			_achievement = std::atoi(xmlData["achievement"].c_str());
			_disableQuests = xmlData["noquests"] == "true";

			_singleSecondFloor = xmlData["singlefloor"] == "second";
			_singleFloor = _singleSecondFloor || xmlData["singlefloor"] == "true" || xmlData["singlefloor"] == "first";
			_numGenerationLoopsModifier = std::atoi(xmlData["sizemodifier"].c_str());

			ParseOptionalBoolean(xmlData["treasure"], _treasureRooms);
			ParseOptionalBoolean(xmlData["shop"], _shops);
			ParseOptionalBoolean(xmlData["bedroom"], _bedrooms);
			ParseOptionalBoolean(xmlData["otherspecialrooms"], _otherSpecialRooms);

			for (const std::string& str : SplitString(xmlData["roomfilter"])) {
				int roomType = std::atoi(str.c_str());
				if (roomType > 0 && roomType < NUM_ROOMTYPES) {
					_roomFilter.insert(roomType);
				}
			}

			_isFlooded = xmlData["flooded"] == "true";
			_isRainy = xmlData["rain"] == "true";
			_hasThunder = xmlData["thunder"] == "true";
			_hasDustStorm = xmlData["duststorm"] == "true";
			_noBugs = xmlData["nobugs"] == "true";
			_isVoidLike = false;  // _baseStageId == STB_THE_VOID && xmlData["mimicvoid"] == "true";
			_dripChance = (float)std::clamp(std::atof(xmlData["dripchance"].c_str()), 0.0, 1.0);
			_emberChance = (float)std::clamp(std::atof(xmlData["emberchance"].c_str()), 0.0, 1.0);
			_noHorsemen = xmlData["nohorsemen"] == "true";

			if (xmlData["mode"] == "0") {
				_mode = 0;  // No greed mode
			} else if (xmlData["mode"] == "1") {
				_mode = 1;  // Greed mode only
			}

			for (ModEntry* mod : g_Manager->GetModManager()->_mods) {
				std::string modid = mod->GetId() ? mod->GetId() : "";
				if (modid.empty()) {
					modid = mod->GetDir();
				}
				if (modid == xmlData["sourceid"]) {
					_mod = mod;
					break;
				}
			}
		} else {
			// Vanilla Stage
			if (s_VanillaStageAchievements.count(stageId)) {
				_achievement = s_VanillaStageAchievements.at(stageId);
			} else {
				_achievement = 0;
			}
		}

		std::string root = xmlData["root"];
		if (root.empty()) {
			root = "rooms/";
		}

		std::string greedRoot = xmlData["greedroot"];
		if (greedRoot.empty()) {
			greedRoot = "rooms/greed/";
		}

		_binary = root + xmlData["path"];
		_greedBinary = greedRoot + xmlData["path"];

		std::string bossGfxRoot = xmlData["bossgfxroot"];
		if (bossGfxRoot.empty()) {
			bossGfxRoot = "gfx/ui/boss/";
		}

		std::string playerSpot = xmlData["playerspot"];
		if (playerSpot.empty()) {
			playerSpot = baseXmlData["playerspot"];
		}
		_configStage._playerSpot = bossGfxRoot + playerSpot;

		std::string bossSpot = xmlData["bossspot"];
		if (bossSpot.empty()) {
			bossSpot = baseXmlData["bossspot"];
		}
		_configStage._bossSpot = bossGfxRoot + bossSpot;
		
		_englishName = xmlData["name"];
		_configStage._displayName = xmlData["untranslatedname"];
		if (_configStage._displayName.empty()) {
			_configStage._displayName = _englishName;
		}

		_configStage._suffix = xmlData["suffix"];
		if (!_configStage._suffix.empty() && _configStage._suffix.front() != '_') {
			_configStage._suffix = '_' + _configStage._suffix;
		}
		_configStage._musicId = std::atoi(xmlData["music"].c_str());
		_configStage._backdrop = std::atoi(xmlData["backdrop"].c_str());

		if (stageId >= NUM_STB) {
			VirtualRoomSetManager::TryInitializeSet(stageId);
			if (!_binary.empty()) {
				VirtualRoomSetManager::detail::AddStbRooms(stageId, 0, _binary);
			}
			if (!_greedBinary.empty()) {
				VirtualRoomSetManager::detail::AddStbRooms(stageId, 1, _greedBinary);
			}
		}
	}

	void GotoStage(bool second) const;

	inline void Load() const {
		RoomConfig_Stage& stage = g_Game->GetRoomConfig()->_stages[_baseStageId];
		stage._displayName = _configStage._displayName;
		stage._playerSpot = _configStage._playerSpot;
		stage._bossSpot = _configStage._bossSpot;
		stage._suffix = _configStage._suffix;
		stage._musicId = _configStage._musicId;
		stage._backdrop = _configStage._backdrop;
	}

	inline int GetStageId() const {
		return _stageId;
	}

	inline int GetBaseStageId() const {
		return _baseStageId;
	}

	inline RoomConfig_Stage& GetConfigStage() {
		return _configStage;
	}

	inline const std::string& GetName() const {
		return _configStage._displayName;
	}

	inline const std::string& GetEnglishName() const {
		return _englishName;
	}

	inline int GetBackdropType() const {
		return _configStage._backdrop;
	}

	inline bool IsVanilla() const {
		return _stageId < NUM_STB;
	}

	inline bool IsCustom() const {
		return !IsVanilla();
	}

	inline bool IsHidden() const {
		return _hidden;
	}

	inline int GetNumGenerationLoopsModifier() const {
		return _numGenerationLoopsModifier;
	}

	inline int GetAchievement() const {
		return _achievement;
	}

	inline bool DisableQuests() const {
		return _disableQuests;
	}

	inline bool IsFlooded() const {
		return _isFlooded;
	}

	inline bool HasDustStorm() const {
		return _hasDustStorm;
	}
	
	inline bool IsRainy() const {
		return _isRainy;
	}
	
	inline bool HasThunder() const {
		return _hasThunder;
	}
	
	inline bool NoBugs() const {
		return _noBugs;
	}

	inline bool IsVoidLike() const {
		return _isVoidLike;
	}

	inline bool IsSingleFloor() const {
		return _singleFloor;
	}
	
	inline float GetDripChance() const {
		return _dripChance;
	}

	inline float GetEmberChance() const {
		return _emberChance;
	}

	inline bool IsAvailableInMode(int mode) const {
		assert(mode == 0 || mode == 1);
		if (_mode > -1 && _mode != mode) {
			return false;
		}
		if (IsCustom()) {
			// Validate that there are actually rooms available.
			return VirtualRoomSetManager::GetSet(_stageId, mode).size() > 0;
		}
		return true;
	}

	inline bool IsAvailableInCurrentMode() const {
		return IsAvailableInMode(g_Game->GetMode());
	}

	inline bool CanSpawnNaturally() const {
		if (_hidden) {
			return false;
		}

		if (_achievement > 0 && !g_Manager->GetPersistentGameData()->Unlocked(_achievement)) {
			return false;
		}

		return IsAvailableInCurrentMode();
	}

	inline int GetStageType() const {
		return _stageType;
	}

	inline bool IsAltPath() const {
		return _stageType == STAGETYPE_REPENTANCE || _stageType == STAGETYPE_REPENTANCE_B;
	}

	inline int GetLevelStage(bool second, int mode) const {
		assert(mode == 0 || mode == 1);
		if (mode == 1) {
			return _greedLevelStage;
		} else if (_levelStage <= 0 || _levelStage >= STAGE4_2) {
			return _levelStage;
		} else if (_singleFloor) {
			return _levelStage + _singleSecondFloor;
		}
		return _levelStage + second;
	}

	inline int GetLevelStage(bool second) const {
		return GetLevelStage(second, g_Game->GetMode());
	}

	inline int GetFloor(const int levelStage) const {
		if (levelStage >= GetLevelStage(/*second=*/true)) {
			return 2;
		}
		return 1;
	}

	ModEntry* GetMod() const {
		return _mod;
	}

	std::optional<bool> GetTreasureOverride() const {
		return _treasureRooms;
	}

	std::optional<bool> GetShopOverride() const {
		return _shops;
	}

	std::optional<bool> GetOtherSpecialRoomsOverride() const {
		return _otherSpecialRooms;
	}

	std::optional<bool> GetBedroomsOverride() const {
		return _bedrooms;
	}

	const std::set<int>& GetRoomFilter() const {
		return _roomFilter;
	}

	bool AllowHorsemen() const {
		if (_noHorsemen || IsAltPath()) {
			return false;
		}
		// This is just a general check if horsemen can spawn on the stage at all, rather than being LevelStage-specific.
		const int levelStage = GetLevelStage(false);
		return levelStage >= STAGE1_1 && levelStage <= STAGE4_2;
	}

	RoomConfig_Room* GetStartingRoom() const {
		if (_stageId == STB_CHEST || _stageId == STB_DARK_ROOM) {
			if (RoomConfig_Room* room = g_Game->GetRoomConfig()->GetRoomByStageTypeAndVariant(_stageId, ROOM_DEFAULT, 0, -1)) {
				return room;
			}
		}
		return g_Game->GetRoomConfig()->GetRoomByStageTypeAndVariant(STB_SPECIAL_ROOMS, ROOM_DEFAULT, 2, -1);
	}

protected:
	int _stageType = -1;
	int _levelStage = -1;
	int _greedLevelStage = -1;

private:
	uint32_t _stageId;
	uint32_t _baseStageId;

	std::string _binary;
	std::string _greedBinary;

	std::string _englishName;
	
	// Holds core vanilla attributes for a stage.
	// Note: the RoomSets here are always unpopulated, even for vanilla stages.
	// Vanilla RoomSets are not moved from the vanilla array.
	RoomConfig_Stage _configStage{};

	// Custom stage attributes
	bool _hidden;
	bool _singleFloor;
	bool _singleSecondFloor;
	int _numGenerationLoopsModifier;
	bool _disableQuests;
	bool _noBugs;
	bool _isFlooded;
	bool _isRainy;
	bool _hasThunder;
	bool _hasDustStorm;
	bool _isVoidLike;
	float _dripChance;
	float _emberChance;
	int _achievement;
	int _mode;
	ModEntry* _mod = nullptr;

	std::optional<bool> _treasureRooms;
	std::optional<bool> _shops;
	std::optional<bool> _otherSpecialRooms;
	std::optional<bool> _bedrooms;
	std::set<int> _roomFilter;
	bool _noHorsemen;
};

size_t GetNumStages();
StageConfig* GetStage(uint32_t id);
StageConfig* GetStageByName(std::string name);
std::vector<StageConfig*> GetStagesByLevel(int levelStage);

class StageOverride {
public:
	inline bool Flush() {
		if (_customStageId > 0) {
			if (StageConfig* customStage = GetStage(_customStageId)) {
				if (StageConfig* vanillaStage = GetStage(customStage->GetBaseStageId())) {
					vanillaStage->Load();
				}
			}
			_customStageId = 0;
			return true;
		}
		return false;
	}

	inline void Load(const StageConfig& customStage) {
		Flush();
		if (customStage.IsCustom()) {
			_customStageId = customStage.GetStageId();
			customStage.Load();
		}
	}
	inline void Load(const uint32_t customStageId) {
		if (StageConfig* customStage = GetStage(customStageId)) {
			Load(*customStage);
		} else {
			Flush();
		}
	}

	inline bool HasOverride() {
		return _customStageId > 0;
	}

	inline uint32_t GetVanillaStageID() {
		if (_customStageId > 0) {
			if (StageConfig* stage = GetStage(_customStageId)) {
				return stage->GetBaseStageId();
			}
		}
		return 0;
	}

	inline uint32_t GetCustomStageID() {
		return _customStageId;
	}

	inline bool IsOverridden(const uint32_t vanillaStageId) {
		return GetVanillaStageID() == vanillaStageId;
	}

private:
	uint32_t _customStageId = 0;
};

StageOverride& GetOverride(int slot);
StageOverride& GetCurrentOverride();
StageConfig* GetCurrentCustomStage();
int GetCurrentStageId();
StageConfig* GetCurrentStage();
bool DisableVanillaQuests();

}  // namespace StageManager
