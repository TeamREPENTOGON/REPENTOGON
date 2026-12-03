#pragma once

#include "IsaacRepentance.h"

#include <string>

extern std::bitset<500> CallbackState;

namespace CustomCallbacks
{
    namespace detail
    {
        void ApplyPatches();
    }

    void TriggerInnateCollectibleRemoved(Entity_Player& player, int collectibleID);
    void TriggerInnateTrinketsAdded(Entity_Player& player, unsigned int trinketID, int num);
    void TriggerInnateTrinketsRemoved(Entity_Player& player, unsigned int trinketID, int num);
    void TriggerCollectibleAdded(Entity_Player& player, int collectibleID, bool firsttime, bool wispOrInnate);
    void TriggerInnateItemAddedCallback(Entity_Player& player, int id, bool isTrinket, const std::string& key, int amount, int duration);
    void TriggerInnateItemRemovedCallback(Entity_Player& player, int id, bool isTrinket, const std::string& key, int amount, bool expiredDuration);

	LootList GetNpcLootList(Entity_NPC& npc, bool shouldAdvance);

    void PRE_ROOM_COLLISION_PASS();

    void PRE_GAME_STATE_SAVE();
    void POST_GAME_STATE_SAVE();
    void PRE_GAME_STATE_RESTORE();
    void POST_GAME_STATE_RESTORE();

    void PRE_GLOWING_HOURGLASS_SAVE(size_t hourglassSlot);
    void POST_GLOWING_HOURGLASS_SAVE(size_t hourglassSlot);
    void PRE_GLOWING_HOURGLASS_LOAD(size_t hourglassSlot);
    void POST_GLOWING_HOURGLASS_LOAD(size_t hourglassSlot);

    bool SHOULD_SAVE_ENTITY(Entity& entity, bool shouldSave, bool isRoomClear);

    std::optional<int> GET_BOSS_MUSIC(int bossId, bool isClear);
}