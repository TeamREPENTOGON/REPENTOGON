#pragma once

#include <string>

#include "IsaacRepentance.h"

class MinimapIcon {
public:
	MinimapIcon() = delete;
	MinimapIcon(const std::string& group, const std::string& animation, int frame, int priority, ModEntry* mod = nullptr);

	inline const std::string& GetGroup() const { return _group; }
	inline const std::string& GetAnimation() const { return _animation; }
	inline int GetFrame() const { return _frame; }
	inline int GetPriority() const { return _priority; }
	inline ANM2* GetSprite() const { return _anm2; }
	inline const std::string& GetModID() const { return _modid; }

	inline bool IsValid() const {
		return _frame >= 0 && _anm2 && _anm2->GetAnimationByName(_animation).has_value();
	}

	static MinimapIcon CreateNullIcon() {
		return MinimapIcon("", "", -1, 0, nullptr);
	}

	void Render(Vector pos);

private:
	// Must be aligned with the FFI MinimapIcon.lua
	std::string _group;
	std::string _animation;
	int _frame = -1;
	int _priority = 0;
	ANM2* _anm2 = nullptr;
	std::string _modid;
};

MinimapIcon* GetEntityMinimapIcon(int id, int variant, int subtype);
MinimapIcon* GetEntityMinimapIcon(EntitySaveState& entity);
MinimapIcon* GetEntityMinimapIcon(Entity& entity);

void AddEntityMinimapIcon(int id, int variant, int subtype, const MinimapIcon& icon);

namespace MinimapPatches
{
    void ApplyPatches();
}
