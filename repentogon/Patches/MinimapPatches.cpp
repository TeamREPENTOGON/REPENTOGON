#include "MinimapPatches.h"

#include <string>
#include <tuple>
#include <map>

#include "document.h" // rapidjson
#include "writer.h" // rapidjson
#include "stringbuffer.h" // rapidjson

#include "IsaacRepentance.h"
#include "ASMDefinition.h"
#include "ASMPatcher.hpp"
#include "HookSystem.h"
#include "Log.h"
#include "../MiscFunctions.h"
#include "CustomModManager.h"
#include "../SaveStateManagement/EntitySaveStateEx.h"
#include "EntityPlus.h"
#include "ItemConfigEx.h"
#include "../SaveStateManagement/ExtraGameState.h"

namespace {

using EntityMinimapIconMap = std::map<std::tuple<int, int, int>, MinimapIcon>;
using GridMinimapIconMap = std::map<std::tuple<int, int>, MinimapIcon>;
using RoomMinimapIconMap = std::map<std::tuple<int, int, int>, MinimapIcon>;

MinimapIcon& GetDefaultRuneMinimapIcon() {
	static MinimapIcon s_RuneMinimapIcon{"runes", "IconRune", 0, 11000};
	return s_RuneMinimapIcon;
}

EntityMinimapIconMap& GetEntityMinimapIcons() {
	assert(g_Game && g_Game->_minimap._iconsSprite._loaded);
	static EntityMinimapIconMap s_EntityMinimapIcons = {
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_ETERNAL},		{"hearts", "IconHeart", 9, 15900} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_GOLDEN},		{"hearts", "IconHeart", 8, 15800} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_BONE},		{"hearts", "IconHeart", 7, 15700} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_BLACK},		{"hearts", "IconHeart", 6, 15600} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_SOUL},		{"hearts", "IconHeart", 5, 15500} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_BLENDED},		{"hearts", "IconHeart", 4, 15400} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_HALF_SOUL},	{"hearts", "IconHeart", 3, 15300} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_ROTTEN},		{"hearts", "IconHeart", 2, 15200} },
		{ {ENTITY_PICKUP, PICKUP_HEART, -1},				{"hearts", "IconHeart", 1, 15100} },
		{ {ENTITY_PICKUP, PICKUP_HEART, HEART_HALF},		{"hearts", "IconHeart", 0, 15000} },

		{ {ENTITY_PICKUP, PICKUP_COLLECTIBLE, -1},			{"collectibles", "IconItem", 0, 14000} },
		{ {ENTITY_PICKUP, PICKUP_TRINKET, -1},				{"trinkets", "IconTrinket", 0, 13000} },

		{ {ENTITY_PICKUP, PICKUP_MEGACHEST, CHEST_CLOSED},		{"chests", "IconChest", 9, 12900} },
		{ {ENTITY_PICKUP, PICKUP_LOCKEDCHEST, CHEST_CLOSED},	{"chests", "IconChest", 8, 12800} },
		{ {ENTITY_PICKUP, PICKUP_ETERNALCHEST, CHEST_CLOSED},	{"chests", "IconChest", 7, 12700} },
		{ {ENTITY_PICKUP, PICKUP_WOODENCHEST, CHEST_CLOSED},	{"chests", "IconChest", 6, 12600} },
		{ {ENTITY_PICKUP, PICKUP_REDCHEST, CHEST_CLOSED},		{"chests", "IconChest", 5, 12500} },
		{ {ENTITY_PICKUP, PICKUP_CHEST, CHEST_CLOSED},			{"chests", "IconChest", 4, 12400} },
		{ {ENTITY_PICKUP, PICKUP_OLDCHEST, CHEST_CLOSED},		{"chests", "IconChest", 4, 12400} },
		{ {ENTITY_PICKUP, PICKUP_HAUNTEDCHEST, CHEST_CLOSED},	{"chests", "IconChest", 4, 12400} },
		{ {ENTITY_PICKUP, PICKUP_GRAB_BAG, 2},					{"chests", "IconChest", 3, 12300} },
		{ {ENTITY_PICKUP, PICKUP_GRAB_BAG, 1},					{"chests", "IconChest", 2, 12200} },
		{ {ENTITY_PICKUP, PICKUP_BOMBCHEST, CHEST_CLOSED},		{"chests", "IconChest", 1, 12100} },
		{ {ENTITY_PICKUP, PICKUP_MIMICCHEST, CHEST_CLOSED},		{"chests", "IconChest", 0, 12000} },
		{ {ENTITY_PICKUP, PICKUP_SPIKEDCHEST, CHEST_CLOSED},	{"chests", "IconChest", 0, 12000} },

		// Cards use their PickupSubtype value instead of the ID of the card itself
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_RUNE_LEFT},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_RUNE_RIGHT},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_RUNE_BLACK},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_ISAAC},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_MAGDALENE},		GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_CAIN},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_JUDAS},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_BLUEBABY},		GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_EVE},				GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_SAMSON},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_AZAZEL},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_LAZARUS},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_EDEN},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_THE_LOST},		GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_LILITH},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_THE_KEEPER},		GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_APOLLYON},		GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_THE_FORGOTTEN},	GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_BETHANY},			GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, CARDBACK_SOUL_JACOB_AND_ESAU},	GetDefaultRuneMinimapIcon() },
		{ {ENTITY_PICKUP, PICKUP_TAROTCARD, -1},							{"cards", "IconCard", 0, 10000} },

		{ {ENTITY_PICKUP, PICKUP_PILL, PILL_GOLD},			{"pills", "IconPill", 1, 9100} },
		{ {ENTITY_PICKUP, PICKUP_PILL, -1},					{"pills", "IconPill", 0, 9000} },

		{ {ENTITY_PICKUP, PICKUP_KEY, KEY_CHARGED},			{"keys", "IconKey", 2, 8200} },
		{ {ENTITY_PICKUP, PICKUP_KEY, KEY_GOLDEN},			{"keys", "IconKey", 1, 8100} },
		{ {ENTITY_PICKUP, PICKUP_KEY, -1},					{"keys", "IconKey", 0, 8000} },

		{ {ENTITY_PICKUP, PICKUP_BOMB, BOMB_GOLDEN},		{"bombs", "IconBomb", 1, 7100} },
		{ {ENTITY_PICKUP, PICKUP_BOMB, -1},					{"bombs", "IconBomb", 0, 7000} },
		{ {ENTITY_PICKUP, PICKUP_POOP, -1},					{"poops", "IconPoop", 0, 6000} },

		{ {ENTITY_PICKUP, PICKUP_COIN, COIN_GOLDEN},		{"coins", "IconCoin", 2, 5300} },
		{ {ENTITY_PICKUP, PICKUP_COIN, COIN_DIME},			{"coins", "IconCoin", 2, 5200} },
		{ {ENTITY_PICKUP, PICKUP_COIN, COIN_NICKEL},		{"coins", "IconCoin", 1, 5100} },
		{ {ENTITY_PICKUP, PICKUP_COIN, COIN_STICKYNICKEL},	{"coins", "IconCoin", 1, 5100} },
		{ {ENTITY_PICKUP, PICKUP_COIN, -1},					{"coins", "IconCoin", 0, 5000} },

		{ {ENTITY_PICKUP, PICKUP_LIL_BATTERY, BATTERY_GOLDEN},	{"batteries", "IconBattery", 1, 4100} },
		{ {ENTITY_PICKUP, PICKUP_LIL_BATTERY, -1},				{"batteries", "IconBattery", 0, 4000} },

		{ {ENTITY_SLOT, (int)SlotVariant::BATTERY_BUM, -1},		{"beggars", "IconBeggar", 5, 3500} },
		{ {ENTITY_SLOT, (int)SlotVariant::BOMB_BUM, -1},		{"beggars", "IconBeggar", 4, 3400} },
		{ {ENTITY_SLOT, (int)SlotVariant::KEY_MASTER, -1},		{"beggars", "IconBeggar", 3, 3300} },
		{ {ENTITY_SLOT, (int)SlotVariant::HELL_GAME, -1},		{"beggars", "IconBeggar", 2, 3200} },
		{ {ENTITY_SLOT, (int)SlotVariant::DEVIL_BEGGAR, -1},	{"beggars", "IconBeggar", 2, 3200} },
		{ {ENTITY_SLOT, (int)SlotVariant::ROTTEN_BEGGAR, -1},	{"beggars", "IconBeggar", 1, 3100} },
		{ {ENTITY_SLOT, (int)SlotVariant::SHELL_GAME, -1},		{"beggars", "IconBeggar", 0, 3000} },
		{ {ENTITY_SLOT, (int)SlotVariant::BEGGAR, -1},			{"beggars", "IconBeggar", 0, 3000} },

		{ {ENTITY_SLOT, (int)SlotVariant::REVIVE_MACHINE, -1},			{"slots", "IconSlot", 8, 2800} },
		{ {ENTITY_SLOT, (int)SlotVariant::CONFESSIONAL, -1},			{"slots", "IconSlot", 7, 2700} },
		{ {ENTITY_SLOT, (int)SlotVariant::SHOP_RESTOCK_MACHINE, -1},	{"slots", "IconSlot", 6, 2600} },
		{ {ENTITY_SLOT, (int)SlotVariant::CRANE_GAME, -1},				{"slots", "IconSlot", 5, 2500} },
		{ {ENTITY_SLOT, (int)SlotVariant::FORTUNE_TELLING_MACHINE, -1},	{"slots", "IconSlot", 4, 2400} },
		{ {ENTITY_SLOT, (int)SlotVariant::BLOOD_DONATION_MACHINE, -1},	{"slots", "IconSlot", 3, 2300} },
		{ {ENTITY_SLOT, -1, -1},										{"slots", "IconSlot", 2, 2200} },
		{ {ENTITY_SLOT, (int)SlotVariant::DONATION_MACHINE, -1},		{"slots", "IconSlot", 1, 2100} },
		{ {ENTITY_SLOT, (int)SlotVariant::GREED_DONATION_MACHINE, -1},	{"slots", "IconSlot", 1, 2100} },
		{ {ENTITY_SLOT, (int)SlotVariant::MOMS_DRESSING_TABLE, -1},		{"slots", "IconSlot", 0, 2000} },
		{ {ENTITY_SLOT, (int)SlotVariant::HOME_CLOSET_PLAYER, -1},		MinimapIcon::CreateNullIcon() },

		{ {ENTITY_EFFECT, 161/*PORTAL_TELEPORT*/, 980},		{"portals", "IconPortal", 0, 0}},
	};
	return s_EntityMinimapIcons;
}

GridMinimapIconMap& GetGridMinimapIcons() {
	assert(g_Game && g_Game->_minimap._iconsSprite._loaded);
	static GridMinimapIconMap s_GridMinimapIcons = {
		{ {GRID_STAIRS, -1}, {"ladders", "IconLadder", 0, 1000} },
	};
	return s_GridMinimapIcons;
}

RoomMinimapIconMap& GetRoomMinimapIcons() {
	assert(g_Game && g_Game->_minimap._iconsSprite._loaded);
	static RoomMinimapIconMap s_RoomMinimapIcons = {
		{ { ROOM_SHOP, -1, -1 },		MinimapIcon::RoomIcon("IconShop") },
		{ { ROOM_TREASURE, -1, -1 },	MinimapIcon::RoomIcon("IconTreasureRoom") },
		{ { ROOM_BOSS, -1, -1 },		MinimapIcon::RoomIcon("IconBoss") },
		{ { ROOM_MINIBOSS, -1, -1 },	MinimapIcon::RoomIcon("IconMiniboss") },
		{ { ROOM_SECRET, -1, -1 },		MinimapIcon::RoomIcon("IconSecretRoom") },
		{ { ROOM_SUPERSECRET, -1, -1 },	MinimapIcon::RoomIcon("IconSuperSecretRoom") },
		{ { ROOM_ARCADE, -1, -1 },		MinimapIcon::RoomIcon("IconArcade") },
		{ { ROOM_CURSE, -1, -1 },		MinimapIcon::RoomIcon("IconCurseRoom") },
		{ { ROOM_CHALLENGE, -1, -1 },	MinimapIcon::RoomIcon("IconAmbushRoom") },
		{ { ROOM_CHALLENGE, 1, -1 },	MinimapIcon::RoomIcon("IconBossAmbushRoom") },
		{ { ROOM_LIBRARY, -1, -1 },		MinimapIcon::RoomIcon("IconLibrary") },
		{ { ROOM_SACRIFICE, -1, -1 },	MinimapIcon::RoomIcon("IconSacrificeRoom") },
		{ { ROOM_DEVIL, -1, -1 },		MinimapIcon::RoomIcon("IconDevilRoom") },
		{ { ROOM_ANGEL, -1, -1 },		MinimapIcon::RoomIcon("IconAngelRoom") },
		{ { ROOM_ISAACS, -1, -1 },		MinimapIcon::RoomIcon("IconIsaacsRoom") },
		{ { ROOM_BARREN, -1, -1 },		MinimapIcon::RoomIcon("IconBarrenRoom") },
		{ { ROOM_CHEST, -1, -1 },		MinimapIcon::RoomIcon("IconChestRoom") },
		{ { ROOM_DICE, -1, -1 },		MinimapIcon::RoomIcon("IconDiceRoom") },
		{ { ROOM_PLANETARIUM, -1, -1 },	MinimapIcon::RoomIcon("IconPlanetarium") },
		{ { ROOM_TELEPORTER, -1, -1 },	MinimapIcon::RoomIcon("IconTeleporterRoom") },
		{ { ROOM_TELEPORTER_EXIT,-1,-1},MinimapIcon::RoomIcon("IconTeleporterRoom") },
		{ { ROOM_ULTRASECRET, -1, -1 },	MinimapIcon::RoomIcon("IconUltraSecretRoom") },
	};
	return s_RoomMinimapIcons;
}

}  // namespace

template <typename Map, typename... Args>
std::optional<MinimapIcon*> TryGetMinimapIcon(Map& map, Args&&... args) {
	using Key = typename Map::key_type;
	Key key{ std::forward<Args>(args)... };

	if (auto iter = map.find(key); iter != map.end()) {
		if (!iter->second.IsValid()) {
			return nullptr;
		}
		return &iter->second;
	}
	return std::nullopt;
}

MinimapIcon* GetEntityMinimapIcon(int id, int variant, int subtype) {
	bool isRune = false;

	// Cards use their PickupSubtype value instead of the ID of the card itself
	if (id == ENTITY_PICKUP && variant == PICKUP_TAROTCARD && subtype > 0) {
		if (ItemConfig_Card* card = g_Manager->GetItemConfig()->GetCard(subtype)) {
			subtype = card->pickupSubtype;
			isRune = card->cardType == CARDTYPE_RUNE;
		} else {
			subtype = 0;
		}
	}

	EntityMinimapIconMap& icons = GetEntityMinimapIcons();

	// Type+Variant+SubType
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, id, variant, subtype)) {
		return icon.value();
	}

	if (isRune) {
		// If no icon was defined for this rune's cardback, use the default rune one.
		return &GetDefaultRuneMinimapIcon();
	}

	// Type+Variant+SubType of corresponding EntityConfig_Entity, for cases where the subtype is more dynamic
	if (EntityConfig_Entity* entity = g_Manager->GetEntityConfig()->GetEntity(id, variant, subtype)) {
		if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, entity->id, entity->variant, entity->subtype)) {
			return icon.value();
		}
	}

	// Just Type+Variant
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, id, variant, -1)) {
		return icon.value();
	}

	// Just Type
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, id, -1, -1)) {
		return icon.value();
	}

	return nullptr;
}

MinimapIcon* GetEntityMinimapIcon(EntitySaveState& entity) {
	if (auto* ex = EntitySaveStateEx::GetEntity(entity); ex && ex->_minimapIconOverride.has_value()) {
		if (!ex->_minimapIconOverride->IsValid()) {
			return nullptr;
		}
		return &ex->_minimapIconOverride.value();
	}
	return GetEntityMinimapIcon(entity.type, entity.variant, entity.subtype);
}

MinimapIcon* GetEntityMinimapIcon(Entity& entity) {
	if (auto* ex = GetEntityPlus(&entity); ex && ex->minimapIconOverride.has_value()) {
		if (!ex->minimapIconOverride->IsValid()) {
			return nullptr;
		}
		return &ex->minimapIconOverride.value();
	}
	return GetEntityMinimapIcon(entity._type, entity._variant, entity._subtype);
}

void AddEntityMinimapIcon(int id, int variant, int subtype, const MinimapIcon& icon) {
	GetEntityMinimapIcons().insert_or_assign(std::tuple{ id, variant, subtype }, icon);
}

MinimapIcon* GetRoomMinimapIcon(int type, int subtype, int stageid) {
	RoomMinimapIconMap& icons = GetRoomMinimapIcons();

	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, type, subtype, stageid)) {
		return icon.value();
	}
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, type, -1, stageid)) {
		return icon.value();
	}
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, type, subtype, -1)) {
		return icon.value();
	}
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, type, -1, -1)) {
		return icon.value();
	}

	return nullptr;
}

MinimapIcon* GetRoomMinimapIcon(RoomDescriptor* room) {
	if (!room) {
		return nullptr;
	}

	if (auto* ex = ExtraGameState::GetRoomData(room, false); ex && ex->_minimapIconOverride.has_value()) {
		return ex->_minimapIconOverride->IsValid() ? &ex->_minimapIconOverride.value() : nullptr;
	}

	if (!room->Data) {
		return nullptr;
	}

	if (room->Data->Type == ROOM_DEFAULT && room->VisitedCount > 0 && g_Game->GetDimension() != DIMENSION_DEATH_CERTIFICATE) {
		if (room->Data->Subtype == 34 && g_Game->GetLevel()->HasMirrorDimension()) {
			static MinimapIcon s_IconMirrorRoom = MinimapIcon::RoomIcon("IconMirrorRoom");
			return &s_IconMirrorRoom;
		}
		if (room->Data->Subtype == 10 && g_Game->GetLevel()->HasAbandonedMineshaft()) {
			static MinimapIcon s_IconMinecartRoom = MinimapIcon::RoomIcon("IconMinecartRoom");
			return &s_IconMinecartRoom;
		}
	}

	if (room->Data->Type == ROOM_TREASURE) {
		constexpr uint32_t FLAG_DEVIL_TREASURE = 1 << 11;
		if (g_Game->IsGreedMode() && room->GridIndex != g_Game->GetLevel()->_silverTreasureRoomIdx) {
			static MinimapIcon s_IconTreasureRoomGreed = MinimapIcon::RoomIcon("IconTreasureRoomGreed");
			return &s_IconTreasureRoomGreed;
		} else if (room->Flags & FLAG_DEVIL_TREASURE) {
			static MinimapIcon s_IconTreasureRoomRed = MinimapIcon::RoomIcon("IconTreasureRoomRed");
			return &s_IconTreasureRoomRed;
		}
	}

	if (MinimapIcon* icon = GetRoomMinimapIcon(room->Data->Type, room->Data->Subtype, room->Data->StageId)) {
		return icon->IsValid() ? icon : nullptr;
	}
	return nullptr;
}

void AddRoomMinimapIcon(int type, int subtype, int stageid, const MinimapIcon& icon) {
	GetRoomMinimapIcons().insert_or_assign(std::tuple{ type, subtype, stageid }, icon);
}

MinimapIcon* GetGridMinimapIcon(const GridEntityDesc& grid) {
	GridMinimapIconMap& icons = GetGridMinimapIcons();

	// Type+Variant
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, grid._type, grid._variant)) {
		return icon.value();
	}
	// Just Type
	if (std::optional<MinimapIcon*> icon = TryGetMinimapIcon(icons, grid._type, -1)) {
		return icon.value();
	}
	return nullptr;
}

MinimapIcon::MinimapIcon(const std::string& group, const std::string& animation, int frame, int priority, ModEntry* mod) {
	_animation = animation;
	_frame = frame;
	_group = group;
	_priority = priority;

	if (mod) {
		if (ModEntryEx* ex = CustomModManager::GetInstance().GetEx(mod)) {
			if (ex->_customMinimapIcons._loaded && ex->_customMinimapIcons.GetAnimationByName(animation).has_value()) {
				_modid = XML::GetModId(mod);
				_anm2 = &ex->_customMinimapIcons;
			}
		}
	}
	
	if (!_anm2) {
		if (g_Game->_minimap._iconsSprite.GetAnimationByName(animation).has_value()) {
			_anm2 = &g_Game->_minimap._iconsSprite;
		} else {
			auto& mods = g_Manager->GetModManager()->_mods;
			for (auto it = mods.rbegin(); it != mods.rend(); ++it) {
				ModEntry* mod = *it;
				if (mod && mod->IsEnabled()) {
					if (auto* ex = CustomModManager::GetInstance().GetEx(mod)) {
						if (ex->_customMinimapIcons._loaded && ex->_customMinimapIcons.GetAnimationByName(animation).has_value()) {
							_modid = XML::GetModId(mod);
							_anm2 = &ex->_customMinimapIcons;
							break;
						}
					}
				}
			}
		}
	}
}

void MinimapIcon::Render(Vector pos) {
	if (!IsValid()) {
		// Shouldn't get to this point without a bug, but
		// if it does happen just render nothing.
		return;
	}
	_anm2->Play(_animation.c_str(), true);
	_anm2->SetFrame(&_animation, _frame);
	Vector zerovec(0, 0);
	_anm2->Render(&pos, &zerovec, &zerovec);
}

void SerializeMinimapIcon(const MinimapIcon& icon, rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) {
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

std::optional<MinimapIcon> DeserializeMinimapIcon(const rapidjson::Value& node) {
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

// MinimapIcons are passed to the lua API by copy, due to potentially unsafe memory, especially with overrides.
// This binding enables proper garbage collection for the copy.
MOD_EXPORT void L_MinimapIcon_Delete(MinimapIcon* icon) {
	icon->~MinimapIcon();
	memset(icon, 0, sizeof(MinimapIcon));
}

// Reimplemented icon rendering to enable integration of custom icons
static void __stdcall RenderMinimapIcons(MinimapConfig* map, RoomDescriptor* room, const char* roomIconName, Vector roomPos, Vector* singleIconOffset, Vector* twoIconsOffsets, Vector* fourIconsOffsets) {
	std::vector<MinimapIcon*> icons;

	constexpr uint32_t SHOW_ICON = 4;
	if (room->DisplayFlags & SHOW_ICON) {
		if (MinimapIcon* roomIcon = GetRoomMinimapIcon(room)) {
			icons.push_back(roomIcon);
		}
	}

	if (room->DisplayFlags != 0) {
		// Pick the highest-priority icon for each distinct group.
		// In the event of a tie, the earliest entity will win.
		std::unordered_map<std::string, MinimapIcon*> groupIcons;
		for (EntitySaveState& entity : room->SavedEntities) {
			if (entity.type == ENTITY_PICKUP) {
				// intStorage3 is the price. Shop pickups are not shown on the minimap.
				// IDK what the targetposition check is intended for, but vanilla also checks for that.
				if (entity.intStorage3 != 0 || (entity.targetPosition.x == 0 && entity.targetPosition.y == 0)) {
					continue;
				}
			}
			if (MinimapIcon* icon = GetEntityMinimapIcon(entity); icon && icon->IsValid()) {
				if (groupIcons[icon->GetGroup()] == nullptr || groupIcons[icon->GetGroup()]->GetPriority() < icon->GetPriority()) {
					groupIcons[icon->GetGroup()] = icon;
				}
			}
		}

		// Sort in descending priority order, with the group name as a deterministic tiebreaker.
		std::map<std::pair<int, std::string>, MinimapIcon*> sortedIcons;
		for (const auto& [group, icon] : groupIcons) {
			sortedIcons[{-icon->GetPriority(), group}] = icon;
		}

		// Push the sorted icons into the list to render.
		for (const auto& [key, icon] : sortedIcons) {
			icons.push_back(icon);
		}
	}

	int numIcons = icons.size();

	// The number of icons we can render is capped (typically 1 or 4)
	if (numIcons > map->_minimapIconNum) {
		numIcons = map->_minimapIconNum;
	}

	Vector* iconOffsets = singleIconOffset;
	if (numIcons == 2) {
		iconOffsets = twoIconsOffsets;
	} else if (numIcons > 2) {
		iconOffsets = fourIconsOffsets;
		if (numIcons > 4) {
			numIcons = 4;
		}
	}

	// Render icons up to the limit.
	int i = 0;
	for (MinimapIcon* icon : icons) {
		if (i >= numIcons) break;
		Vector iconPos = roomPos + iconOffsets[i] - Vector(6, 6);
		iconPos.x = std::floor(iconPos.x);
		iconPos.y = std::floor(iconPos.y);
		icon->Render(iconPos);
		i++;
	}
}
static void patch_minimap_config_render_pre_render_icons() {
	void* addr = sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Minimap_Config_Render_PreIcons);
	void* exitAddr = sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Minimap_Config_Render_PostIcons);
	ZHL::Log("[REPENTOGON] Patching Minimap::Config::Render for minimap icons at %p\n", addr);

	ASMPatch::SavedRegisters savedRegisters(ASMPatch::SavedRegisters::Registers::GP_REGISTERS_STACKLESS, true);
	ASMPatch patch;
	patch.PreserveRegisters(savedRegisters)
		.LoadEffectiveAddress(ASMPatch::Registers::EBP, -0x24, ASMPatch::Registers::EBX).Push(ASMPatch::Registers::EBX)  // Vector* fourIconsOffsets
		.LoadEffectiveAddress(ASMPatch::Registers::EBP, -0xc8, ASMPatch::Registers::EBX).Push(ASMPatch::Registers::EBX)  // Vector* twoIconsOffsets
		.LoadEffectiveAddress(ASMPatch::Registers::EBP, -0xd0, ASMPatch::Registers::EBX).Push(ASMPatch::Registers::EBX)  // Vector* singleIconOffset
		.Push(ASMPatch::Registers::EBP, -0x74)  // float y
		.Push(ASMPatch::Registers::EBP, -0x38)  // float x
		.Push(ASMPatch::Registers::EAX)  // char* roomIconName
		.Push(ASMPatch::Registers::EDX)  // RoomDescriptor*
		.Push(ASMPatch::Registers::EBP, -0x44)  // MinimapConfig*
		.AddInternalCall(RenderMinimapIcons)
		.RestoreRegisters(savedRegisters)
		.AddRelativeJump(exitAddr);
	sASMPatcher.PatchAt(addr, &patch);
}

/**
 * This patch properly sets the shader to ColorOffset right before the minimap image is rendered.
 * Currently we patch right after the border is rendered, but any place before the image render is valid.
 * 
 * The issue stems from the fact that the question mark render does not set the shader prior to the
 * image render. This ends up not being a problem in vanilla because AnimationLayer::RenderFrame ends up leaving
 * the last used shader as the currently set shader as a side effect.
 * 
 * However due to the changes made to RenderFrame, which aims to make the function side effect free,
 * besides queuing render operations, this causes issues if the shader does not end up being ColorOffset.
 */
static void patch_set_shader_pre_render_image()
{
    ASMPatch patch;

    intptr_t addr = (intptr_t)sASMDefinitionHolder->GetDefinition(&AsmDefinitions::Minimap_Render_SetShaderPreImageRender);
    ZHL::Log("[REPENTOGON] Patching Minimap::Render for SetShaderPreImageRender at %p\n", addr);

    intptr_t resumeAddr = addr + 5;
    intptr_t managerShaderAddr = (intptr_t)&(g_KAGE_Graphics_Manager._shader);
    KAGE_Graphics_Shader* colorOffsetPtr = __ptr_g_AllShaders[ShaderType::SHADER_COLOR_OFFSET];
    int32_t restoreCall_rel32 = *(int32_t*)(addr + 1);
    intptr_t restoreCallAddr = addr + 5 + restoreCall_rel32;

    patch.AddInternalCall((void*)restoreCallAddr)
        .AddBytes("\xC7\x05") // MOV [imm32], imm32
        .AddBytes(ByteBuffer().AddAny((void*)&managerShaderAddr, sizeof(managerShaderAddr)))
        .AddBytes(ByteBuffer().AddAny((void*)&colorOffsetPtr, sizeof(colorOffsetPtr)))
        .AddRelativeJump((void*)resumeAddr);

    sASMPatcher.PatchAt((void*)addr, &patch);
}

void MinimapPatches::ApplyPatches() {
	patch_minimap_config_render_pre_render_icons();
	patch_set_shader_pre_render_image();
}

static void AddBelowMapIcon(std::vector<BelowMapIcon>& icons, ANM2* anm2, const std::string& anim, const int frame, const bool isCurse, const bool isVanilla, const int priority) {
	if (!anm2) return;
	icons.push_back({ anm2, anim, frame, isCurse, isVanilla, priority });
}

constexpr uint32_t MAX_BELOW_MAP_ICONS = 7;
constexpr float BASE_ICON_X_OFFSET = -16;
constexpr char ICONS_ANIM[] = "icons";
constexpr char CURSES_ANIM[] = "curses";
constexpr uint32_t NUM_VANILLA_CURSES = 8;

void ModdedBelowMapIconCollection::ExportIcons(std::vector<BelowMapIcon>& out) {
	for (const auto& [modFrame, priority] : _data) {
		const auto& [mod, frame] = modFrame;
		if (auto* modex = CustomModManager::GetInstance().GetEx(mod)) {
			if (modex->_customMapItemIcons._loaded) {
				AnimationData* anim = modex->_customMapItemIcons.GetAnimationData(ICONS_ANIM);
				if (anim && frame >= 0 && anim->_length > frame) {
					AddBelowMapIcon(out, &modex->_customMapItemIcons, ICONS_ANIM, frame, /*isCurse=*/false, /*isVanilla=*/false, priority);
				}
			}
		}
	}
}

ModdedBelowMapIconCollection s_ManualItemIcons;

ModdedBelowMapIconCollection& GetManualMapItemIcons() {
	return s_ManualItemIcons;
}

HOOK_METHOD(HUD, Reset, () -> void) {
	s_ManualItemIcons.Clear();
	super();
}


std::vector<BelowMapIcon> CalculateCurrentMapItemIcons() {
	ANM2* vanillaSprite = &g_Game->_minimap._itemIconsSprite;
	PlayerManager* playerManager = g_Game->GetPlayerManager();
	RNG* rng = &playerManager->_rng;

	std::vector<BelowMapIcon> icons;

	// Vanilla icons
	if (playerManager->FirstCollectibleOwner(COLLECTIBLE_MIND, &rng, true)) {
		AddBelowMapIcon(icons, vanillaSprite, ICONS_ANIM, 5, /*isCurse=*/false, /*isVanilla=*/true, 5000);
	} else {
		if (playerManager->FirstCollectibleOwner(COLLECTIBLE_COMPASS, &rng, true)) {
			AddBelowMapIcon(icons, vanillaSprite, ICONS_ANIM, 0, /*isCurse=*/false, /*isVanilla=*/true, 4000);
		}

		if (playerManager->FirstCollectibleOwner(COLLECTIBLE_BLUE_MAP, &rng, true)) {
			AddBelowMapIcon(icons, vanillaSprite, ICONS_ANIM, 1, /*isCurse=*/false, /*isVanilla=*/true, 3000);
		}

		if (playerManager->FirstCollectibleOwner(COLLECTIBLE_TREASURE_MAP, &rng, true)) {
			AddBelowMapIcon(icons, vanillaSprite, ICONS_ANIM, 2, /*isCurse=*/false, /*isVanilla=*/true, 2000);
		}
	}
	if (playerManager->FirstCollectibleOwner(COLLECTIBLE_RESTOCK, &rng, true)) {
		AddBelowMapIcon(icons, vanillaSprite, ICONS_ANIM, 4, /*isCurse=*/false, /*isVanilla=*/true, 1000);
	}

	// Modded icons
	ModdedBelowMapIconCollection moddedicons;
	moddedicons.Merge(ItemConfigEx::GetActiveMapItemIcons());
	moddedicons.Merge(s_ManualItemIcons);
	moddedicons.ExportIcons(icons);

	// Curses
	for (const RoomConfig_Curse& curse : g_Game->GetRoomConfig()->_curses) {
		uint32_t curseID = curse._idMaybe;
		if (curseID == 0) continue;
		uint32_t curseFlag = 1 << (curseID - 1);
		bool isVanilla = curseID <= NUM_VANILLA_CURSES;
		if (g_Game->GetLevel()->GetCurses() & curseFlag) {
			int priority = -((int)curseID);
			if (curseID <= NUM_VANILLA_CURSES) {
				// Vanilla curse
				AddBelowMapIcon(icons, vanillaSprite, CURSES_ANIM, curseID - 1, /*isCurse=*/true, /*isVanilla=*/true, priority);
			} else if (auto it = CustomModManager::GetCurseSpriteMap().find(curseID); it != CustomModManager::GetCurseSpriteMap().end()) {
				// Modded curse
				const CurseSpriteData& curseIcon = it->second;
				AddBelowMapIcon(icons, curseIcon.customANM2, CURSES_ANIM, curseIcon.frameNum, /*isCurse=*/true, /*isVanilla=*/false, priority);
			}
		}
	}

	// Sort the icons by priority, etc
	std::sort(icons.begin(), icons.end());

	return icons;
}

HOOK_METHOD(Minimap, RenderIcons, (Vector* position, float alpha) -> void) {
	std::vector<BelowMapIcon> icons = CalculateCurrentMapItemIcons();

	// Rendering
	int numRendered = 0;
	Vector renderPos(position->x, position->y);
	Vector zerovec(0, 0);

	Vector offset(BASE_ICON_X_OFFSET, 0);
	if (icons.size() >= 4) {
		offset.x += std::min(icons.size(), MAX_BELOW_MAP_ICONS) - 3.0f;
	}

	for (BelowMapIcon& icon : icons) {
		if (numRendered >= MAX_BELOW_MAP_ICONS) {
			break;
		}

		icon.anm2->Play(icon.anim.c_str(), true);
		icon.anm2->SetFrame(&icon.anim, icon.frame);

		icon.anm2->_color._tint[3] = alpha;
		icon.anm2->Render(&renderPos, &zerovec, &zerovec);

		renderPos += offset;
		numRendered++;
	}
}
