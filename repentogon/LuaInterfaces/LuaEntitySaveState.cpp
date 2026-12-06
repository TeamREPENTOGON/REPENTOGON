#include "IsaacRepentance.h"
#include "LuaCore.h"
#include "../SaveStateManagement/EntitySaveStateManagement.h"
#include "../SaveStateManagement/EntitySaveStateEx.h"
#include "../Patches/MinimapPatches.h"
#include "../LuaClasses.h"
#include "../Patches/CustomModManager.h"

namespace ESSM = EntitySaveStateManagement;

MOD_EXPORT uint32_t* L_EntitySaveState_GetI7(EntitySaveState* saveState) {
	return &ESSM::EntitySaveState_GetI7(*saveState);
}

MOD_EXPORT int16_t* L_EntitySaveState_GetGridSpawnIdx(EntitySaveState* saveState) {
	return &ESSM::EntitySaveState_GetGridSpawnIdx(*saveState);
}

MOD_EXPORT void L_EntitiesSaveStateVector_Clear(std::vector<EntitySaveState>* vector) {
	ESSM::EntitySaveState_ClearBatch(*vector);
	vector->clear();
}

MOD_EXPORT bool L_EntitySaveState_GetMinimapIcon(EntitySaveState* saveState, MinimapIcon* out) {
	if (MinimapIcon* icon = GetEntityMinimapIcon(*saveState); icon && icon->IsValid()) {
		new (out) MinimapIcon(*icon);
		return true;
	}
	return false;
}

MOD_EXPORT bool L_EntitySaveState_GetMinimapIconOverride(EntitySaveState* saveState, MinimapIcon* out) {
	if (auto* ex = EntitySaveStateEx::GetEntity(*saveState); ex && ex->_minimapIconOverride.has_value() && ex->_minimapIconOverride->IsValid()) {
		new (out) MinimapIcon(ex->_minimapIconOverride.value());
		return true;
	}
	return false;
}

MOD_EXPORT bool L_EntitySaveState_SetMinimapIconOverride(EntitySaveState* saveState, const char* group, int priority, const char* anim, int frame, const char* modpath) {
	if (auto* ex = EntitySaveStateEx::GetEntity(*saveState)) {
		MinimapIcon icon(group, anim, frame, priority, REPENTOGON::GetModByPath(modpath));
		if (icon.IsValid()) {
			ex->_minimapIconOverride = std::move(icon);
			return true;
		}
	}
	return false;
}

MOD_EXPORT void L_EntitySaveState_ClearMinimapIconOverride(EntitySaveState* saveState) {
	if (auto* ex = EntitySaveStateEx::GetEntity(*saveState)) {
		ex->_minimapIconOverride = std::nullopt;
	}
}

MOD_EXPORT void L_EntitySaveState_HideMinimapIcon(EntitySaveState* saveState) {
	if (auto* ex = EntitySaveStateEx::GetEntity(*saveState)) {
		ex->_minimapIconOverride = MinimapIcon::CreateNullIcon();
	}
}
