#include "BossManager.h"
#include "../Patches/Stages/StageManager.h"

void BossManager::detail::PostLoadStages()
{
    auto& customPools = BossManager::m_data.customBossPools;

    size_t numCustomStages = StageManager::GetNumStages() - NUM_STB;
    customPools.clear();
    customPools.resize(numCustomStages);
    for (size_t i = 0; i < customPools.size(); i++)
    {
        auto& pool = customPools[i];
        pool._name = StageManager::GetStage(i + NUM_STB)->GetName();
    }
}