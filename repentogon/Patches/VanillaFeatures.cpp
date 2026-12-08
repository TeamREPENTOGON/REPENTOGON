#include "IsaacRepentance.h"
#include "HookSystem.h"
#include "../REPENTOGONOptions.h"
#include "VanillaFeatures.h"
#include "rapidxml.hpp"
#include <algorithm>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

// These hooks allow for reverting Repentance+ changes to 1.7.9b behavior.

static bool IsModXmlPath(const char* xmlpath) {
	std::string path = xmlpath ? xmlpath : "";
	for (char& c : path) {
		c = (c == '\\') ? '/' : (char)std::tolower((unsigned char)c);
	}
	return path.find("/mods/") != std::string::npos;
}

// ----- ITEM METADATA OVERRIDE SYSTEM -----
// This allows us to edit items_metadata.xml dynamically while still letting mod values take precedent.
static constexpr uint64_t TAG_DEAD = 1ull << 0;
static constexpr uint64_t TAG_FLY = 1ull << 6;
static constexpr uint64_t TAG_BABY = 1ull << 9;
static constexpr uint64_t TAG_POOP = 1ull << 12;
static constexpr uint64_t TAG_MONSTER_MANUAL = 1ull << 16;
static constexpr uint64_t TAG_NO_GREED = 1ull << 17;
static constexpr uint64_t TAG_TEARS_UP = 1ull << 19;
static constexpr uint64_t TAG_OFFENSIVE = 1ull << 20;
static constexpr uint64_t TAG_NO_LOST_BR = 1ull << 22;
static constexpr uint64_t TAG_SUMMONABLE = 1ull << 24;
static constexpr uint64_t TAG_NO_CANTRIP = 1ull << 25;
static constexpr uint64_t TAG_UNIQUE_FAMILIAR = 1ull << 27;
static constexpr uint64_t TAG_NO_CHALLENGE = 1ull << 28;
static constexpr uint64_t TAG_LAZ_SHARED = 1ull << 30;
static constexpr uint64_t TAG_LAZ_SHARED_GLOBAL = 1ull << 31;

struct ItemMetadataOverride {
	bool REPENTOGONOptions::* toggle; // Rep+ behavior while true; the override applies while false
	int id;
	uint64_t addTags = 0;
	uint64_t removeTags = 0;
	int quality = -1; // -1 leaves the quality alone
	int craftQuality = -1; 
	bool trinket = false;
};

static constexpr ItemMetadataOverride ItemQuality(bool REPENTOGONOptions::* toggle, int id, int quality, int craftQuality) {
	return { toggle, id, 0, 0, quality, craftQuality };
}

static constexpr ItemMetadataOverride ItemTags(bool REPENTOGONOptions::* toggle, int id, uint64_t addTags, uint64_t removeTags) {
	return { toggle, id, addTags, removeTags };
}

static constexpr ItemMetadataOverride TrinketTags(bool REPENTOGONOptions::* toggle, int id, uint64_t addTags, uint64_t removeTags) {
	return { toggle, id, addTags, removeTags, -1, -1, true };
}

static constexpr bool REPENTOGONOptions::* vfQuality = &REPENTOGONOptions::vfItemQualityChanges;
static constexpr bool REPENTOGONOptions::* vfTags = &REPENTOGONOptions::vfItemTagChanges;

static const ItemMetadataOverride itemMetadataOverrides[] = {
	// 1.9.7.11 removes Glowing Hourglass and Book of Shadows from Tainted Lost's pool.
	{ &REPENTOGONOptions::vfTaintedLostPoolNoHourglassShadows, COLLECTIBLE_BOOK_OF_SHADOWS, TAG_OFFENSIVE },
	{ &REPENTOGONOptions::vfTaintedLostPoolNoHourglassShadows, COLLECTIBLE_GLOWING_HOUR_GLASS, TAG_OFFENSIVE },
	// Repentance+ changed the quality and/or crafting quality of 154 items between 1.9.7.4 and 1.9.7.12.
	ItemQuality(vfQuality, COLLECTIBLE_INNER_EYE, 2, 2), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_MY_REFLECTION, 2, 2), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_SKELETON_KEY, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_TRANSCENDENCE, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_COMPASS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_NECRONOMICON, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_TAMMYS_HEAD, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_MOMS_BRA, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_CUPIDS_ARROW, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_TREASURE_MAP, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_DISTANT_ADMIRATION, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BOOK_OF_SHADOWS, 3, 3), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_CHARM_VAMPIRE, 1, 1), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_STEAM_SALE, 2, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_ANARCHIST_COOKBOOK, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_HOURGLASS, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_CUBE_OF_MEAT, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_QUARTER, 0, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_DEAD_CAT, 3, 3), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_MONSTROS_TOOTH, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_LITTLE_CHUBBY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BOOK_OF_SIN, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_LITTLE_GISH, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_HALO, 2, 2), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_GUARDIAN_ANGEL, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_DEMON_BABY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BOBBY_BOMB, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BOMB_BAG, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_GUPPYS_PAW, 3, 3), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_IV_BAG, 1, 1), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_BEST_FRIEND, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_REMOTE_DETONATOR, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_CRACK_THE_SKY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_ANKH, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_WHITE_PONY, 2, 2), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_MOMS_COIN_PURSE, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_BOX, 0, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_MIDAS_TOUCH, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_GUILLOTINE, 2, 2), // Rep+ 0, 1
	ItemQuality(vfQuality, COLLECTIBLE_BALL_OF_BANDAGES, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_CHAMPION_BELT, 3, 3), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_BUTT_BOMBS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_ANTI_GRAVITY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_E_COLI, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_CONTRACT_FROM_BELOW, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_BLUE_MAP, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SCREW, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_DARK_MATTER, 3, 3), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_SMART_FLY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BBF, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_BOBS_BRAIN, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_BIG_FAN, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_D100, 3, 3), // Rep+ 1, 2
	ItemQuality(vfQuality, COLLECTIBLE_D4, 2, 2), // Rep+ 1, 2
	ItemQuality(vfQuality, COLLECTIBLE_BOOK_OF_SECRETS, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_RED_CANDLE, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SATANIC_BIBLE, 4, 4), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_HEAD_OF_KRAMPUS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BUTTER_BEAN, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_MAGIC_FINGERS, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_CONVERTER, 2, 2), // Rep+ 1, 2
	ItemQuality(vfQuality, COLLECTIBLE_UNDEFINED, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SCISSORS, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_LUDOVICO_TECHNIQUE, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SOY_MILK, 2, 2), // Rep+ 2, 1
	ItemQuality(vfQuality, COLLECTIBLE_DEAD_ONION, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_PLACEBO, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SWORN_PROTECTOR, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_STICKY_BOMBS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_EPIPHORA, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_CHARGED_BABY, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_LIL_GURDY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_CENSER, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_MARKED, 1, 1), // Rep+ 0, 1
	ItemQuality(vfQuality, COLLECTIBLE_VENTRICLE_RAZOR, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_SPEAR_OF_DESTINY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_D8, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_CAMBION_CONCEPTION, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BLACK_POWDER, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_KIDNEY_BEAN, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_MY_SHADOW, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_VARICOSE_VEINS, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_VOID, 4, 4), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_PAUSE, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_COMPOST, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_DULL_RAZOR, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_EDENS_SOUL, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_ADRENALINE, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SACK_OF_SACKS, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_MOMS_RAZOR, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SPRINKLER, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_LIL_DELIRIUM, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_JUMPER_CABLES, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_LEPROSY, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_DEATHS_LIST, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_LACHRYPHAGY, 2, 2), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_SACRIFICIAL_ALTAR, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_MYSTERY_EGG, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_SLIPPED_RIB, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_POINTY_RIB, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BOOK_OF_THE_DEAD, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_DADS_RING, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_GOLDEN_RAZOR, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_SULFUR, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_ROCK_BOTTOM, 3, 3), // Rep+ 4, 4
	ItemQuality(vfQuality, COLLECTIBLE_NANCY_BOMBS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_BAR_OF_SOAP, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_DIVINE_INTERVENTION, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_MONSTRANCE, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_INTRUDER, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_DAMOCLES, 2, 2), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_FREE_LEMONADE, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_WAVY_CAP, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_ROCKET_IN_A_JAR, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_ALABASTER_BOX, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_LUNA, 2, 2), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_MERCURIUS, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_MARS, 2, 2), // Rep+ 0, 1
	ItemQuality(vfQuality, COLLECTIBLE_BATTERY_PACK, 0, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_SCOOPER, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_OCULAR_RIFT, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_BIRD_CAGE, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_LOST_SOUL, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_LODESTONE, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_GENESIS, 3, 3), // Rep+ 2, 3
	ItemQuality(vfQuality, COLLECTIBLE_MEAT_CLEAVER, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_EVIL_CHARM, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_PURGATORY, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_KNOCKOUT_DROPS, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_ERASER, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_AKELDAMA, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_PLUM_FLUTE, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_VADE_RETRO, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_SPIN_TO_WIN, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_CARD_READING, 3, 3), // Rep+ 3, 2
	ItemQuality(vfQuality, COLLECTIBLE_STRAW_MAN, 2, 2), // Rep+ 1, 2
	ItemQuality(vfQuality, COLLECTIBLE_POUND_OF_FLESH, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_SPIRIT_SHACKLES, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_ASTRAL_PROJECTION, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_LIL_PORTAL, 1, 1), // Rep+ 0, 0
	ItemQuality(vfQuality, COLLECTIBLE_JAR_OF_WISPS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_FRIEND_FINDER, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_VANISHING_TWIN, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_ISAACS_TOMB, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_ESAU_JR, 2, 2), // Rep+ 1, 2
	ItemQuality(vfQuality, COLLECTIBLE_BERSERK, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_DARK_ARTS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_ABYSS, 4, 4), // Rep+ 3, 3
	ItemQuality(vfQuality, COLLECTIBLE_SUPLEX, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_KEEPERS_BOX, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_EVERYTHING_JAR, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_ANIMA_SOLA, 3, 3), // Rep+ 2, 2
	ItemQuality(vfQuality, COLLECTIBLE_GHOST_BOMBS, 2, 2), // Rep+ 1, 1
	ItemQuality(vfQuality, COLLECTIBLE_DECAP_ATTACK, 2, 2), // Rep+ 1, 1
	// 1.9.7.4 changed the tags of 49 items and 7 trinkets.
	ItemTags(vfTags, COLLECTIBLE_SKATOLE, 0, TAG_OFFENSIVE), // Rep+ +offensive
	ItemTags(vfTags, COLLECTIBLE_HALO_OF_FLIES, TAG_MONSTER_MANUAL, 0), // Rep+ -monstermanual
	ItemTags(vfTags, COLLECTIBLE_1UP, 0, TAG_UNIQUE_FAMILIAR), // Rep+ +uniquefamiliar
	ItemTags(vfTags, COLLECTIBLE_VIRUS, TAG_NO_LOST_BR, TAG_OFFENSIVE), // Rep+ +offensive -nolostbr
	ItemTags(vfTags, COLLECTIBLE_BIBLE, TAG_OFFENSIVE, TAG_NO_LOST_BR), // Rep+ +nolostbr -offensive
	ItemTags(vfTags, COLLECTIBLE_ROSARY, TAG_NO_LOST_BR, TAG_OFFENSIVE | TAG_TEARS_UP), // Rep+ +offensive +tearsup -nolostbr
	ItemTags(vfTags, COLLECTIBLE_OUIJA_BOARD, TAG_NO_LOST_BR, TAG_OFFENSIVE | TAG_TEARS_UP), // Rep+ +offensive +tearsup -nolostbr
	ItemTags(vfTags, COLLECTIBLE_STIGMATA, 0, TAG_NO_LOST_BR), // Rep+ +nolostbr
	ItemTags(vfTags, COLLECTIBLE_INFESTATION, 0, TAG_FLY), // Rep+ +fly
	ItemTags(vfTags, COLLECTIBLE_DADDY_LONGLEGS, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_RAINBOW_BABY, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_ABEL, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_SMB_SUPER_FAN, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_GOAT_HEAD, 0, TAG_NO_GREED), // Rep+ +nogreed
	ItemTags(vfTags, COLLECTIBLE_DARK_BUM, 0, TAG_OFFENSIVE), // Rep+ +offensive
	ItemTags(vfTags, COLLECTIBLE_PUNCHING_BAG, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_HOW_TO_JUMP, 0, TAG_NO_CANTRIP | TAG_NO_LOST_BR), // Rep+ +nocantrip +nolostbr
	ItemTags(vfTags, COLLECTIBLE_SATANIC_BIBLE, TAG_NO_LOST_BR, TAG_OFFENSIVE), // Rep+ +offensive -nolostbr
	ItemTags(vfTags, COLLECTIBLE_EPIPHORA, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_TRACTOR_BEAM, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_OBSESSED_FAN, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_MULTIDIMENSIONAL_BABY, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_MILK, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_D7, 0, TAG_NO_GREED), // Rep+ +nogreed
	ItemTags(vfTags, COLLECTIBLE_POKE_GO, 0, TAG_NO_GREED | TAG_SUMMONABLE), // Rep+ +nogreed +summonable
	ItemTags(vfTags, COLLECTIBLE_BUDDY_IN_A_BOX, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_LIL_DELIRIUM, 0, TAG_BABY), // Rep+ +baby
	ItemTags(vfTags, COLLECTIBLE_7_SEALS, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_DEATHS_LIST, 0, TAG_LAZ_SHARED), // Rep+ +lazarusshared
	ItemTags(vfTags, COLLECTIBLE_DIVORCE_PAPERS, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_BRITTLE_BONES, TAG_NO_LOST_BR, TAG_OFFENSIVE | TAG_TEARS_UP), // Rep+ +offensive +tearsup -nolostbr
	ItemTags(vfTags, COLLECTIBLE_IT_HURTS, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_BLOOD_PUPPY, 0, TAG_MONSTER_MANUAL | TAG_SUMMONABLE), // Rep+ +monstermanual +summonable
	ItemTags(vfTags, COLLECTIBLE_RED_KEY, 0, TAG_NO_CANTRIP), // Rep+ +nocantrip
	ItemTags(vfTags, COLLECTIBLE_VOODOO_HEAD, 0, TAG_NO_GREED), // Rep+ +nogreed
	ItemTags(vfTags, COLLECTIBLE_MEMBER_CARD, 0, TAG_LAZ_SHARED_GLOBAL), // Rep+ +lazarussharedglobal
	ItemTags(vfTags, COLLECTIBLE_LOST_SOUL, 0, TAG_UNIQUE_FAMILIAR), // Rep+ +uniquefamiliar
	ItemTags(vfTags, COLLECTIBLE_LIL_DUMPY, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_BIRDS_EYE, 0, TAG_SUMMONABLE), // Rep+ +summonable
	ItemTags(vfTags, COLLECTIBLE_STAR_OF_BETHLEHEM, 0, TAG_UNIQUE_FAMILIAR), // Rep+ +uniquefamiliar
	ItemTags(vfTags, COLLECTIBLE_CUBE_BABY, 0, TAG_MONSTER_MANUAL | TAG_OFFENSIVE | TAG_SUMMONABLE), // Rep+ +monstermanual +offensive +summonable
	ItemTags(vfTags, COLLECTIBLE_GUPPYS_EYE, 0, TAG_DEAD), // Rep+ +dead
	ItemTags(vfTags, COLLECTIBLE_STRAW_MAN, 0, TAG_UNIQUE_FAMILIAR), // Rep+ +uniquefamiliar
	ItemTags(vfTags, COLLECTIBLE_SAUSAGE, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_WORM_FRIEND, 0, TAG_MONSTER_MANUAL), // Rep+ +monstermanual
	ItemTags(vfTags, COLLECTIBLE_SANGUINE_BOND, 0, TAG_LAZ_SHARED_GLOBAL), // Rep+ +lazarussharedglobal
	ItemTags(vfTags, COLLECTIBLE_BLOODY_GUST, 0, TAG_TEARS_UP), // Rep+ +tearsup
	ItemTags(vfTags, COLLECTIBLE_BAG_OF_CRAFTING, 0, TAG_NO_CANTRIP), // Rep+ +nocantrip
	ItemTags(vfTags, COLLECTIBLE_IBS, 0, TAG_POOP), // Rep+ +poop
	TrinketTags(vfTags, TRINKET_BLACK_LIPSTICK, 0, TAG_NO_GREED), // Rep+ +nogreed
	TrinketTags(vfTags, TRINKET_BIBLE_TRACT, 0, TAG_NO_GREED), // Rep+ +nogreed
	TrinketTags(vfTags, TRINKET_MYSTERIOUS_PAPER, 0, TAG_NO_CHALLENGE), // Rep+ +nochallenge
	TrinketTags(vfTags, TRINKET_MISSING_POSTER, 0, TAG_NO_CHALLENGE), // Rep+ +nochallenge
	TrinketTags(vfTags, TRINKET_BROKEN_ANKH, 0, TAG_NO_CHALLENGE), // Rep+ +nochallenge
	TrinketTags(vfTags, TRINKET_CHILDS_HEART, 0, TAG_NO_GREED), // Rep+ +nogreed
	TrinketTags(vfTags, TRINKET_MOMS_PEARL, 0, TAG_NO_GREED), // Rep+ +nogreed
};

struct ItemMetadataState {
	uint64_t addedTags = 0;
	uint64_t removedTags = 0;
	bool qualityApplied = false;
	int originalQuality = 0;
	int appliedQuality = 0;
	bool craftQualityApplied = false;
	int originalCraftQuality = 0;
	int appliedCraftQuality = 0;
	bool modTags = false;
	bool modQuality = false;
	bool modCraftQuality = false;
};

using ItemMetadataKey = std::pair<bool, int>; // { trinket, id }
static std::map<ItemMetadataKey, ItemMetadataState> itemMetadataStates;

static ItemConfig_Item* GetOverriddenItem(ItemConfig* config, bool trinket, int id) {
	return trinket ? config->GetTrinket(id) : config->GetCollectible(id);
}

static void UndoItemMetadata(ItemConfig_Item* item, ItemMetadataState& state) {
	item->tags = (item->tags & ~state.addedTags) | state.removedTags;
	state.addedTags = state.removedTags = 0;

	if (state.qualityApplied && item->quality == state.appliedQuality) {
		item->quality = state.originalQuality;
	}
	state.qualityApplied = false;

	if (state.craftQualityApplied && item->craftingQuality == state.appliedCraftQuality) {
		item->craftingQuality = state.originalCraftQuality;
	}
	state.craftQualityApplied = false;
}

static void ApplyItemMetadata(const ItemMetadataKey& key, ItemConfig_Item* item, ItemMetadataState& state) {
	uint64_t addTags = 0;
	uint64_t removeTags = 0;
	int quality = -1;
	int craftQuality = -1;
	for (const ItemMetadataOverride& entry : itemMetadataOverrides) {
		if (entry.trinket != key.first || entry.id != key.second || repentogonOptions.*entry.toggle) {
			continue;
		}
		addTags |= entry.addTags;
		removeTags |= entry.removeTags;
		if (entry.quality >= 0) {
			quality = entry.quality;
		}
		if (entry.craftQuality != -1) {
			craftQuality = entry.craftQuality;
		}
	}

	if (!state.modTags) {
		state.addedTags = addTags & ~item->tags;
		state.removedTags = removeTags & item->tags;
		item->tags = (item->tags | addTags) & ~removeTags;
	}

	if (!state.modQuality && quality >= 0) {
		state.qualityApplied = true;
		state.originalQuality = item->quality;
		state.appliedQuality = quality;
		item->quality = quality;
	}

	if (!state.modCraftQuality && craftQuality != -1) {
		state.craftQualityApplied = true;
		state.originalCraftQuality = item->craftingQuality;
		state.appliedCraftQuality = craftQuality;
		item->craftingQuality = craftQuality;
	}
}

static void ForEachOverriddenItem(ItemConfig* config, void (*fn)(const ItemMetadataKey&, ItemConfig_Item*, ItemMetadataState&)) {
	for (auto& [key, state] : itemMetadataStates) {
		if (ItemConfig_Item* item = GetOverriddenItem(config, key.first, key.second)) {
			fn(key, item, state);
		}
	}
}

// ----- ITEM CHARGE OVERRIDE SYSTEM -----
enum ItemChargeType : unsigned int {
	ITEM_CHARGE_NORMAL = 0,
	ITEM_CHARGE_TIMED = 1,
	ITEM_CHARGE_SPECIAL = 2,
};

struct ItemCharge {
	unsigned int maxCharges;
	unsigned int chargeType;
};

struct ItemChargeOverride {
	bool REPENTOGONOptions::* toggle;
	int id;
	ItemCharge repPlus;
	ItemCharge vanilla;
};

static const ItemChargeOverride itemChargeOverrides[] = {
	// 1.9.7.9 raises Mega Bean's charge from 3 to 6 as part of its rework.
	{ &REPENTOGONOptions::vfMegaBeanRework, COLLECTIBLE_MEGA_BEAN, { 6, ITEM_CHARGE_NORMAL }, { 3, ITEM_CHARGE_NORMAL } },
	// 1.9.7.4 lowers Void's charge from 6 to 4.
	{ &REPENTOGONOptions::vfVoidCharge, COLLECTIBLE_VOID, { 4, ITEM_CHARGE_NORMAL }, { 6, ITEM_CHARGE_NORMAL } },
	// 1.9.7.4 lowers Butter Bean's timed recharge from 3 seconds to 2.
	{ &REPENTOGONOptions::vfButterBeanRecharge, COLLECTIBLE_BUTTER_BEAN, { 60, ITEM_CHARGE_TIMED }, { 90, ITEM_CHARGE_TIMED } },
	// 1.9.7.4 turns The Bean's 1 room charge into a 4 second timed recharge.
	{ &REPENTOGONOptions::vfTheBeanRecharge, COLLECTIBLE_BEAN, { 120, ITEM_CHARGE_TIMED }, { 1, ITEM_CHARGE_NORMAL } },
	// 1.9.7.4 turns Kidney Bean's 1 room charge into a 4 second timed recharge.
	{ &REPENTOGONOptions::vfKidneyBeanRecharge, COLLECTIBLE_KIDNEY_BEAN, { 120, ITEM_CHARGE_TIMED }, { 1, ITEM_CHARGE_NORMAL } },
};

static void ApplyItemCharges(ItemConfig* config) {
	for (const ItemChargeOverride& entry : itemChargeOverrides) {
		ItemConfig_Item* item = config->GetCollectible(entry.id);
		if (!item) {
			continue;
		}

		const bool repPlus = repentogonOptions.*entry.toggle;
		const ItemCharge& from = repPlus ? entry.vanilla : entry.repPlus;
		const ItemCharge& to = repPlus ? entry.repPlus : entry.vanilla;
		if (item->maxCharges == from.maxCharges && item->chargeType == from.chargeType) {
			item->maxCharges = to.maxCharges;
			item->chargeType = to.chargeType;
		}
	}
}

// ----- ITEM PERSISTENT EFFECT OVERRIDE SYSTEM -----
struct ItemPersistentOverride {
	bool REPENTOGONOptions::* toggle;
	int id;
	bool repPlus;
	bool vanilla;
};

static const ItemPersistentOverride itemPersistentOverrides[] = {
	// 1.9.7.4 keeps Milk!'s Tears up for the rest of the floor instead of the room.
	{ &REPENTOGONOptions::vfMilkRework, COLLECTIBLE_MILK, true, false },
};

static void ApplyItemPersistentEffects(ItemConfig* config) {
	for (const ItemPersistentOverride& entry : itemPersistentOverrides) {
		ItemConfig_Item* item = config->GetCollectible(entry.id);
		if (!item) {
			continue;
		}

		const bool repPlus = repentogonOptions.*entry.toggle;
		const bool from = repPlus ? entry.vanilla : entry.repPlus;
		if (item->persistentEffect == from) {
			item->persistentEffect = repPlus ? entry.repPlus : entry.vanilla;
		}
	}
}

// ----- ITEM HEARTS OVERRIDE SYSTEM -----
struct ItemHeartsOverride {
	bool REPENTOGONOptions::* toggle;
	int id;
	int repPlus;
	int vanilla;
};

static const ItemHeartsOverride itemHeartsOverrides[] = {
	// 1.9.7.4 makes Jupiter heal 2 red hearts instead of half a heart.
	{ &REPENTOGONOptions::vfJupiterHeal, COLLECTIBLE_JUPITER, 4, 1 },
};

static void ApplyItemHearts(ItemConfig* config) {
	for (const ItemHeartsOverride& entry : itemHeartsOverrides) {
		ItemConfig_Item* item = config->GetCollectible(entry.id);
		if (!item) {
			continue;
		}

		const bool repPlus = repentogonOptions.*entry.toggle;
		const int from = repPlus ? entry.vanilla : entry.repPlus;
		if (item->addHearts == from) {
			item->addHearts = repPlus ? entry.repPlus : entry.vanilla;
		}
	}
}

HOOK_METHOD(ItemConfig, Load, (char* xmlpath, ModEntry* modentry) -> void) {
	super(xmlpath, modentry);
	ApplyItemCharges(this);
	ApplyItemPersistentEffects(this);
	ApplyItemHearts(this);
}

void ApplyVanillaItemMetadata() {
	ForEachOverriddenItem(g_Manager->GetItemConfig(), [](const ItemMetadataKey& key, ItemConfig_Item* item, ItemMetadataState& state) {
		UndoItemMetadata(item, state);
		ApplyItemMetadata(key, item, state);
	});
	ApplyItemCharges(g_Manager->GetItemConfig());
	ApplyItemPersistentEffects(g_Manager->GetItemConfig());
	ApplyItemHearts(g_Manager->GetItemConfig());
}

// ----- ITEM POOL WEIGHT OVERRIDE SYSTEM -----
struct PoolWeights {
	float weight;
	float decreaseBy;
	float removeOn;

	bool Matches(const PoolItem& item) const {
		return item._initialWeight == weight && item._decreaseBy == decreaseBy && item._removeOn == removeOn;
	}
};

struct ItemPoolOverride {
	bool REPENTOGONOptions::* toggle; // Rep+ values while true, Rep values while false
	int pool;
	int id;
	PoolWeights repPlus;
	PoolWeights vanilla;
};

static const ItemPoolOverride itemPoolOverrides[] = {
	// 1.9.7.11 makes the D20 rarer in the Greed Mode shop.
	{ &REPENTOGONOptions::vfGreedShopD20Rarity, POOL_GREED_SHOP, COLLECTIBLE_D20, { 0.1f, 0.1f, 0.01f }, { 1.0f, 1.0f, 0.1f } },
};

static void ApplyPoolWeights() {
	for (const ItemPoolOverride& entry : itemPoolOverrides) {
		const bool repPlus = repentogonOptions.*entry.toggle;
		const PoolWeights& from = repPlus ? entry.vanilla : entry.repPlus;
		const PoolWeights& to = repPlus ? entry.repPlus : entry.vanilla;

		ItemPool_Item& pool = g_Game->_itemPool._pools[entry.pool];
		for (PoolItem& item : pool._poolList) {
			if (item._itemID != (uint32_t)entry.id || !from.Matches(item)) {
				continue;
			}

			item._weight *= to.weight / from.weight;
			item._initialWeight = to.weight;
			item._decreaseBy = to.decreaseBy;
			item._removeOn = to.removeOn;
			pool._totalWeight += to.weight - from.weight;
		}
	}
}

void ApplyVanillaPoolWeights() {
	if (Isaac::IsInGame()) {
		ApplyPoolWeights();
	}
}

HOOK_METHOD(ItemPool, shuffle_pools, () -> void) {
	ApplyPoolWeights();
	super();
}

// ----- ITEM POOL ENTRY OVERRIDE SYSTEM -----
struct ItemPoolEntryOverride {
	bool REPENTOGONOptions::* toggle;
	int pool;
	int id;
	int after;
	PoolWeights vanilla;
};

static const ItemPoolEntryOverride itemPoolEntryOverrides[] = {
	// 1.9.7.4 removes Portable Slot from the Shop and Beggar pools and makes it a Slot Machine reward.
	{ &REPENTOGONOptions::vfPortableSlotSlotMachineReward, POOL_SHOP, COLLECTIBLE_PORTABLE_SLOT, COLLECTIBLE_CANDLE, { 1.0f, 1.0f, 0.1f } },
	{ &REPENTOGONOptions::vfPortableSlotSlotMachineReward, POOL_BEGGAR, COLLECTIBLE_PORTABLE_SLOT, COLLECTIBLE_BUM_FRIEND, { 1.0f, 0.5f, 0.1f } },
};

static const PoolItem* FindPoolItem(const ItemPool_Item& pool, int id) {
	for (const PoolItem& item : pool._poolList) {
		if (item._itemID == (uint32_t)id) {
			return &item;
		}
	}
	return nullptr;
}

static void RestoreItemPoolEntries(ItemPool* itemPool) {
	for (const ItemPoolEntryOverride& entry : itemPoolEntryOverrides) {
		if (repentogonOptions.*entry.toggle) {
			continue;
		}

		ItemPool_Item& pool = itemPool->_pools[entry.pool];
		if (FindPoolItem(pool, entry.id)) {
			continue;
		}

		std::vector<PoolItem>& list = pool._poolList;
		auto after = std::find_if(list.begin(), list.end(), [&](const PoolItem& item) { return item._itemID == (uint32_t)entry.after; });
		if (after == list.end()) {
			continue;
		}

		const PoolItem* source = nullptr;
		for (int i = 0; i < NUM_ITEMPOOLS && !source; i++) {
			source = FindPoolItem(itemPool->_pools[i], entry.id);
		}
		if (!source) {
			continue;
		}

		PoolItem item = *source;
		item._initialWeight = entry.vanilla.weight;
		item._weight = entry.vanilla.weight;
		item._decreaseBy = entry.vanilla.decreaseBy;
		item._removeOn = entry.vanilla.removeOn;
		list.insert(after + 1, item);
		pool._totalWeight += item._weight;
	}
}

HOOK_METHOD(ItemPool, load_pools, (char* xmlpath, bool ismod) -> void) {
	super(xmlpath, ismod);
	if (!ismod && !IsModXmlPath(xmlpath)) {
		RestoreItemPoolEntries(this);
	}
}

void RefreshVanillaFeatureStats(const bool* toggle) {
	int cacheFlags = 0;
	if (toggle == &repentogonOptions.vfLudovicoShotSpeed) {
		cacheFlags |= CACHE_SHOTSPEED;
	}
	if (toggle == &repentogonOptions.vfEpiphoraSmoothTears) {
		cacheFlags |= CACHE_FIREDELAY;
	}
	if (toggle == &repentogonOptions.vfMarkPactEvilItems) {
		cacheFlags |= CACHE_DAMAGE;
	}

	if (cacheFlags == 0 || !Isaac::IsInGame()) {
		return;
	}

	for (Entity_Player* player : g_Game->GetPlayerManager()->_playerList) {
		if (toggle == &repentogonOptions.vfEpiphoraSmoothTears && *toggle && player->_epiphoraCharge > 180) {
			player->_epiphoraCharge = 180;
		}
		player->AddCacheFlags(cacheFlags);
		player->EvaluateItems();
	}
}

HOOK_METHOD(ItemConfig, LoadMetadata, (char* xmlpath, ModEntry* modentry) -> void) {
	const bool fromMod = IsModXmlPath(xmlpath);

	if (fromMod) {
		ForEachOverriddenItem(this, [](const ItemMetadataKey&, ItemConfig_Item* item, ItemMetadataState& state) { UndoItemMetadata(item, state); });
	}
	else {
		itemMetadataStates.clear();
	}

	struct MetadataSnapshot {
		uint64_t tags;
		int quality;
		int craftQuality;
	};
	std::map<ItemMetadataKey, MetadataSnapshot> before;
	for (const ItemMetadataOverride& entry : itemMetadataOverrides) {
		if (ItemConfig_Item* item = GetOverriddenItem(this, entry.trinket, entry.id)) {
			before[{ entry.trinket, entry.id }] = { item->tags, item->quality, item->craftingQuality };
		}
	}

	super(xmlpath, modentry);

	for (const ItemMetadataOverride& entry : itemMetadataOverrides) {
		const ItemMetadataKey key = { entry.trinket, entry.id };
		ItemConfig_Item* item = GetOverriddenItem(this, entry.trinket, entry.id);
		if (!item) {
			continue;
		}

		ItemMetadataState& state = itemMetadataStates[key];
		if (fromMod) {
			auto previous = before.find(key);
			if (previous == before.end()) {
				state.modTags = state.modQuality = state.modCraftQuality = true;
			}
			else {
				state.modTags |= item->tags != previous->second.tags;
				state.modQuality |= item->quality != previous->second.quality;
				state.modCraftQuality |= item->craftingQuality != previous->second.craftQuality;
			}
		}
	}

	ForEachOverriddenItem(this, ApplyItemMetadata);
}
// ----- END ITEM METADATA OVERRIDE -----

// ----- ABYSS REIMPLEMENTATION -----
// Full reimplementation of Repentance's Abyss, pre 1.9.7.4 rework.

static const BitSet128 kLocustTearHoming(1u << 2, 0, 0, 0);
static const BitSet128 kLocustTearShielded(0, 1u << 2, 0, 0);
static const BitSet128 kLocustTearBone(0, 1u << 19, 0, 0);
static const BitSet128 kLocustTearJacobs(0, 1u << 23, 0, 0);
static const BitSet128 kLocustTearRift(0, 0, 1u << 12, 0);
static const BitSet128 kLocustTearLudovico(0, 0, 0, 1u << 31);

static constexpr unsigned int FAMILIAR_ABYSS_LOCUST = 231;
static constexpr unsigned long long FLAG_LOCUST_FRIENDLY_NO_TARGET = 0x20000010;
static constexpr unsigned long long FLAG_LOCUST_NO_KNOCKBACK = 0x4000000;

static bool HasAnyFlag(BitSet128 flags, const BitSet128& mask) { return flags.HasAny(mask); }

static float AbyssRandomFloat() {
	const unsigned int value = Isaac::genrand_int32();
	return (float)(double)value * 2.3283064365386963e-10f;
}

static float AbyssLength(float x, float y) { return std::sqrt(x * x + y * y); }

static Vector AbyssNormalized(const Vector& v) {
	const float length = AbyssLength(v.x, v.y);
	if (length > 0.0f) {
		const float inverse = 1.0f / length;
		return Vector(v.x * inverse, v.y * inverse);
	}
	return v;
}

static float AbyssDistance(const Vector& a, const Vector& b) { return AbyssLength(a.x - b.x, a.y - b.y); }

static Vector AbyssRandomVector() {
	const float angle = AbyssRandomFloat() * 3.1415927f * 2.0f;
	return Vector((float)std::cos((double)angle), (float)std::sin((double)angle));
}

struct Locust179 {
	float damageMultiplier = 1.0f;
	BitSet128 tearFlags;
	float damageMultiplier2 = 1.0f;
	BitSet128 tearFlags2;
	float speed = 1.0f;
	unsigned int collisionInterval = 7;
	float scale = 1.0f;
	float procChance = 0.25f;
	int count = 1;
	ColorMod overlayColor;
	ColorMod color;
	ColorMod backColor;
	std::string overlayGfx;
	std::string backGfx;
	std::string gfx;
};

static std::unordered_map<int, Locust179> locusts179;
static const Locust179 defaultLocust179;

static const Locust179& GetLocust179(int id) {
	auto it = locusts179.end();
	if (g_Manager->GetItemConfig()->GetCollectible(id)) {
		it = locusts179.find(id);
	}
	if (it == locusts179.end()) {
		it = locusts179.find(COLLECTIBLE_BREAKFAST);
	}
	return it != locusts179.end() ? it->second : defaultLocust179;
}

static const Locust179& FamiliarLocust179(Entity_Familiar* familiar) {
	return GetLocust179(familiar->_variant == FAMILIAR_ABYSS_LOCUST ? familiar->_subtype : COLLECTIBLE_BREAKFAST);
}

static const char vanillaLocustsXml179[] = R"(<locusts gfxroot="gfx/familiar/locusts/">
	<color name="default" />
	<color name="fly_red" r="768" g="512" b="512" or="0" og="-255" ob="-255"/>
	<color name="fly_green" r="512" g="768" b="512" or="-255" og="0" ob="-255"/>
	<color name="fly_blue" r="512" g="512" b="768" or="-255" og="-255" ob="0"/>
	<color name="fly_yellow" r="1024" g="768" b="512" or="0" og="0" ob="-255"/>
	<color name="fly_orange" r="1024" g="512" b="512" or="0" og="0" ob="-255"/>
	<color name="fly_black" r="255" g="255" b="255"/>
	<color name="fly_purple" r="768" g="512" b="1024" or="0" og="-255" ob="0"/>
	<color name="fly_pink" r="1024" g="512" b="768" or="0" og="-255" ob="0"/>
	<color name="fly_cyan" r="680" g="1024" b="1024" or="0" og="0" ob="0"/>
	<locust id="2" count="3" color="fly_red" />
	<locust id="3" tearFlags="2" color="fly_purple" />
	<locust id="4" damageMultiplier="3" scale="1.25" color="fly_red" gfx="big.png" />
	<locust id="6" damageMultiplier="1" speed="1.3" collisionInterval="5" color="fly_yellow" />
	<locust id="7" damageMultiplier="2" color="fly_red" />
	<locust id="10" damageMultiplier="0.5" color="fly_black" count="2" />
	<locust id="13" tearFlags2="4" color="fly_green" />
	<locust id="25" color="fly_red" />
	<locust id="103" tearFlags2="4" color="fly_green" />
	<locust id="118" damageMultiplier="1" speed="1" scale="1.25" color="fly_black" gfx="big.png" />
	<locust id="149" damageMultiplier="1.5" speed="0.8" scale="1.25" color="fly_green" tearFlags="4 12" gfx="big.png" />
	<locust id="153" count="4" color="fly_red" />
	<locust id="257" tearFlags="22" color="fly_orange" backGfx="flame.png" backColor="fly_orange" />
	<locust id="305" tearFlags2="4" color="fly_green" />
	<locust id="374" tearFlags2="39" color="fly_cyan" backGfx="glow.png" backColor="fly_cyan" />
	<locust id="494" tearFlags="55" color="fly_cyan" overlayGfx="spark.png" overlayColor="fly_cyan" />
	<locust id="559" tearFlags="55" color="fly_cyan" overlayGfx="spark.png" overlayColor="fly_cyan" />
</locusts>)";

static const char* LocustXmlValue(rapidxml::xml_attribute<char>* attribute) {
	return attribute && attribute->value() ? attribute->value() : "";
}

static void ParseLocustTearFlags179(const char* text, BitSet128& flags) {
	std::istringstream stream(text);
	std::string token;
	while (stream >> token) {
		const int bit = std::atoi(token.c_str());
		if (bit < 0 || bit >= 128) {
			continue;
		}
		unsigned int* words[] = { &flags.ll, &flags.lh, &flags.hl, &flags.hh };
		*words[bit >> 5] |= 1u << (bit & 0x1f);
	}
}

static ColorMod ParseLocustColorPreset179(rapidxml::xml_node<char>* node) {
	ColorMod color;
	for (rapidxml::xml_attribute<char>* attribute = node->first_attribute(); attribute; attribute = attribute->next_attribute()) {
		const std::string name = attribute->name();
		const float value = (float)std::atof(LocustXmlValue(attribute)) / 255.0f;
		if (name == "r") color._tint[0] = value;
		else if (name == "g") color._tint[1] = value;
		else if (name == "b") color._tint[2] = value;
		else if (name == "a") color._tint[3] = value;
		else if (name == "cr") color._colorize[0] = value;
		else if (name == "cg") color._colorize[1] = value;
		else if (name == "cb") color._colorize[2] = value;
		else if (name == "ca") color._colorize[3] = value;
		else if (name == "or") color._offset[0] = value;
		else if (name == "og") color._offset[1] = value;
		else if (name == "ob") color._offset[2] = value;
	}
	return color;
}

static void ParseLocustXml179(char* text) {
	rapidxml::xml_document<char> document;
	try {
		document.parse<0>(text);
	}
	catch (...) {
		return;
	}

	rapidxml::xml_node<char>* root = document.first_node("locusts");
	if (!root) {
		return;
	}

	const std::string gfxRoot = LocustXmlValue(root->first_attribute("gfxroot"));
	std::unordered_map<std::string, ColorMod> colors;
	ItemConfig* itemConfig = g_Manager->GetItemConfig();

	for (rapidxml::xml_node<char>* node = root->first_node(); node; node = node->next_sibling()) {
		const std::string tag = node->name();
		if (tag == "color") {
			const std::string name = LocustXmlValue(node->first_attribute("name"));
			if (!name.empty()) {
				colors[name] = ParseLocustColorPreset179(node);
			}
			continue;
		}

		rapidxml::xml_attribute<char>* idAttribute = node->first_attribute("id");
		if (tag != "locust" || !idAttribute) {
			continue;
		}

		const int id = std::atoi(LocustXmlValue(idAttribute));
		if (id < 0 || !itemConfig->GetCollectible(id)) {
			continue;
		}

		Locust179 locust;
		bool keepsProcChance = false;
		for (rapidxml::xml_attribute<char>* attribute = node->first_attribute(); attribute; attribute = attribute->next_attribute()) {
			const std::string name = attribute->name();
			const char* value = LocustXmlValue(attribute);
			if (name == "speed") locust.speed = (float)std::atof(value);
			else if (name == "scale") locust.scale = (float)std::atof(value);
			else if (name == "procChance") { locust.procChance = (float)std::atof(value); keepsProcChance = true; }
			else if (name == "tearFlags") ParseLocustTearFlags179(value, locust.tearFlags);
			else if (name == "tearFlags2") { ParseLocustTearFlags179(value, locust.tearFlags2); keepsProcChance = true; }
			else if (name == "damageMultiplier") locust.damageMultiplier = (float)std::atof(value);
			else if (name == "damageMultiplier2") { locust.damageMultiplier2 = (float)std::atof(value); keepsProcChance = true; }
			else if (name == "color" || name == "backColor" || name == "overlayColor") {
				auto preset = colors.find(value);
				const ColorMod color = preset != colors.end() ? preset->second : ColorMod();
				(name == "color" ? locust.color : name == "backColor" ? locust.backColor : locust.overlayColor) = color;
			}
			else if (name == "gfx") locust.gfx = gfxRoot + value;
			else if (name == "backGfx") locust.backGfx = gfxRoot + value;
			else if (name == "overlayGfx") locust.overlayGfx = gfxRoot + value;
			else if (name == "count") locust.count = (short)std::atoi(value);
		}

		if (!keepsProcChance) {
			locust.procChance = 0.0f;
		}

		locusts179[id] = locust;
	}
}

HOOK_METHOD(ItemConfig, LoadLocustConfig, (char* xmlpath, ModEntry* modentry) -> void) {
	super(xmlpath, modentry);

	if (!IsModXmlPath(xmlpath)) {
		locusts179.clear();
		std::vector<char> text(vanillaLocustsXml179, vanillaLocustsXml179 + sizeof(vanillaLocustsXml179));
		ParseLocustXml179(text.data());
		return;
	}

	std::ifstream file(xmlpath, std::ios::binary);
	if (!file) {
		return;
	}
	std::vector<char> text((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
	text.push_back('\0');
	ParseLocustXml179(text.data());
}

static float AbyssFamiliarMultiplier(Entity_Familiar* familiar) {
	familiar->GetMultiplier();
	float multiplier;
	__asm {
		movss multiplier, xmm0
	}
	return multiplier;
}

static float AbyssCollisionMass(Entity* collider, Entity* other) {
	collider->GetCollisionMass(other);
	float mass;
	__asm {
		movss mass, xmm0
	}
	return mass;
}

static void AbyssSpawnLocusts(Entity_Player* player, int collectible, const Vector& position) {
	const Locust179& locust = GetLocust179(collectible);
	for (int i = 0; i < locust.count; ++i) {
		const float speed = AbyssRandomFloat() * 4.0f + 6.0f;
		float angle = AbyssRandomFloat() * 3.1415927f;
		angle += angle;
		const Vector velocity((float)std::cos((double)angle) * speed, (float)std::sin((double)angle) * speed);
		const unsigned int seed = Isaac::genrand_int32();
		Entity_Familiar* familiar = (Entity_Familiar*)g_Game->Spawn(ENTITY_FAMILIAR, FAMILIAR_ABYSS_LOCUST, position, velocity, player, collectible, seed, 0);
		familiar->_state = (Isaac::genrand_int32() & 1) + 4;
		familiar->Update();
	}

	const unsigned int seed = Isaac::genrand_int32();
	Entity* poof = g_Game->Spawn(ENTITY_EFFECT, 15, Vector(position.x + 0.0f, position.y + 10.0f), Vector(0.0f, 0.0f), nullptr, 0, seed, 0);
	ColorMod color(0.1f, 0.1f, 0.1f, 1.0f);
	poof->SetColor(&color, -1, 255, false, true);
	poof->Update();
}

static void AbyssLocustAppearance(Entity_Familiar* familiar) {
	const Locust179& locust = FamiliarLocust179(familiar);
	ANM2& sprite = familiar->_sprite;

	bool replaced = false;
	const std::string* sheets[] = { &locust.gfx, &locust.backGfx, &locust.overlayGfx };
	for (int layer = 0; layer < 3; ++layer) {
		if (!sheets[layer]->empty()) {
			std::string sheet = *sheets[layer];
			sprite.ReplaceSpritesheet(layer, sheet);
			replaced = true;
		}
	}
	if (replaced) {
		sprite.LoadGraphics(false);
	}

	const ColorMod* colors[] = { &locust.color, &locust.backColor, &locust.overlayColor };
	for (int layer = 0; layer < 3; ++layer) {
		if (LayerState* state = sprite.GetLayer(layer)) {
			state->_color = *colors[layer];
		}
	}

	familiar->_size = locust.scale * familiar->_entityConfig->collisionRadius;
}

static void AbyssLocustTriggerCollision(Entity_Familiar* familiar, const BitSet128& flags, Entity* collider) {
	Entity_Player* player = familiar->_player;
	Room* room = g_Game->GetCurrentRoom();

	if (HasAnyFlag(flags, kLocustTearBone)) {
		for (int i = 0; i < 2; ++i) {
			float angle = AbyssRandomFloat() * 3.1415927f;
			angle += angle;
			const float sine = (float)std::sin((double)angle);
			const Vector velocity((float)std::cos((double)angle) * 10.0f, sine * 10.0f);
			const unsigned int seed = Isaac::genrand_int32();
			const Vector position(familiar->_pos.x - familiar->_velocity.x, familiar->_pos.y - familiar->_velocity.y);
			Entity_Tear* tear = (Entity_Tear*)g_Game->Spawn(ENTITY_TEAR, 29, position, velocity, player, 0, seed, 0);

			tear->SetCollisionDamage(familiar->_collisionDamage * 0.5f);
			BitSet128 tearFlags = flags;
			tearFlags.RemoveFlags(kLocustTearLudovico);
			tearFlags.RemoveFlags(kLocustTearBone);
			tear->SetTearFlags(tearFlags);
			tear->SetColor(&familiar->_sprite._color, -1, 255, false, true);
			tear->_parent.SetReference(familiar->_parent.GetReference());
			tear->Update();
		}
	}

	if (HasAnyFlag(flags, kLocustTearJacobs)) {
		Entity_Effect* lightning = Game::ChainLightning(&familiar->_pos, familiar->_collisionDamage * 0.5f, flags, player);
		if (collider) {
			lightning->_target.SetReference(collider);
		}
		lightning->Update();
	}

	if (HasAnyFlag(flags, kLocustTearRift) && room->IsPositionInRoom(&familiar->_pos, -10.0f)) {
		const float damage = familiar->_collisionDamage * 0.5f;
		Vector position;
		room->GetClampedPosition(&position, &familiar->_pos, 0.0f, 0.0f, 0.0f, 0.0f);
		const unsigned int seed = Isaac::genrand_int32();
		Entity_Effect* rift = (Entity_Effect*)g_Game->Spawn(ENTITY_EFFECT, 180, position, Vector(0.0f, 0.0f), player, 0, seed, 0); // EFFECT_RIFT
		rift->_sprite._scale = Vector(familiar->_sprite._scale.x * 1.0f, familiar->_sprite._scale.y * 1.0f);
		rift->SetCollisionDamage(damage);
		rift->_timeout = 60;
		rift->_lifespan = 60;
		rift->Update();
	}
}

static void AbyssLocustHit(Entity_Familiar* familiar, Entity* collider) {
	const unsigned int type = collider->_type;
	if (type - 10 > 0x3dd) {
		return;
	}
	if (!collider->IsVulnerableEnemy(nullptr) && type != ENTITY_FIREPLACE && type != ENTITY_MOVABLE_TNT && type != ENTITY_POOP) {
		return;
	}
	if (familiar->_hitList.IsEntityInHitList(collider)) {
		return;
	}
	familiar->_hitList.AddEntityToHitList(collider);

	const Locust179& locust = FamiliarLocust179(familiar);
	BitSet128 flags = locust.tearFlags;
	float multiplier = locust.damageMultiplier;
	if (locust.procChance > 0.0f && locust.procChance > AbyssRandomFloat()) {
		flags.AddFlags(locust.tearFlags2);
		multiplier *= locust.damageMultiplier2;
	}

	Entity_Player* player = familiar->_player;
	const float damage = (AbyssFamiliarMultiplier(familiar) * 0.25f + 0.75f) * multiplier * player->_tearPoisonDamage;

	unsigned long long damageFlags = 0;
	Entity_Tear::ApplyTearFlagModifiers(0, &damageFlags, 0, flags, 0.0f, familiar);
	EntityRef source(familiar);
	collider->TakeDamage(damage, damageFlags, &source, 30);
	Entity_Tear::ApplyTearFlagEffects(collider, &familiar->_pos, flags, familiar, damage);
	AbyssLocustTriggerCollision(familiar, flags, collider);

	if (familiar->_fireCooldown == -1) {
		familiar->_fireCooldown = -2;
	}

	if (player->_playerType == PLAYER_APOLLYON_B && player->HasCollectible(COLLECTIBLE_BIRTHRIGHT, false) && collider->IsVulnerableEnemy(nullptr) &&
		((familiar->_targetPos.x == 0.0f && familiar->_targetPos.y == 0.0f) || !familiar->_target.GetReference())) {
		familiar->SetTarget(collider);
		familiar->_targetPos = familiar->_pos;
	}

	if (!(collider->_flags & FLAG_LOCUST_NO_KNOCKBACK)) {
		Vector push = AbyssNormalized(familiar->_velocity);
		const float mass = AbyssCollisionMass(collider, familiar);
		if (mass > 0.0f) {
			push.x /= mass;
			push.y /= mass;
		}
		const float strength = familiar->_mass * 1.8000001f;
		push.x *= strength;
		push.y *= strength;
		collider->AddVelocity(&push, false);
	}
}

static void AbyssLocustAI(Entity_Familiar* familiar) {
	Entity_Player* player = familiar->_player;
	Room* room = g_Game->GetCurrentRoom();
	Vector& position = familiar->_pos;
	Vector& velocity = familiar->_velocity;

	*(unsigned int*)&familiar->_flags |= 0x44000000;

	const int state = familiar->_state;
	if (state > 0) {
		familiar->_friction *= 0.96f;
		familiar->_state = state - 1;
		familiar->_entityCollisionClass = 0;
		if (state - 1 == 0) {
			familiar->_entityCollisionClass = 4;
		}
		return;
	}

	const Locust179& locust = FamiliarLocust179(familiar);

	if (familiar->_fireCooldown >= 0) {
		bool wander = state == 0;
		if (state == -1 && 100.0f > AbyssDistance(player->_pos, position)) {
			familiar->_state = 0;
			wander = true;
		}

		if (wander) {
			velocity.x *= 0.86f;
			velocity.y *= 0.86f;
			const float speed = AbyssRandomFloat() * 1.5f + 0.5f;
			const float toPlayerX = (player->_pos.x - position.x) * 0.02f;
			const float toPlayerY = (player->_pos.y - position.y) * 0.02f;
			float angle = AbyssRandomFloat() * 3.1415927f;
			angle += angle;
			const float sine = (float)std::sin((double)angle);
			const float cosine = (float)std::cos((double)angle);
			Vector direction(cosine + toPlayerX, toPlayerY + sine);
			const float length = AbyssLength(direction.x, direction.y);
			if (length > 0.0f) {
				const float inverse = 1.0f / length;
				direction.x *= inverse;
				direction.y *= inverse;
			}
			velocity.x += direction.x * speed * familiar->_speedMultiplier;
			velocity.y += direction.y * speed * familiar->_speedMultiplier;
		}
		else {
			const float dx = player->_pos.x - position.x;
			const float dy = player->_pos.y - position.y;
			const float length = AbyssLength(dx, dy);
			float step = 0.0f;
			if (length >= 0.1f) {
				step = std::min(length * 0.15f, 6.0f) / length;
			}
			velocity.x += dx * step;
			velocity.y += dy * step;
			familiar->_friction *= 0.8f;
		}

		int cooldown = familiar->_fireCooldown;
		if (cooldown > 0) {
			if (familiar->_state != 0) {
				familiar->_entityGridCollisionClass = 0;
				familiar->_entityCollisionClass = 0;
				return;
			}
			familiar->_fireCooldown = --cooldown;
		}

		if (cooldown == 0 && player->_fireDirection != -1) {
			Vector direction = Isaac::GetAxisAlignedUnitVectorFromDir(player->_fireDirection);
			int aimDirection = 0;
			const bool aimed = familiar->TryAimAtMarkedTarget(&direction, &aimDirection, nullptr);
			const float speed = locust.speed * 10.0f;

			Vector clamped;
			room->GetClampedPosition(&clamped, &position, 5.0f, 5.0f, 5.0f, 5.0f);
			familiar->_friction = 1.0f;
			position = clamped;
			const float launchX = direction.x * speed;
			const float launchY = direction.y * speed;
			velocity.x = launchX;
			velocity.y = launchY;

			if (!aimed) {
				float playerX = player->_velocity.x * 0.6f;
				float playerY = player->_velocity.y * 0.6f;
				playerX += playerX;
				playerY += playerY;
				const Vector normal = AbyssNormalized(direction);
				const float dot = playerY * normal.y + playerX * normal.x;
				const float projectionX = dot * normal.x;
				const float projectionY = dot * normal.y;
				if (0.0f > direction.y * projectionY + direction.x * projectionX) {
					playerX -= projectionX;
					playerY -= projectionY;
				}
				velocity.x = launchX + playerX;
				velocity.y = launchY + playerY;
			}

			familiar->_state = -1;
			familiar->_fireCooldown = -1;

			std::vector<Entity_Familiar*> locusts;
			EntityList_EL* entities = room->GetEntityList()->GetUpdateEL();
			for (unsigned int i = 0; i < entities->_size; ++i) {
				Entity* entity = entities->_data[i];
				if (entity && entity->_type == ENTITY_FAMILIAR && ((Entity_Familiar*)entity)->_player == player && entity->_variant == familiar->_variant) {
					locusts.push_back((Entity_Familiar*)entity);
				}
			}
			if (!locusts.empty()) {
				const int count = (int)locusts.size();
				const int delay = std::max(3, 10 - count / 2);
				for (Entity_Familiar* other : locusts) {
					if (other != familiar && other->_fireCooldown >= 0 && other->_fireCooldown < delay) {
						other->_fireCooldown = delay;
					}
				}
			}
		}

		familiar->_entityGridCollisionClass = 0;
		familiar->_entityCollisionClass = 0;
		return;
	}

	familiar->_state = -1;
	float bestHuntScore = 1000000000.0f;

	if (familiar->_fireCooldown == -1 && HasAnyFlag(locust.tearFlags, kLocustTearHoming)) {
		if (!familiar->_target.GetReference() && familiar->IsFrame(4, familiar->_index)) {
			float bestScore = 1000000000.0f;
			Entity* best = nullptr;
			Vector ahead(velocity.x * 5.0f + position.x, velocity.y * 5.0f + position.y);
			EntityList_EL found = room->GetEntityList()->QueryRadius(&ahead, 128.0f, 8);
			for (unsigned int i = 0; i < found._size; ++i) {
				Entity* enemy = found._data[i];
				if (!enemy->IsVulnerableEnemy(nullptr) || (enemy->_flags & FLAG_LOCUST_FRIENDLY_NO_TARGET) || familiar->_hitList.IsEntityInHitList(enemy) || (Isaac::genrand_int32() & 1) == 0) {
					continue;
				}
				if (familiar->_entityGridCollisionClass == 4) {
					Vector enemyPosition = enemy->_pos;
					if (!room->CheckLine(&position, &enemyPosition, 3, 0, false, false, nullptr)) {
						continue;
					}
				}
				const Vector from(velocity.x * 5.0f + position.x, velocity.y * 5.0f + position.y);
				float score = AbyssDistance(from, enemy->_pos) + AbyssRandomFloat() * 128.0f;
				if (familiar->_hitList.IsEntityInHitList(enemy)) {
					score += 1000.0f;
				}
				if (bestScore > score) {
					bestScore = score;
					best = enemy;
				}
			}
			familiar->_target.SetReference(best);
			if (found._size) {
				found.Destroy();
			}
		}

		if (Entity* target = familiar->_target.GetReference()) {
			const Vector away(position.x - target->_pos.x, position.y - target->_pos.y);
			const float speed = AbyssLength(velocity.x, velocity.y);
			const Vector normal = AbyssNormalized(away);
			const float stepX = familiar->_speedMultiplier * normal.x;
			const float stepY = familiar->_speedMultiplier * normal.y;
			float newX = velocity.x * 0.8f - (stepX + stepX);
			float newY = velocity.y * 0.8f - (stepY + stepY);
			const float length = AbyssLength(newX, newY);
			if (length > 0.0f) {
				newX *= speed / length;
				newY *= speed / length;
			}
			velocity.x = newX;
			velocity.y = newY;
		}
	}

	bool returning = false;
	if (familiar->_collidesWithGrid) {
		const Vector wall = AbyssNormalized(familiar->_velocityOnCollidingWithWall);
		const Vector& wallDirection = familiar->_directionOfWallCollide;
		returning = wall.y * wallDirection.y + wall.x * wallDirection.x > 0.3f;
	}
	if (!returning && familiar->_subtype == COLLECTIBLE_NUMBER_ONE && AbyssDistance(position, player->_pos) > 100.0f) {
		returning = true;
	}
	if (!returning && familiar->_fireCooldown < -1) {
		returning = true;
	}

	if (returning) {
		familiar->_entityGridCollisionClass = 0;

		const int gridX = (int)((position.x - 40.0f) / 40.0f + 0.5f);
		const int gridY = (int)((position.y - 120.0f) / 40.0f + 0.5f);
		if (gridX >= 0 && gridX < (int)room->_gridWidth && gridY >= 0 && gridY < (int)room->_gridHeight) {
			const unsigned int index = gridY * room->_gridWidth + gridX;
			if (index <= 0x1bf) {
				if (GridEntity* grid = (&room->_gridEntities[0])[index]) {
					EntityRef noSource(nullptr);
					grid->Hurt(1, &noSource);
				}
			}
		}

		if (familiar->_targetPos.x == 0.0f && familiar->_targetPos.y == 0.0f) {
			velocity.x *= 0.8f;
			velocity.y *= 0.8f;
			if (--familiar->_fireCooldown < -10) {
				familiar->_fireCooldown = 30;
				familiar->_targetPos = Vector(0.0f, 0.0f);
			}
		}
		else {
			if (Entity* target = familiar->_target.GetReference()) {
				familiar->_targetPos = target->_pos;
			}

			if (player->_fireDirection == -1 || familiar->_fireCooldown < -15) {
				familiar->_targetPos = Vector(0.0f, 0.0f);
			}
			else {
				velocity.x *= 0.86f;
				velocity.y *= 0.86f;
				if (familiar->_fireCooldown >= -15) {
					--familiar->_fireCooldown;
				}

				Entity* target = familiar->_target.GetReference();
				if (target && target->_dead) {
					familiar->_target.SetReference(nullptr);
					target = nullptr;
				}
				if (!target && (Isaac::genrand_int32() & 1) == 0) {
					Entity* best = nullptr;
					EntityList_EL found = room->GetEntityList()->QueryRadius(&position, 50.0f, 8);
					for (unsigned int i = 0; i < found._size; ++i) {
						Entity* enemy = found._data[i];
						if (!enemy->IsVulnerableEnemy(nullptr) || (enemy->_flags & FLAG_LOCUST_FRIENDLY_NO_TARGET)) {
							continue;
						}
						const float score = AbyssDistance(position, enemy->_pos) + AbyssRandomFloat() * 128.0f;
						if (bestHuntScore > score) {
							bestHuntScore = score;
							best = enemy;
						}
					}
					if (best) {
						familiar->_target.SetReference(best);
					}
					if (found._size) {
						found.Destroy();
					}
				}

				if (familiar->_target.GetReference()) {
					familiar->_fireCooldown = -2;
				}

				const float speed = AbyssRandomFloat() * 1.5f + 0.5f;
				const Vector jitter = AbyssRandomVector();
				const Vector toTarget((familiar->_targetPos.x - position.x) * 0.02f + jitter.x, (familiar->_targetPos.y - position.y) * 0.02f + jitter.y);
				const Vector direction = AbyssNormalized(toTarget);
				velocity.x += speed * direction.x * familiar->_speedMultiplier;
				velocity.y += direction.y * speed * familiar->_speedMultiplier;
			}
		}
	}

	familiar->_entityGridCollisionClass = 3;
	familiar->_entityCollisionClass = 4;
}

static void AbyssUse(Entity_Player* player) {
	ItemConfig_Item* queued = player->_queuedItem._item;
	if (queued && (queued->type == 1 || queued->type == 3 || queued->type == 4) && !(queued->tags & 0x8000)) { // !TAG_QUEST
		AbyssSpawnLocusts(player, queued->id, player->_pos);
		player->DestroyQueueItem();
	}

	Room* room = g_Game->GetCurrentRoom();
	EntityList_EL* entities = room->GetEntityList()->GetUpdateEL();
	bool absorbed = false;
	for (unsigned int i = 0; i < entities->_size; ++i) {
		Entity* entity = entities->_data[i];
		if (entity->_type != ENTITY_PICKUP || entity->_dead) {
			continue;
		}

		Entity_Pickup* pickup = entity->ToPickup();
		if (!pickup || !pickup->CanReroll() || pickup->_price != 0 || pickup->_variant != 100 || pickup->_subtype == 0 || pickup->_timeout > 0) {
			continue;
		}

		const Vector position = pickup->_pos;
		AbyssSpawnLocusts(player, pickup->_subtype, position);
		pickup->_timeout = 4;
		pickup->TriggerTheresOptionsPickup();
		absorbed = true;
	}

	if (!absorbed) {
		return;
	}

	if (repentogonOptions.vfNewSoundEffects) {
		Manager::PlaySound(834, 1.0f, 2, false, 1.0f);
	}

	if (room->_roomType == 11 || room->_roomType == 17) { // ROOM_CHALLENGE, ROOM_BOSSRUSH
		g_Game->GetAmbush()->StartChallenge();
	}
}

bool VanillaAbyssRework() {
	return repentogonOptions.vfAbyssRework;
}

bool VanillaAbyssLocustHit(Entity_Familiar* familiar, Entity* collider) {
	if (repentogonOptions.vfAbyssRework) {
		return false;
	}
	AbyssLocustHit(familiar, collider);
	return true;
}

bool VanillaAbyssUse(Entity_Player* player) {
	if (repentogonOptions.vfAbyssRework) {
		return false;
	}
	AbyssUse(player);
	return true;
}

HOOK_METHOD(Entity_Familiar, ai_abyss_locust, () -> void) {
	if (repentogonOptions.vfAbyssRework) {
		super();
		return;
	}
	AbyssLocustAI(this);
}

HOOK_STATIC(Isaac, SpawnLocust, (Entity_Player* player, int collectibleType, Vector* pos) -> void, __cdecl) {
	if (repentogonOptions.vfAbyssRework) {
		super(player, collectibleType, pos);
		return;
	}
	AbyssSpawnLocusts(player, collectibleType, *pos);
}

HOOK_METHOD(Entity_Familiar, UpdateLocustAppearance, () -> void) {
	if (repentogonOptions.vfAbyssRework) {
		super();
		return;
	}
	AbyssLocustAppearance(this);
}

HOOK_METHOD(Entity_Familiar, SetLocustConfigIndex, (int index) -> void) {
	if (repentogonOptions.vfAbyssRework) {
		super(index);
		return;
	}
	this->_coins = index;
	this->_size = FamiliarLocust179(this).scale * this->_entityConfig->collisionRadius;
}

HOOK_METHOD(Entity_Familiar, GetCollisionInterval, () -> int) {
	if (repentogonOptions.vfAbyssRework || this->_variant != FAMILIAR_ABYSS_LOCUST) {
		return super();
	}
	return (int)FamiliarLocust179(this).collisionInterval;
}

HOOK_METHOD(Entity_Familiar, CanBlockProjectiles, () -> bool) {
	if (repentogonOptions.vfAbyssRework || this->_variant != FAMILIAR_ABYSS_LOCUST) {
		return super();
	}
	BitSet128 flags = FamiliarLocust179(this).tearFlags;
	return flags.HasAny(kLocustTearShielded);
}
// ----- END ABYSS (1.7.9b) -----

void VanillaBerkanoUse(Entity_Player* player) {
	player->AddBlueFlies(3, &player->_pos, nullptr);
	for (int i = 0; i < 3; ++i) {
		const float distance = AbyssRandomFloat() * 40.0f;
		const Vector direction = AbyssRandomVector();
		Vector position(direction.x * distance + player->_pos.x, direction.y * distance + player->_pos.y);
		Vector target(0.0f, 0.0f);
		player->ThrowBlueSpider(&position, &target);
	}
}

// ----- LIL PORTAL (1.7.9b) -----
static constexpr unsigned int FAMILIAR_LIL_PORTAL = 232;
static constexpr int FLAG_PORTAL_LINKED = 0x20000;
static const char* const lilPortalIdleAnims[] = { "Idle0", "Idle1", "Idle2", "Idle3" };
static const char* const lilPortalChargeAnims[] = { "Charge0", "Charge1", "Charge2", "Charge3" };

static int LilPortalFill(Entity_Familiar* familiar) {
	const int fill = familiar->_coins / 100;
	return fill < 0 ? 0 : (fill > 3 ? 3 : fill);
}

static bool IsLilPortalPickup(Entity* entity) {
	if (!entity || entity->_type != ENTITY_PICKUP || ((Entity_Pickup*)entity)->_price != 0) {
		return false;
	}
	switch (entity->_variant) {
	// too lazy to enum :croc:
	case 10: case 20: case 30: case 40: case 41: case 42: case 69: case 70: case 90: case 300: case 350:
		return true;
	default:
		return false;
	}
}

static int LilPortalNonVisitedRoomIndex(unsigned int seed) {
	Game* game = g_Game;
	const RoomDescriptor* current = game->GetCurrentRoomDesc();
	std::vector<int> candidates;
	for (int i = 0; i < (int)game->_nbRooms; ++i) {
		const RoomDescriptor& desc = game->_gridRooms[i];
		if (desc.VisitedCount == 0 && desc.Dimension == (int)game->_currentDimensionIdx &&
			(desc.Group == -1 || desc.Group == current->Group) && !(desc.Flags & FLAG_PORTAL_LINKED)) {
			candidates.push_back(i);
		}
	}

	if (!candidates.empty()) {
		const uint32_t* shifts = ((const uint32_t(*)[3])&s_Shifts)[44];
		uint32_t value = seed;
		value ^= value >> shifts[0];
		value ^= value << shifts[1];
		value ^= value >> shifts[2];
		return game->_gridRooms[candidates[value % candidates.size()]].SafeGridIndex;
	}

	const RoomDescriptor& devilRoom = game->_negativeGridRooms[0];
	if ((devilRoom.VisitedCount != 0 || (devilRoom.Flags & FLAG_PORTAL_LINKED)) && ((Level*)game)->IsNextStageAvailable()) {
		return -2; // ROOM_ERROR_IDX
	}
	return -1; // ROOM_DEVIL_IDX
}

static void LilPortalOpenPortal(Entity_Familiar* familiar) {
	Room* room = g_Game->_room;
	Vector position = familiar->_pos;
	if (room->GetGridCollisionAtPos(familiar->_pos) != 0) {
		Vector buffer;
		position = *room->FindFreePickupSpawnPosition(&buffer, &position, 40.0f, true, false, false);
	}

	familiar->_coins = 0;
	Manager::PlaySound(268, 1.0f, 2, false, 1.0f); // SOUND_PORTAL_SPAWN

	const int roomIdx = LilPortalNonVisitedRoomIndex(familiar->_dropRNG.Next());
	if (roomIdx == -1) {
		((Level*)g_Game)->InitializeDevilAngelRoom(false, false);
	}
	((Level*)g_Game)->GetRoomByIdx(roomIdx, -1)->Flags |= FLAG_PORTAL_LINKED;

	const unsigned int seed = familiar->_player->GetCollectibleRNG(COLLECTIBLE_LIL_PORTAL)->Next();
	g_Game->Spawn(ENTITY_EFFECT, 161, position, Vector(0.0f, 0.0f), nullptr, roomIdx + 1000, seed, 0); // EFFECT_PORTAL_TELEPORT
}

static void LilPortalAI(Entity_Familiar* familiar) {
	const bool addToGello = familiar->ShouldAddToConjoinedGello();
	Room* room = g_Game->_room;
	ANM2& sprite = familiar->_sprite;

	if (familiar->_subtype != 0) {
		familiar->_entityCollisionClass = 0;
		familiar->_visible = false;
		familiar->FollowParent();
		if (familiar->_subtype > 3) {
			familiar->_subtype = 0;
			familiar->_fireCooldown = 0;
			sprite.Play("Appear", false);
		}
		else if (familiar->_state++ > 300) {
			if (familiar->_subtype == 1) {
				const unsigned int seed = Isaac::genrand_int32();
				g_Game->Spawn(ENTITY_EFFECT, 15, familiar->_pos, Vector(0.0f, 0.0f), nullptr, 0, seed, 0); // EFFECT_POOF01
			}
			familiar->_subtype = familiar->_subtype + 1;
		}
		return;
	}

	Entity_Player* player = familiar->_player;
	familiar->_visible = true;
	familiar->_state = 0;
	int fireDirection = player->_fireDirection;
	Vector aim = Isaac::GetAxisAlignedUnitVectorFromDir(fireDirection);
	familiar->TryAimAtMarkedTarget(&aim, &fireDirection, nullptr);

	if (familiar->_fireCooldown < 0) {
		if (addToGello) {
			Entity_Familiar* gello = familiar->GetConjoinedGello();
			if (gello && gello->_shootDir != -1) {
				familiar->_velocity = Isaac::GetAxisAlignedUnitVectorFromDir(gello->_shootDir);
			}
		}

		const int fill = LilPortalFill(familiar);
		sprite.Play(lilPortalChargeAnims[fill], false);
		familiar->SetCollisionDamage((float)fill + (float)fill + 2.0f);

		EntityList_EL found = room->GetEntityList()->QueryRadius(&familiar->_pos, familiar->_size, 0x10);
		for (unsigned int i = 0; i < found._size; ++i) {
			Entity* pickup = found._data[i];
			if (IsLilPortalPickup(pickup)) {
				++g_ForcedEntityCollisionsCount;
				familiar->HandleCollision(pickup, true);
				pickup->HandleCollision(familiar, false);
				--g_ForcedEntityCollisionsCount;
			}
		}
		found.Destroy();

		if ((familiar->_collidesWithGrid || familiar->_fireCooldown < -1 || !room->IsPositionInRoom(&familiar->_pos, -100.0f)) &&
			!familiar->ShouldAddToConjoinedGello()) {
			familiar->_entityGridCollisionClass = 0;
			room->DamageGrid(room->GetGridIndex(&familiar->_pos), 1);
			familiar->_velocity.x *= 0.5f;
			familiar->_velocity.y *= 0.5f;
			if (--familiar->_fireCooldown < -10) {
				familiar->_fireCooldown = 30;
			}
		}
		familiar->_entityCollisionClass = 3;

		if (addToGello) {
			familiar->FollowParent();
			if (!familiar->GetConjoinedGello()) {
				familiar->_fireCooldown = 30;
			}
		}
		return;
	}

	familiar->FollowParent();
	const Vector& velocity = familiar->_velocity;
	if (familiar->_coins >= 301 && 400.0f > velocity.x * velocity.x + velocity.y * velocity.y) {
		sprite.Play("Spawn", false);
		if (sprite._animState.IsEventTriggered("Shoot")) {
			LilPortalOpenPortal(familiar);
		}
	}
	else {
		AnimationData* data = sprite._animState._animData;
		if (!data || data->_loop || !sprite._animState._isPlaying) {
			sprite.Play(lilPortalIdleAnims[LilPortalFill(familiar)], false);
		}
	}

	if (familiar->_fireCooldown > 0) {
		--familiar->_fireCooldown;
	}
	if (addToGello) {
		familiar->_fireCooldown = 0;
	}

	if (fireDirection != -1) {
		sprite._flipX = fireDirection == 0;
		AnimationData* data = sprite._animState._animData;
		if (familiar->_fireCooldown <= 0 && data && data->_loop) {
			const float speed = 10.0f;
			familiar->_fireCooldown = -1;
			familiar->_entityGridCollisionClass = addToGello ? 0 : 4;

			Vector shot(aim.x * speed, aim.y * speed);
			float playerX = player->_velocity.x;
			float playerY = player->_velocity.y;
			if (fireDirection == 0 || fireDirection == 2) {
				playerX = 0.0f;
			}
			else {
				playerY = 0.0f;
			}
			const float carryX = playerX * 0.6f;
			const float carryY = playerY * 0.6f;
			shot.x = carryX + carryX + shot.x;
			shot.y = carryY + carryY + shot.y;

			const float lengthSq = shot.x * shot.x + shot.y * shot.y;
			if (speed * speed > lengthSq && lengthSq > 0.0f) {
				const float length = std::sqrt(lengthSq);
				shot.x = shot.x / length * speed;
				shot.y = shot.y / length * speed;
			}
			familiar->_velocity = shot;
			familiar->_friction = 1.0f;
		}
	}
	familiar->_entityCollisionClass = 0;
}

HOOK_METHOD(Entity_Familiar, ai_chubby, () -> void) {
	if (!repentogonOptions.vfLilPortalRework && this->_variant == FAMILIAR_LIL_PORTAL) {
		LilPortalAI(this);
		return;
	}
	super();
}

HOOK_METHOD(Entity_Familiar, AddCoins, (int coins) -> void) {
	if (repentogonOptions.vfLilPortalRework || this->_variant != FAMILIAR_LIL_PORTAL) {
		super(coins);
		return;
	}

	int total = this->_coins + coins;
	this->_coins = total;
	if (total < 400) {
		while (total < 300 && total % 100 > 0) {
			total += 99;
			this->_coins = total;
		}
	}
	else {
		this->_coins = 399;
	}
	this->_player->AddBlueFlies(1, &this->_pos, nullptr);
}
// ----- END LIL PORTAL (1.7.9b) -----

// 1.9.7.11 makes The Siren unable to charm Isaac's Heart, and Lilith's Incubus.
HOOK_METHOD_PRIORITY(Entity_Familiar, CanCharm, 1000, () -> bool) {
	if (!repentogonOptions.vfSirenCharmHeartIncubus && (_variant == 62 || _variant == 80)) {
		return true;
	}
	
	return super();
}

// 1.9.7.4 makes Milk! block enemy shots and lets enemies damage it.
static constexpr unsigned int FAMILIAR_MILK = 100;

HOOK_METHOD_PRIORITY(Entity_Familiar, CanBlockProjectiles, 1000, () -> bool) {
	if (!repentogonOptions.vfMilkRework && _variant == FAMILIAR_MILK) {
		return false;
	}

	return super();
}

HOOK_METHOD_PRIORITY(Entity_Familiar, CanBeDamagedByEnemy, 1000, () -> bool) {
	if (!repentogonOptions.vfMilkRework && _variant == FAMILIAR_MILK) {
		return false;
	}

	return super();
}

// 1.9.7.4 makes Evil Charm protect against fireplaces, fire shots and mushroom poison,
// and lets Isaac stand in enemy creep for 1 second.
HOOK_METHOD(Entity_Player, HasEvilCharmProtection, (EntityRef source) -> bool) {
	if (!repentogonOptions.vfEvilCharmHazardImmunity) {
		return false;
	}

	return super(source);
}

// 1.9.7.11 spawns enemies in Boss Rush, Challenge Rooms, Great Gideon and Greed Mode waves through a spawn
// indicator effect. Repentance spawned them directly.
HOOK_STATIC(Entity_Effect, SpawnEnemyIndicator, (unsigned int type, unsigned int variant, const Vector* position, void* unused1, Entity* spawner, unsigned int subtype, unsigned int seed, void* unused2, int spawnGridIdx) -> Entity*, __stdcall) {
	if (repentogonOptions.vfEnemySpawnIndicators) {
		return super(type, variant, position, unused1, spawner, subtype, seed, unused2, spawnGridIdx);
	}

	Entity* entity = g_Game->Spawn(type, variant, *position, Vector(0, 0), spawner, subtype, seed, 0);

	if (spawnGridIdx != -1) {
		entity->_spawnGridIdx = spawnGridIdx;
	}

	if (spawner && spawner->_type == ENTITY_GIDEON) {
		entity->Update();
	}
	return entity;
}

// 1.9.7.11 gives most bosses a 1% chance to drop a thematic item or trinket.
HOOK_METHOD_PRIORITY(Room, GetBossThematicItem, -1000, (int* retCollectibleType, int* retTrinketType, unsigned int* seed) -> bool) {
	if (!repentogonOptions.vfBossThematicDrops) {
		*retCollectibleType = 0;
		*retTrinketType = 0;
		return false;
	}

	return super(retCollectibleType, retTrinketType, seed);
}

// 1.9.7.11 makes it so starting items can't be rerolled by D4 and friends.
HOOK_METHOD(Entity_Player, CanRerollCollectible, (int id, bool ignoreStartingItems) -> bool) {
	return super(id, ignoreStartingItems || !repentogonOptions.vfProtectedStartingItems);
}

// 1.9.7.11 makes the starting passives of Cain, Eve, Samson, Lazarus, Lilith and Bethany innate.
static constexpr int ACHIEVEMENT_LAZARUS_ANEMIC = 331;

static bool IsVanillaInnateCollectible(int playerType, int collectible) {
	return (playerType == PLAYER_LILITH && collectible == COLLECTIBLE_INCUBUS) ||
		(playerType == PLAYER_THELOST && collectible == COLLECTIBLE_HOLY_MANTLE);
}

HOOK_METHOD(Entity_Player, HasInnateCollectible, (int collectibleType, int unused) -> bool) {
	if (!repentogonOptions.vfClickerStartingItems && !IsVanillaInnateCollectible(this->GetPlayerType(), collectibleType)) {
		return false;
	}
	return super(collectibleType, unused);
}

static std::vector<int> VanillaStartingItems(int playerType) {
	switch (playerType) {
	case PLAYER_CAIN:
		return { COLLECTIBLE_LUCKY_FOOT };
	case PLAYER_EVE:
		return { COLLECTIBLE_WHORE_OF_BABYLON, COLLECTIBLE_DEAD_BIRD };
	case PLAYER_SAMSON:
		return { COLLECTIBLE_BLOODY_LUST };
	case PLAYER_LAZARUS:
		if (g_Game->GetChallenge() == 0 && g_Manager->GetPersistentGameData()->Unlocked(ACHIEVEMENT_LAZARUS_ANEMIC)) {
			return { COLLECTIBLE_ANEMIC };
		}
		return {};
	case PLAYER_LAZARUS2:
		return { COLLECTIBLE_ANEMIC };
	case PLAYER_LILITH:
		return { COLLECTIBLE_CAMBION_CONCEPTION };
	case PLAYER_BETHANY:
		return { COLLECTIBLE_BOOK_OF_VIRTUES };
	default:
		return {};
	}
}

// InitPostLevelInitStats copies the player config's collectibles into its starting item list, so lend it
// the 1.7.9b items for the call. Items a mod's players.xml already lists aren't added twice.
HOOK_METHOD(Entity_Player, InitPostLevelInitStats, () -> void) {
	EntityConfig_Player* config = repentogonOptions.vfClickerStartingItems ? nullptr : g_Manager->GetEntityConfig()->GetPlayer(this->GetPlayerType());
	if (!config) {
		super();
		return;
	}

	std::vector<int>& collectibles = config->_collectibles;
	const size_t originalSize = collectibles.size();
	for (const int item : VanillaStartingItems(this->GetPlayerType())) {
		if (std::find(collectibles.begin(), collectibles.end(), item) == collectibles.end()) {
			collectibles.push_back(item);
		}
	}

	super();

	collectibles.resize(originalSize);
}
