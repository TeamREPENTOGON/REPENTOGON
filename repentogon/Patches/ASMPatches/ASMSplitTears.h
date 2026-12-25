#pragma once

#include <variant>
#include <string>

#include "IsaacRepentance.h"
#include "LuaCore.h"

namespace SplitTears {

enum SplitTearType {
	SPLIT_GENERIC,
	SPLIT_QUAD,  // Cricket's Body
	SPLIT_PARASITE,
	SPLIT_BONE,
	SPLIT_ABSORB,  // Lachryphagy
	SPLIT_SPORE,  // Mucormycosis
	SPLIT_STICKY,  // Explosivo/Booger/Spore for knives/lasers/ludo
	SPLIT_BURST,  // Haemolacria
	SPLIT_POP,  // Pop! + Lasers
	SPLIT_MULTIDIMENSIONAL,
	SPLIT_ANGELIC_PRISM,
	SPLIT_SWORD_BEAM,
};

typedef std::variant<SplitTearType, std::string> CustomSplitTearType;

// Shared lua function for Entity_Laser and Entity_Knife
LUALIB_API int Lua_FireSplitTear(lua_State* L);

Entity_Tear* FireSplitTear(Entity* sourceEntity, const Vector pos, const Vector vel, const float damageMult, const float sizeMult, const int variant, const CustomSplitTearType splitType);

bool RunPreFireSplitTearCallback(Entity* sourceEntity, const CustomSplitTearType& splitType);

void ASMPatchesForSplitTearCallback();

}  // namespace SplitTears
