#pragma once

#include <string>

#include "document.h" // rapidjson
#include "writer.h" // rapidjson
#include "stringbuffer.h" // rapidjson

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
		if (_frame < 0 || !_anm2) {
			return false;
		}
		auto* anim = _anm2->GetAnimationData(_animation);
		return anim && anim->GetLength() > _frame;
	}

	static MinimapIcon CreateNullIcon() {
		return MinimapIcon("", "", -1, 0, nullptr);
	}

	static MinimapIcon RoomIcon(const std::string& animation, int frame = 0, ModEntry* mod = nullptr) {
		return MinimapIcon("", animation, frame, 0, mod);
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

MinimapIcon* GetRoomMinimapIcon(int type, int subtype, int stageid);
MinimapIcon* GetRoomMinimapIcon(RoomDescriptor* room);

void AddRoomMinimapIcon(int type, int subtype, int stageid, const MinimapIcon& icon);

void SerializeMinimapIcon(const MinimapIcon& icon, rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator);
std::optional<MinimapIcon> DeserializeMinimapIcon(const rapidjson::Value& node);

struct BelowMapIcon {
	// Must be aligned with the FFI definition in Minimap.lua
	ANM2* anm2 = nullptr;
	std::string anim;
	int frame = -1;
	bool isCurse = false;
	bool isVanilla = false;
	int priority = 0;

	int GetSortingBucket() const {
		if (priority < 0 && !isCurse) {
			// After (to the left of) curse icons (mods only)
			return 2;
		} else if (isCurse) {
			// Curse icons
			return 1;
		}
		// Before (to the right of) curse icons (vanilla+modded map icons)
		return 0;
	}

	bool operator<(const BelowMapIcon& other) const {
		int bucket = this->GetSortingBucket();
		int bucket_other = other.GetSortingBucket();
		// Bucket (Ascending), Priority (Descending), Modded before Vanilla, Filename+Animation (Ascending), Frame (Ascending)
		// Reminder that icons render from right to left, so the "first" / "highest priority" icon is the rightmost one visually.
		return std::tie(bucket, other.priority, this->isVanilla, this->anm2->_filename, this->anim, this->frame)
			< std::tie(bucket_other, this->priority, other.isVanilla, other.anm2->_filename, other.anim, other.frame);
	}
};

class ModdedBelowMapIconCollection {
public:
	inline void AddIcon(ModEntry* mod, int frame, int priority, bool overwrite = false) {
		if (mod && frame > -1) {
			std::pair<ModEntry*, int> key{ mod, frame };
			if (overwrite || !_data.count(key) || _data[key] < priority) {
				_data[key] = priority;
			}
		}
	}

	inline void Merge(const ModdedBelowMapIconCollection& other) {
		for (const auto& [key, priority] : other._data) {
			const auto& [mod, frame] = key;
			AddIcon(mod, frame, priority);
		}
	}

	inline bool HasIcon(ModEntry* mod, int frame) const {
		std::pair<ModEntry*, int> key{ mod, frame };
		return _data.count(key);
	}

	inline void RemoveIcon(ModEntry* mod, int frame) {
		std::pair<ModEntry*, int> key{ mod, frame };
		_data.erase(key);
	}

	void ExportIcons(std::vector<BelowMapIcon>& out);

	inline void Clear() {
		_data.clear();
	}

private:
	std::map<std::pair<ModEntry*, int>, int> _data;
};

ModdedBelowMapIconCollection& GetManualMapItemIcons();
std::vector<BelowMapIcon> CalculateCurrentMapItemIcons();

namespace MinimapPatches
{
    void ApplyPatches();
}
