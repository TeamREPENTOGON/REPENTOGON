#pragma once

#include <optional>
#include <memory>

#include "IsaacRepentance.h"
#include "ItemSpoofSystem.h"
#include "MinimapPatches.h"

// Attributes shared by all entities.
class EntityPlus {
  public:
	virtual ~EntityPlus() {}

	std::optional<bool> isFlyingOverride = std::nullopt;
	std::optional<uint32_t> waterClipInfoFlagsOverride = std::nullopt;
	std::optional<MinimapIcon> minimapIconOverride = std::nullopt;
};

// Attributes for EntityPlayer.
class EntityPlayerPlus : public EntityPlus {
  public:
	ItemSpoofSystem::PlayerItemSpoofs itemSpoofs;
	std::set<std::string> customCacheTags;
	std::unordered_map<std::string, double> customCacheResults;
	bool customCacheRequiresEvaluateItemsCall = false;
	int previousHealthType = -1;
	bool evaluatingHealthType = false;
	bool disableHealthTypeModification = false;
	bool camoOverride = false;
	int previousControllerIndex = -1;
	int restoreTwinID = -1;
	std::unordered_map<int, int> lastActiveSlot;
	std::optional<int> curseMistSavedRedHearts = std::nullopt;
	struct BumboProgress {
		int coins;
		int hearts;
		int keys;
		int state;
		int roomClearCount;
		float health;
		RNG dropRNG;
	};
	std::vector<BumboProgress> curseMistSavedBumbos;
	struct LocustProgress {
		unsigned int subtype;
		int configIndex;
		uint8_t hunger;
	};
	std::vector<LocustProgress> curseMistSavedLocusts;
};

// Attributes for EntityFamiliar.
class EntityFamiliarPlus : public EntityPlus {
public:
	std::optional<float> cachedMultiplier = std::nullopt;
	uintptr_t cachedMultiplierPlayer = 0;
};

// Attributes for EntityTear
class EntityTearPlus : public EntityPlus {
  public:
	std::optional<uint32_t> initSound = std::nullopt;
};

// Attributes for EntityPickup
class EntityPickupPlus : public EntityPlus {
public:
	std::optional<bool> canRerollOverride = std::nullopt;
    
    static std::optional<uint32_t> GetCustomPickupSound(const Entity_Pickup& pickup);
};

// Attributes for EntityLaser.
class EntityLaserPlus : public EntityPlus {
  public:
	bool recalculateSamplesNextUpdate = false;
	std::optional<uint32_t> initSound = std::nullopt;
};

// Attributes for EntityKnife.
class EntityKnifePlus : public EntityPlus {
  public:
	EntityPtr hitboxSource;
};

// Attributes for EntityEffect.
class EntityEffectPlus : public EntityPlus {
  public:
	uint32_t greedChampionSeed = 0;
};

// Returns a ptr to the base EntityPlus class held by the entity.
// In theory should typically not be nullptr as it, or a child class, is initialized on entity Init.
EntityPlus* GetEntityPlus(Entity* entity);

// Gets the corresponding EntityPlus subclass for each Entity subclass.
// Will return nullptr if somehow called for the wrong entity type, or if the entity is not properly initialized.
EntityPlayerPlus* GetEntityPlayerPlus(Entity_Player* player);
EntityFamiliarPlus* GetEntityFamiliarPlus(Entity_Familiar* familiar);
EntityTearPlus* GetEntityTearPlus(Entity_Tear* tear);
EntityPickupPlus* GetEntityPickupPlus(Entity_Pickup* pickup);
EntityLaserPlus* GetEntityLaserPlus(Entity_Laser* laser);
EntityKnifePlus* GetEntityKnifePlus(Entity_Knife* knife);
EntityEffectPlus* GetEntityEffectPlus(Entity_Effect* effect);

void ASMPatchesForEntityPlus();