#include "IsaacRepentance.h"

#include "../../Patches/MinimapPatches.h"
#include "../../MiscFunctions.h"
#include "../../Patches/ItemConfigEx.h"

MOD_EXPORT Minimap* L_Minimap_Get() { 
	return &g_Game->_minimap; 
}

MOD_EXPORT void L_Minimap_GetDisplayedSize(Vector* out) {
	g_Game->_minimap.GetDisplayedSize(*out);
}

MOD_EXPORT void L_Minimap_Refresh() {
	g_Game->_minimap.Refresh();
}

MOD_EXPORT void L_Minimap_EnableCustomIcon(const char* modpath, int frame, int priority) {
	GetManualMapItemIcons().AddIcon(REPENTOGON::GetModByPath(modpath), frame, priority, true);
}

MOD_EXPORT void L_Minimap_DisableCustomIcon(const char* modpath, int frame) {
	GetManualMapItemIcons().RemoveIcon(REPENTOGON::GetModByPath(modpath), frame);
}

MOD_EXPORT bool L_Minimap_CustomIconEnabled(const char* modpath, int frame, bool manualOnly) {
	ModEntry* mod = REPENTOGON::GetModByPath(modpath);
	if (!mod) {
		return false;
	}
	if (GetManualMapItemIcons().HasIcon(mod, frame)) {
		return true;
	}
	if (!manualOnly) {
		return ItemConfigEx::GetActiveMapItemIcons().HasIcon(mod, frame);
	}
	return false;
}

// This vector is not directly exposed to the API, only used internally for the implementation of
// the luaside GetMapItemIcons function which copies all of the data before giving it to the user.
static std::vector<BelowMapIcon> s_MapIconsForLua;

MOD_EXPORT std::vector<BelowMapIcon>* L_Minimap_GetMapItemIcons() {
	s_MapIconsForLua = CalculateCurrentMapItemIcons();
	return &s_MapIconsForLua;
}
