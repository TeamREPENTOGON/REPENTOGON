#include "IsaacRepentance.h"
#include "Log.h"
#include <cmath>
#include <regex>

bool Room::IsValidRailType(int rail) {
	if (rail < 0 || rail > RailType::RAIL_NONE) {
		return false;
	}
	else {
		return rail <= RailType::RAIL_CROSSROAD ||
			rail == RailType::RAIL_HORIZONTAL ||
			rail == RailType::RAIL_VERTICAL ||
			rail == RailType::RAIL_DOWN_TO_RIGHT ||
			rail == RailType::RAIL_DOWN_TO_LEFT ||
			rail == RailType::RAIL_UP_TO_RIGHT ||
			rail == RailType::RAIL_UP_TO_LEFT ||
			rail == RailType::RAIL_CROSSROAD ||
			rail == RailType::RAIL_END_LEFT ||
			rail == RailType::RAIL_END_RIGHT ||
			rail == RailType::RAIL_END_UP ||
			rail == RailType::RAIL_END_DOWN ||
			rail == RailType::RAIL_HORIZONTAL_CART_LEFT ||
			rail == RailType::RAIL_HORIZONTAL_CART_RIGHT ||
			rail == RailType::RAIL_VERTICAL_CART_UP ||
			rail == RailType::RAIL_VERTICAL_CART_DOWN ||
			rail == RailType::RAIL_MINESHAFT_HORIZONTAL_1 ||
			rail == RailType::RAIL_MINESHAFT_HORIZONTAL_2 ||
			rail == RailType::RAIL_MINESHAFT_HORIZONTAL_3 ||
			rail == RailType::RAIL_MINESHAFT_VERTICAL_1 ||
			rail == RailType::RAIL_MINESHAFT_VERTICAL_2 ||
			rail == RailType::RAIL_MINESHAFT_VERTICAL_3 ||
			rail == RailType::RAIL_MINESHAFT_DOWN_TO_RIGHT_1 ||
			rail == RailType::RAIL_MINESHAFT_DOWN_TO_RIGHT_2 ||
			rail == RailType::RAIL_MINESHAFT_DOWN_TO_LEFT_1 ||
			rail == RailType::RAIL_MINESHAFT_DOWN_TO_LEFT_2 ||
			rail == RailType::RAIL_MINESHAFT_UP_TO_RIGHT_1 ||
			rail == RailType::RAIL_MINESHAFT_UP_TO_RIGHT_2 ||
			rail == RailType::RAIL_MINESHAFT_UP_TO_LEFT_1 ||
			rail == RailType::RAIL_MINESHAFT_UP_TO_LEFT_2 ||
			rail == RailType::RAIL_DOOR_LEFT ||
			rail == RailType::RAIL_DOOR_BOTTOM ||
			rail == RailType::RAIL_DOOR_RIGHT ||
			rail == RailType::RAIL_DOOR_TOP ||
			rail == RailType::RAIL_NONE;
	}
}

bool RoomConfig_Room::IsValidGridIndex(int index, bool includeWalls) const {
	if (index < 0) {
		return false;
	}

	/* Help regarding drawings:
	 *  - Walls are represented with xxx.
	 *  - In a room with out-of-bounds part, out-of-bounds parts are 
	 *    represented with ***.
	 *  - Numbers represent the grid index of in-bounds non-walls grids.
	 */
	switch (Shape) {
    /* |-----------------------------------------------------------|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |xxx 016                                                 xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                 118 xxx|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |------------------------------------------------------------
     */
	case ROOMSHAPE_1x1: {
		if (includeWalls) {
			return index <= 134;
		}
		else {
			return index <= 118 && /* Bottom wall */
				index % 15 != 0 && /* Left wall */
				index % 15 != 14 && /* Right wall */
				index >= 16; /* Top wall */
		}

    /* |-----------------------------------------------------------|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |xxx 046                                                 xxx|
     * |xxx                                                     xxx|
     * |xxx                                                 088 xxx|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |------------------------------------------------------------
     */
	case ROOMSHAPE_IH:
		if (includeWalls) {
			return index >= 30 && index <= 104;
		}
		else {
			return index >= 46 && /* Top wall */
				index <= 88 && /* Bottom wall */
				index % 15 != 0 &&
				index % 15 != 14; 
		}

    /* |-----------------------------------------------------------|
     * |*** *** *** *** xxx xxx xxx xxx xxx xxx xxx *** *** *** ***|
     * |*** *** *** *** xxx 020                 xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                 114 xxx *** *** *** ***|
     * |*** *** *** *** xxx xxx xxx xxx xxx xxx xxx *** *** *** ***|
     * |------------------------------------------------------------
     */
	case ROOMSHAPE_IV:
		if (includeWalls) {
		  return index % 15 >= 4 && index % 15 <= 10 && 
			index >= 4 && index <= 130;
		} else {
		  return index % 15 >= 5 && index % 15 <= 9 && 
			index >= 20 && index <= 114;
		}
    /* |-----------------------------------------------------------|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |xxx 016                                                 xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                     xxx|
     * |xxx                                                 223 xxx|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |-----------------------------------------------------------|
     */
	case ROOMSHAPE_1x2:
		if (includeWalls) {
		  return index >= 0 && index <= 239;
		} else {
		  return index % 15 != 0 && index % 15 != 14 &&
			index >= 16 && index <= 223;
		}

    /* |-----------------------------------------------------------|
     * |*** *** *** *** xxx xxx xxx xxx xxx xxx xxx *** *** *** ***|
     * |*** *** *** *** xxx 020                 xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                     xxx *** *** *** ***|
     * |*** *** *** *** xxx                 219 xxx *** *** *** ***|
     * |*** *** *** *** xxx xxx xxx xxx xxx xxx xxx *** *** *** ***|
     * |-----------------------------------------------------------|
     */
	case ROOMSHAPE_IIV:
		if (includeWalls) {
		  return index % 15 >= 4 && index % 15 <= 10 && 
			index >= 4 && index <= 230;
		} else {
		  return index % 15 <= 5 && index % 15 <= 9 && 
			index >= 20 && index <= 219;
		}

    /* |---------------------------------------------------------------------------------------------------------------|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |xxx 029                                                                                                     xxx|
     * |xxx                                                                                                         xxx|
     * |xxx                                                                                                         xxx|
     * |xxx                                                                                                         xxx|
     * |xxx                                                                                                         xxx|
     * |xxx                                                                                                         xxx|
     * |xxx                                                                                                     224 xxx|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |---------------------------------------------------------------------------------------------------------------|
     */
	case ROOMSHAPE_2x1:
		if (includeWalls) {
		  return index >= 0 && index <= 251;
		} else {
		  return index % 28 != 0 && index % 28 != 27 && 
			index >= 29 && index <= 224;
		}

    /* |---------------------------------------------------------------------------------------------------------------|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |xxx 085                                                                                                     xxx|
     * |xxx                                                                                                         xxx|
     * |xxx                                                                                                     166 xxx|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |*** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** *** ***|
     * |---------------------------------------------------------------------------------------------------------------|
     */
	case ROOMSHAPE_IIH:
		if (includeWalls) {
			return index >= 56 && index <= 195;
		}
		else {
			return index >= 85 &&
				index <= 166 &&
				index % 28 != 0 &&
				index % 28 != 27;
		}

    /* |---------------------------------------------------------------------------------------------------------------|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |028 029                                                                                                     055|
     * |056                                                                                                         083|
     * |084                                                                                                         111|
     * |112                                                                                                         139|
     * |140                                                                                                         167|
     * |168                                                                                                         195|
     * |196                                                                                                         223|
     * |224                                                                                                         251|
     * |252                                                                                                         279|
     * |280                                                                                                         307|
     * |308                                                                                                         335|
     * |336                                                                                                         363|
     * |364                                                                                                         391|
     * |392                                                                                                     418 419|
     * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
     * |---------------------------------------------------------------------------------------------------------------|
     */
	case ROOMSHAPE_2x2:
		if (includeWalls) {
		  return index >= 0 && index <= 447;
		} else {
		  return index % 28 != 0 && index % 28 != 27 &&
			index >= 29 && index <= 418;
		}

    /* |---------------------------------------------------------------------------------------------------------------|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx 042                                             054 xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx 210                                             222 xxx|
	 * |xxx 225                                                                                                     xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                     418 xxx|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |---------------------------------------------------------------------------------------------------------------|
     */
	case ROOMSHAPE_LTL:
		if (includeWalls) {
			if (index >= 196) {
				return index <= 447;
			}
			else if (index >= 0) {
				return index % 28 >= 13;
			}
			else {
				return false;
			}
		}
		else {
			if (index >= 224) {
				return index >= 225 && index <= 418 &&
					index % 28 != 0 && index % 28 != 27;
			}
			else if (index >= 0) {
				return index >= 42 && index <= 222 &&
					index % 28 >= 14 && index % 28 <= 26;
			}
			else {
				return false;
			}
		}
	}

	/* |---------------------------------------------------------------------------------------------------------------|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx 029                                             041 xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx 197                                             209 xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |xxx 225                                                                                                     xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                     418 xxx|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |---------------------------------------------------------------------------------------------------------------|
	 */
	case ROOMSHAPE_LTR:
		if (includeWalls) {
			if (index >= 196) {
				return index <= 447;
			}
			else if (index >= 0) {
				return index % 28 <= 14;
			}
			else {
				return false;
			}
		}
		else {
			if (index >= 225) {
				return index <= 418 && 
					index % 28 != 0 && index % 28 != 27;
			}
			else if (index >= 0) {
				return index >= 29 && index <= 209 &&
					index % 28 >= 1 && index % 28 <= 13;
			}
			else {
				return false;
			}
		}

	/* |---------------------------------------------------------------------------------------------------------------|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |xxx 029                                                                                                     xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx 238                                             250 xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx                                                     xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx 406                                             418 xxx|
	 * |*** *** *** *** *** *** *** *** *** *** *** *** *** xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |---------------------------------------------------------------------------------------------------------------|
	 */
	case ROOMSHAPE_LBL:
		if (includeWalls) {
			if (index >= 265) {
				return index <= 447 && index % 28 >= 13;
			}
			else if (index >= 0) {
				return index <= 251;
			}
			else {
				return false;
			}
		}
		else {
			if (index >= 238) {
				return index <= 418 && index % 28 >= 14 && index % 28 <= 26;
			}
			else if (index >= 0) {
				return index >= 29 && index <= 222 && 
					index % 28 != 0 && index % 28 != 27;
			}
			else {
				return false;
			}
		}

	/* |---------------------------------------------------------------------------------------------------------------|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |xxx 029                                                                                                     xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                         xxx|
	 * |xxx                                                                                                     222 xxx|
	 * |xxx 225                                             237 xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx                                                     xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx 393                                             405 xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx xxx *** *** *** *** *** *** *** *** *** *** *** *** ***|
	 * |---------------------------------------------------------------------------------------------------------------|
	 */
	case ROOMSHAPE_LBR:
		if (includeWalls) {
			if (index >= 252) {
				return index <= 447 && index % 27 <= 14;
			}
			else if (index >= 0) {
				return index <= 251;
			}
			else {
				return false;
			}
		}
		else {
			if (index >= 225) {
				return index <= 405 && 
					index % 28 != 0 && index % 28 <= 13;
			}
			else if (index >= 29) {
				return index <= 222 &&
					index % 28 != 0 && index % 28 != 27;
			}
			else {
				return false;
			}
		}

	default:
		return false;
	}
}

bool RoomConfig_Room::IsAllowedGridIndex(int index) const {
	switch (Shape) {
	case ROOMSHAPE_1x1:
	case ROOMSHAPE_IH:
	case ROOMSHAPE_IV:
		return index >= 0 && index <= 134;

	case ROOMSHAPE_1x2:
	case ROOMSHAPE_IIV:
		return index >= 0 && index <= 239;

	case ROOMSHAPE_2x1:
	case ROOMSHAPE_IIH:
		return index >= 0 && index <= 251;

	default:
		return index >= 0 && index <= 447;
	}
}

void KAGE::_LogMessage(int flag, const char* fmt, ...) {
	char buffer[4096];
	va_list va;
	va_start(va, fmt);
	int n = vsnprintf(buffer, 4095, fmt, va);
	va_end(va);

	if (n >= 0) {
		LogMessage(flag, buffer);
	}
}

// Sanitizes the % character from the provided string to make sure it is not interpreted as a format specifier.
void KAGE::SafeLogMessage(int flag, const char* nonFormatString) {
	LogMessage(flag, std::regex_replace(nonFormatString, std::regex("%"), "%%").c_str());
}

std::optional<std::string> KAGE_Filesys_ContentManager::GetMountedFilePath(const char* filePath) {
	const char* rawPath = GetMountedFilePath_DeleteMe(filePath);
	if (rawPath) {
		std::string path(rawPath);
		delete[] rawPath;
		return path;
	}
	return std::nullopt;
}
std::optional<std::string> KAGE_Filesys_ContentManager::GetMountedFilePath(const std::string& filePath) {
	return GetMountedFilePath(filePath.c_str());
}
bool KAGE_Filesys_ContentManager::MountedFileExists(const char* filePath) {
	return GetMountedFilePath(filePath).has_value();
}
bool KAGE_Filesys_ContentManager::MountedFileExists(const std::string& filePath) {
	return MountedFileExists(filePath.c_str());
}

void Game::RemoveErasedEnemy(int type, int variant, int subtype) {
	Game::FixErasedEnemyID(&type, &variant, &subtype);

	_erasedEntities.erase(std::remove_if(std::begin(_erasedEntities), std::end(_erasedEntities), [&](const EntityId& entity) {
		return entity.type == type && (variant == -1 || entity.variant == variant);
	}), std::end(_erasedEntities));
}

void Game::AddErasedEnemyByIds(int type, int variant, int subtype) {
	Game::FixErasedEnemyID(&type, &variant, &subtype);

	for (EntityId const& entity : _erasedEntities) {
		if (entity.type == type && entity.variant == variant && entity.subtype == subtype) {
			return;
		}
	}

	EntityId& newEntity = _erasedEntities.emplace_back();
	newEntity.type = type;
	newEntity.variant = variant;
	newEntity.subtype = subtype;
}

bool Game::IsErased(int type, int variant, int subtype) {
	Game::FixErasedEnemyID(&type, &variant, &subtype);

	for (EntityId const& entity : _erasedEntities) {
		if (entity.type == type) {
			if (variant == -1) {
				return true;
			}
			else {
				if (entity.variant == variant) {
					if (subtype == -1) {
						return true;
					}
					else {
						return entity.subtype == subtype;
					}
				}
			}
		}
	}

	return false;
}

float Room::GetChampionBossChance() const {
	PersistentGameData* data = g_Manager->GetPersistentGameData();
	float chance = 0.f;
	bool subcond = g_Manager->GetState() == 2 && (g_Game->GetDailyChallenge()._id != 0 || g_Game->_isDebug);

	if (data->achievements[0x3] || subcond) { /* Womb unlock */
		chance = 0.1f;

		if (data->achievements[0x21] || subcond) { /* ??? unlock */
			chance = 0.3f;
		}

		if (g_Game->_difficulty == 3) { /* Greedier */
			chance = 0.6f;
		}

		if (g_Game->GetPlayerManager()->AnyoneHasTrinket(TRINKET_PURPLE_HEART)) {
			int mult = g_Game->GetPlayerManager()->GetTrinketMultiplier(TRINKET_PURPLE_HEART);
			chance *= (mult * 2);
		}

		if (g_Game->GetChallenge() == 0x22) { /* Ultra Hard */
			chance = 1.f;
		}
	}

	return chance;
}

bool Room::IsChampionBossSeed() const {
	RNG rng;
	rng._seed = _descriptor->SpawnSeed;
	rng._shift1 = 0x1;
	rng._shift2 = 0xb;
	rng._shift3 = 0x10;

	float random = rng.RandomFloat();
	return random <= GetChampionBossChance();
}

bool ItemConfig::IsValidTrinket(unsigned int TrinketType) {
	if (TrinketType != 0 && (TrinketType & TRINKET_ID_MASK) < g_Manager->GetItemConfig()->GetTrinkets()->size()) {
		if (g_Manager->GetItemConfig()->GetTrinket(TrinketType & TRINKET_ID_MASK) != nullptr) {
			return true;
		}
	}

	return false;
}

int RoomDescriptor::GetErrorTrinketEffect() {
	if (this->SpawnSeed != 0) {
		unsigned int seed = this->SpawnSeed;
		seed = seed >> 2 ^ seed;
		seed = seed << 7 ^ seed;
		seed = seed >> 25 ^ seed;
		return seed % (NUM_TRINKETS-1) + 1;
	}
	return TRINKET_ERROR;
}

Vector HistoryHUD::GetPosition() const {
	Vector minimapDisplaySize;
	g_Game->GetMinimap()->GetDisplayedSize(minimapDisplaySize);
	const float hudOffset = 1 - g_Manager->GetOptions()->_hudOffset;
	return Vector(g_WIDTH - 87 + hudOffset * 24, hudOffset * -14 + minimapDisplaySize.y + 32);
}

bool HistoryHUD::HasTwin() const {
	return _playerHistoryHuds[1]._player != nullptr;
}

bool HistoryHUD::IsMini() const {
	return g_Manager->GetOptions()->_historyHudMode == 2;
}

float HistoryHUD::GetScale() const {
	return IsMini() ? 0.5f : 1.0f;
}

float HistoryHUD::GetIconSize() const {
	return GetScale() * 32.f;
}

int HistoryHUD::GetNumRows() const {
	const float hudOffset = 1 - g_Manager->GetOptions()->_hudOffset;
	return (int)std::ceil(((hudOffset * 14 + (g_HEIGHT - 64)) - GetPosition().y) / GetIconSize());
}

// This is per-player, if there are twins.
int HistoryHUD::GetNumColumns() const {
	int col = HasTwin() ? 1 : 2;
	if (IsMini()) {
		col *= 2;
	}
	return col;
}

// This is per-player, if there are twins.
int HistoryHUD::GetNumVisibleItems() const {
	return GetNumRows() * GetNumColumns();
}

int Menu_Character::GetPlayerTypeFromMenuID(int menuID, bool taintedMenu) {
	if (menuID > 0) {
		if (menuID < 18) {
			return __ptr_g_MenuCharacterEntries[taintedMenu ? (menuID + 18) : menuID].playerType;
		} else if (menuID < (int)g_ModCharacterMap.size() + 18) {
			const auto& modChar = g_ModCharacterMap[menuID - 18];
			return taintedMenu ? modChar.tainted : modChar.normal;
		}
	}
	return -1;
}

int Menu_Character::GetPlayerTypeFromCurrentMenuID(int menuID) {
	const bool taintedMenu = GetSelectedCharacterMenu() == 1;
	return Menu_Character::GetPlayerTypeFromMenuID(menuID, taintedMenu);
}

int Menu_Character::GetSelectedPlayerType() {
	return GetPlayerTypeFromCurrentMenuID(SelectedCharacterID);
}

bool Isaac::IsInGame() {
	return g_Manager->GetState() == 2 && g_Game;
}

/*
void ScoreSheet::AddFinishedStage(int stage, int stageType, unsigned int time) {
	if ((_runTimeLevel < stage) && g_Game->GetDailyChallenge()._id == 0) {
		_runTimeLevel = stage;
		_runTimeLevelType = stageType;
		_runTime = time;
	}
	return;
}
*/

void EntityList_EL::Untie() {
	if (!_sublist) {
		ZHL::Log("[ERROR] Attempting to untie a list that is not a sublist, ignoring\n");
		return;
	}

	Entity** entities = (Entity**)calloc(_size, sizeof(Entity*));
	if (!entities) {
		ZHL::Log("[CRITICAL] Unable to allocate memory to untie sublist, ignoring\n");
		return;
	}

	_sublist = false;
	memcpy(entities, _data, _size * sizeof(Entity*));
	_data = entities;
}

bool Music::ValidateMusicID(int id, int& max) {
	max = _entries.size();

	return id >= 0 && id < max;
}

Vector Entity::GetPredictedTargetPosition(Entity* target, float multiplier) {
    Vector diff = target->_pos - _pos;
    float len = sqrtf(diff.x * diff.x + diff.y * diff.y);
    return Vector(target->_pos.x + target->_velocity.x * len * multiplier, target->_pos.y + target->_velocity.y * len * multiplier);
}

void Entity_Bomb::UpdateDirtColor() {
    KColor floorColor = g_Game->GetCurrentRoom()->GetFloorColorAt(_pos, _size);

    for (size_t i = 0; i < _sprite._layerCount; i++) {
        LayerState& layer = _sprite._layerState[i];
        if (layer._layerData->name == "Hole") {
            layer._color._tint[0] = floorColor._red * 2.0f;
            layer._color._tint[1] = floorColor._green * 2.0f;
            layer._color._tint[2] = floorColor._blue * 2.0f;
            layer._color._tint[3] = 1.0f;
            
            layer._color._colorize[0] = 0.0f;
            layer._color._colorize[1] = 0.0f;
            layer._color._colorize[2] = 0.0f;
            layer._color._colorize[3] = 0.0f;

            layer._color._offset[0] = 0.0f;
            layer._color._offset[1] = 0.0f;
            layer._color._offset[2] = 0.0f;
        }
    }
}

inline void SourceQuad::ConvertToPixelSpace(KAGE_Graphics_ImageBase& image)
{
	if (this->_coordinateSpace == eCoordinateSpace::PIXEL)
	{
		return;
	}

	float width = (float)image.GetWidth();
	float height = (float)image.GetHeight();

	this->_topLeft.x *= width;
	this->_topLeft.y *= height;
	this->_topRight.x *= width;
	this->_topRight.y *= height;
	this->_bottomLeft.x *= width;
	this->_bottomLeft.y *= height;
	this->_bottomRight.x *= width;
	this->_bottomRight.y *= height;
}

inline void SourceQuad::ConvertToUVSpace(KAGE_Graphics_ImageBase& image)
{
	if (this->_coordinateSpace == eCoordinateSpace::NORMALIZED_UV)
	{
		return;
	}

	int width = image.GetWidth();
	int height = image.GetHeight();

	float inverseWidth = 1.0f / (float)width;
	float inverseHeight = 1.0f / (float)height;

	this->_topLeft.x *= inverseWidth;
	this->_topLeft.y *= inverseHeight;
	this->_topRight.x *= inverseWidth;
	this->_topRight.y *= inverseHeight;
	this->_bottomLeft.x *= inverseWidth;
	this->_bottomLeft.y *= inverseHeight;
	this->_bottomRight.x *= inverseWidth;
	this->_bottomRight.y *= inverseHeight;
}

ModReference* LuaEngine::GetModRefByTable(int tblIdx)
{
	lua_State* L = this->_state;
	int tblAbsIdx = lua_absindex(L, tblIdx);
	std::list<ModReference>& mods = g_Mods;

	for (ModReference& mod : mods)
	{
		int modRefTbl = mod._luaTableRef->_ref;
		lua_rawgeti(L, LUA_REGISTRYINDEX, modRefTbl);
		bool eq = lua_rawequal(L, tblAbsIdx, -1);
		lua_pop(L, 1);

		if (eq)
		{
			return &mod;
		}
	}

	return nullptr;
}

void PersistentGameData::Save() {
	if (g_Manager->IsSteamCloudEnabled()) {
		SaveToSteamCloud();
	} else {
		SaveLocally();
	}
}

AnimationData* ANM2::GetAnimationData(const int index) {
	if (this->_animData != nullptr && index >= 0 && index < this->_animCount) {
		return &this->_animData[index];
	}
	return nullptr;
}

AnimationData* ANM2::GetAnimationData(const std::string& animName) {
	for (int i = 0; i < this->GetAnimationCount(); i++) {
		AnimationData* animData = this->GetAnimationData(i);
		if (animData && animData->GetName() == animName) {
			return animData;
		}
	}
	return nullptr;
}

void Entity_Player::TriggerDevilDealTaken(Entity_Pickup* pickup, int paidPrice)
{
    if (paidPrice == 0) {
        bool isDeal = pickup->_spawnGridIdx >= 0;
        if (!isDeal) return;
    }
    else {
        g_Game->_devilRoomDeals++;
        if (g_Game->_devilRoomDeals > 2) {
            g_Manager->_persistentGameData.TryUnlock((int)eAchievement::AZAZEL);
        }
        g_Manager->_persistentGameData.IncreaseEventCounter(16, 1);
    }

    Entity_Effect* redemptionEffect = (Entity_Effect*)this->_redemptionEffect.GetReference();
	if (redemptionEffect != nullptr && redemptionEffect->_type == ENTITY_EFFECT && this->_temporaryeffects.GetCollectibleEffectNum(CollectibleType::COLLECTIBLE_REDEMPTION) == 1) {
        this->_temporaryeffects.AddCollectibleEffect(CollectibleType::COLLECTIBLE_REDEMPTION, true, 1);
        redemptionEffect->_state = 1;
    }
}