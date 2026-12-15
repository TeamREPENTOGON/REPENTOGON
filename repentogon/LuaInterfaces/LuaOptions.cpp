#include <algorithm>

#include "LuaCore.h"
#include "HookSystem.h"
#include "IsaacRepentance.h"

#include "../REPENTOGONOptions.h"

#ifdef min
#undef min
#endif

#ifdef max
#undef max
#endif

MOD_EXPORT OptionsConfig* L_Options_Get() {
	return g_Manager->GetOptions();
}

MOD_EXPORT const char* L_Options_GetLanguage() {
	return Manager::GetLanguage();
}

MOD_EXPORT void L_Options_SetFullscreen(bool value) {
	g_Manager->GetOptions()->SetFullScreen(value);
}

MOD_EXPORT void L_Options_SetVSync(bool value) {
	g_Manager->GetOptions()->SetVSync(value);
}

MOD_EXPORT void L_Options_SetMusicVolume(float value) {
	g_Manager->GetOptions()->SetMusicVolume(value);
}

MOD_EXPORT void L_Options_ClearSFXVolumeModifier() {
	g_Manager->_sfxManager.ClearVolumeModifier();
}

static bool* RepentogonOption(int index) {
	switch (index) {
	case 0: return &repentogonOptions.betterVoidGeneration;
	case 1: return &repentogonOptions.hushLaserSpeedFix;
	case 2: return &repentogonOptions.statHUDPlanetarium;
	case 3: return &repentogonOptions.quickRoomClear;
	case 4: return &repentogonOptions.preventModUpdates;

	//Vanilla Features Toggles
	case 5: return &repentogonOptions.vfAbyssRework;
	case 6: return &repentogonOptions.vfMegaBeanRework;
	case 7: return &repentogonOptions.vfLilPortalRework;
	case 8: return &repentogonOptions.vfTammysHeadQuickUse;
	case 9: return &repentogonOptions.vfLemonMishapPuddle;
	case 10: return &repentogonOptions.vfMilkRework;
	case 11: return &repentogonOptions.vfTaintedLazarusFlipCharge;
	case 12: return &repentogonOptions.vfPortableSlotSlotMachineReward;
	case 13: return &repentogonOptions.vfVoidCharge;
	case 14: return &repentogonOptions.vfEpiphoraSmoothTears;
	case 15: return &repentogonOptions.vfGodsFleshRework;
	case 16: return &repentogonOptions.vfHushyRadialShots;
	case 17: return &repentogonOptions.vfItHurtsBloodCreep;
	case 18: return &repentogonOptions.vfEvilCharmHazardImmunity;
	case 19: return &repentogonOptions.vfLingerBeanCloudRework;
	case 20: return &repentogonOptions.vfJupiterHeal;
	case 21: return &repentogonOptions.vfButterBeanRecharge;
	case 22: return &repentogonOptions.vfTheBeanRecharge;
	case 23: return &repentogonOptions.vfKidneyBeanRecharge;
	case 24: return &repentogonOptions.vfDeadBirdRoomPersistence;
	case 25: return &repentogonOptions.vfDataminerGlitchedReroll;
	case 26: return &repentogonOptions.vfMarkPactEvilItems;
	case 27: return &repentogonOptions.vfItemQualityChanges;
	case 28: return &repentogonOptions.vfItemTagChanges;
	case 29: return &repentogonOptions.vfDeliriousBossRework;
	case 30: return &repentogonOptions.vfMotherVoidPortal;
	case 31: return &repentogonOptions.vfCardReadingShopPortal;
	case 32: return &repentogonOptions.vfRestockMachineSingleRestock;
	case 33: return &repentogonOptions.vfEdensBlessingItemCap;
	case 34: return &repentogonOptions.vfBerkanoAbyssLocusts;
	case 35: return &repentogonOptions.vfCodWormHiding;
	case 36: return &repentogonOptions.vfKinetiOnScreen;
	case 37: return &repentogonOptions.vfBloodCultistOnScreen;
	case 38: return &repentogonOptions.vfMegaFattyRedPukeHeight;
	case 39: return &repentogonOptions.vfSirenCharmHeartIncubus;
	case 40: return &repentogonOptions.vfAmnesiaHorsePillUnidentify;
	case 41: return &repentogonOptions.vfSharpPlugBleedingHearts;
	case 42: return &repentogonOptions.vfWheelOfFortuneCraneGame;
	case 43: return &repentogonOptions.vfPunchingBagBlockShots;
	case 44: return &repentogonOptions.vfTaintedLostPoolNoHourglassShadows;
	case 45: return &repentogonOptions.vfMeatCleaverAngelKeyPiece;
	case 46: return &repentogonOptions.vfMarsDashRework;
	case 47: return &repentogonOptions.vfJarOfWispsRework;
	case 48: return &repentogonOptions.vfGlitchedCrownPauseCycle;
	case 49: return &repentogonOptions.vfStarOfBethlehemHallowedGroundBoost;
	case 50: return &repentogonOptions.vfBeanWispsExpire;
	case 51: return &repentogonOptions.vfEnemySpawnIndicators;
	case 52: return &repentogonOptions.vfGoldenKeyBombBeggarPayment;
	case 53: return &repentogonOptions.vfBossThematicDrops;
	case 54: return &repentogonOptions.vfLudovicoShotSpeed;
	case 55: return &repentogonOptions.vfGreedShopD20Rarity;
	case 56: return &repentogonOptions.vfProtectedStartingItems;
	case 57: return &repentogonOptions.vfClickerStartingItems;
	case 58: return &repentogonOptions.vfNewSoundEffects;
	}
	return nullptr;
}

MOD_EXPORT bool L_Options_GetRepentogonOption(int index) {
	bool* option = RepentogonOption(index);
	return option && *option;
}

MOD_EXPORT void L_Options_SetRepentogonOption(int index, bool value) {
	if (bool* option = RepentogonOption(index)) {
		*option = value;
	}
}
