#pragma once
#include "IsaacRepentance.h"
#include "ImGuiFeatures/LogViewer.h"
#include "MiscFunctions.h"

#define MINI_CASE_SENSITIVE
#include "ini.h"

#include <filesystem>

inline int defstoi(const std::string& str, int def) {
	try {
		return std::stoi(str);
	}
	catch (...) {
	}

	return def;
}

// be careful with this: don't block any feature for wine users.
inline bool isRunningInWine() {
	static const char* (CDECL * pwine_get_version)(void);
	HMODULE hntdll = GetModuleHandle("ntdll.dll");
	if (!hntdll)
		return 1;
	pwine_get_version = (decltype(pwine_get_version))GetProcAddress(hntdll, "wine_get_version");
	if (pwine_get_version)
		return 1;
	return 0;
}


struct REPENTOGONOptions {
	void Init() {
		optionsPath = std::string(REPENTOGON::GetRepentogonDataPath());
		optionsPath.append("options.ini");

		mINI::INIFile iniFile(optionsPath);

		if (!std::filesystem::exists(optionsPath)) {
			ZHL::Log("INI doesn't exist, creating\n");
			
			ini["OptionsSyncing"]["SyncVanillaOptions"] = "1";
			ini["OptionsSyncing"]["SyncModsEnabled"] = "1";
			ini["VanillaTweaks"]["BetterVoidGeneration"] = "0";
			ini["VanillaTweaks"]["HushLaserSpeedFix"] = "1";
			ini["VanillaTweaks"]["QuickRoomClear"] = "0";
			ini["VanillaTweaks"]["StatHUDPlanetarium"] = "1";
			ini["VanillaTweaks"]["GreedWaveTimerParity"] = "1";
			ini["VanillaTweaks"]["SkipIntro"] = "0";
			ini["VanillaTweaks"]["PreventModUpdates"] = "0";
			ini["VanillaTweaks"]["FastLasers"] = "0";
			ini["VanillaTweaks"]["InterpolV2"] = "0";
			ini["VanillaTweaks"]["MarsDoubleTapWindow"] = "10";
			ini["VanillaTweaks"]["ConsoleAutofillLimit"] = "10";
			ini["VanillaTweaks"]["ConsoleKeyMode"] = "0";	
			ini["VanillaTweaks"]["ConsoleKeyVK"] = "192";		// VK_OEM_3
			ini["VanillaTweaks"]["ConsoleKeyScancode"] = "41";	// the backtick
			ini["VanillaTweaks"]["EcoMode"] = "0";
			ini["VanillaTweaks"]["DisableExitPrompt"] = "0";
			ini["VanillaTweaks"]["BlockUnknownDevices"] = "0";
			ini["VanillaTweaks"]["SFXPreloadSkip"] = "0";
#define VF(NAME, VERSION, TRANSLATE, MARK) ini["VanillaFeatures"][#NAME] = "1";
#include "ImGuiFeatures/Localization/en_us.inl"
#undef VF
#undef I
#undef V
			ini["internal"]["DidModReset"] = "0";
			ini["internal"]["EnableUnifont"] = "1";
			ini["internal"]["UnifontRenderMode"] = "0";
			ini["internal"]["LastSaveFile"] = "0";
			ini["internal"]["FileMap"] = "1";
			ini["internal"]["ImGuiScale"] = "0";
			ini["internal"]["SkipArchiveChecks"] = "0";
			ini["internal"]["RenderDebugFindInRadius"] = "0";
			ini["internal"]["DidInputConfigsImport"] = "0";
			iniFile.generate(ini, true);
		}

		iniFile.read(ini);

		syncVanillaOptions = defstoi(ini["OptionsSyncing"]["SyncVanillaOptions"], 1);
		syncModsEnabled = defstoi(ini["OptionsSyncing"]["SyncModsEnabled"], 1);
		betterVoidGeneration = defstoi(ini["VanillaTweaks"]["BetterVoidGeneration"],0);
		hushLaserSpeedFix = defstoi(ini["VanillaTweaks"]["HushLaserSpeedFix"],1);
		quickRoomClear = defstoi(ini["VanillaTweaks"]["QuickRoomClear"], 0);
		consoleAutofillLimit = defstoi(ini["VanillaTweaks"]["ConsoleAutofillLimit"], 10);
		statHUDPlanetarium = defstoi(ini["VanillaTweaks"]["StatHUDPlanetarium"], 1);
		greedWaveTimerParity = defstoi(ini["VanillaTweaks"]["GreedWaveTimerParity"], 1);
		skipIntro = defstoi(ini["VanillaTweaks"]["SkipIntro"], 0);
		preventModUpdates = defstoi(ini["VanillaTweaks"]["PreventModUpdates"], 0);
//		fastLasers = defstoi(ini["VanillaTweaks"]["FastLasers"], 0);
		fastLasers = 0;
		ecoMode = defstoi(ini["VanillaTweaks"]["EcoMode"], 0);
		interpolV2 = defstoi(ini["VanillaTweaks"]["InterpolV2"], 0);
		marsDoubleTapWindow = std::max(std::min(defstoi(ini["VanillaTweaks"]["MarsDoubleTapWindow"], 10), 20), 2);
		disableExitPrompt = defstoi(ini["VanillaTweaks"]["DisableExitPrompt"], 0);
//		enableUnifont = defstoi(ini["internal"]["EnableUnifont"], 1);
//		unifontRenderMode = defstoi(ini["internal"]["UnifontRenderMode"], 0);
		lastSaveFile = defstoi(ini["internal"]["LastSaveFile"], 0);
		fileMap = defstoi(ini["internal"]["FileMap"], 1);
		imGuiScale = defstoi(ini["internal"]["ImGuiScale"], 0);
		renderDebugFindInRadius = defstoi(ini["internal"]["RenderDebugFindInRadius"], 0);
		skipArchiveChecks = defstoi(ini["internal"]["SkipArchiveChecks"], 0);
		didInputConfigsImport = defstoi(ini["internal"]["DidInputConfigsImport"], 0);

		int defaultFontSize = 8;
		switch (defstoi(ini["internal"]["UnifontRenderMode"], -1))
		{
		case 0: defaultFontSize = 13; break;
		case 1: defaultFontSize = 16; break;
		case 2: defaultFontSize = 14; break;
		case 3: defaultFontSize = 8; break;
		case 4: defaultFontSize = 8; break;
		default: break;
		}
		fontSize = defstoi(ini["internal"]["FontSize"], defaultFontSize);
		fontSelectedPredefined = 0; // defstoi(ini["internal"]["FontSelectedPredefined"], 0); // don't touch config file until we do support alternative font.
		fontRenderStyle = defstoi(ini["internal"]["FontRenderStyle"], 0);
		enableImGuiMultiView = defstoi(ini["internal"]["EnableImGuiMultiView"], 0);
		enableDocking = defstoi(ini["internal"]["EnableDocking"], 1);

		consoleKeyMode = defstoi(ini["VanillaTweaks"]["ConsoleKeyMode"],0);
		consoleKeyVK = defstoi(ini["VanillaTweaks"]["ConsoleKeyVK"], 192);
		consoleKeyScancode = defstoi(ini["VanillaTweaks"]["ConsoleKeyScancode"], 41);
		blockUnknownDevices = defstoi(ini["VanillaTweaks"]["BlockUnknownDevices"], 0);
		sfxPreloadSkip = defstoi(ini["VanillaTweaks"]["SFXPreloadSkip"], 0);

#define VF(NAME, VERSION, TRANSLATE, MARK) vf##NAME = defstoi(ini["VanillaFeatures"][#NAME], 1);
#include "ImGuiFeatures/Localization/en_us.inl"
#undef VF
#undef I
#undef V

		ZHL::Log("Loaded REPENTOGON INI\n");
	}

	bool GetBool(const char* category, const char* field) {
		mINI::INIFile iniFile(optionsPath);
		return ini[category][field] == "1" ? true : false;
	}

	bool Write(const char* category, const char* field, const char* value) {
		mINI::INIFile iniFile(optionsPath);
		ini[category][field] = value;
		return iniFile.write(ini);
	}

	bool Write(const char* category, const char* field, bool value) {
		mINI::INIFile iniFile(optionsPath);
		ini[category][field] = value? "1" : "0";
		return iniFile.write(ini);
	}

	bool Write(const char* category, const char* field, int value) {
		mINI::INIFile iniFile(optionsPath);
		char buff[128];
		sprintf_s(buff, "%d", value);
		ini[category][field] = buff;
		return iniFile.write(ini);
	}

	void Save() {
		Write("OptionsSyncing", "SyncVanillaOptions", syncVanillaOptions);
		Write("OptionsSyncing", "SyncModsEnabled", syncModsEnabled);
		Write("VanillaTweaks", "BetterVoidGeneration", betterVoidGeneration);
		Write("VanillaTweaks", "HushLaserSpeedFix",    hushLaserSpeedFix);
		Write("VanillaTweaks", "QuickRoomClear",	   quickRoomClear);
		Write("VanillaTweaks", "PreventModUpdates",	   preventModUpdates);
		Write("VanillaTweaks", "StatHUDPlanetarium",   statHUDPlanetarium);
		Write("VanillaTweaks", "GreedWaveTimerParity", greedWaveTimerParity);
		Write("VanillaTweaks", "SkipIntro", skipIntro);
//		Write("VanillaTweaks", "FastLasers", fastLasers);
		Write("VanillaTweaks", "InterpolV2", interpolV2);
		Write("VanillaTweaks", "MarsDoubleTapWindow", marsDoubleTapWindow);
		Write("VanillaTweaks", "ConsoleAutofillLimit", consoleAutofillLimit);
		Write("VanillaTweaks", "ConsoleKeyMode", consoleKeyMode);
		Write("VanillaTweaks", "ConsoleKeyVK", consoleKeyVK);
		Write("VanillaTweaks", "ConsoleKeyScancode", consoleKeyScancode);
		Write("VanillaTweaks", "EcoMode", ecoMode);
		Write("VanillaTweaks", "DisableExitPrompt", disableExitPrompt);
		Write("VanillaTweaks", "BlockUnknownDevices", blockUnknownDevices);
		Write("VanillaTweaks", "SFXPreloadSkip", sfxPreloadSkip);
//		Write("internal",	   "EnableUnifont",		   enableUnifont);
//		Write("internal",	   "UnifontRenderMode",	   unifontRenderMode);
		Write("internal", "LastSaveFile", lastSaveFile);
		Write("internal", "FileMap", fileMap);
		Write("internal", "ImGuiScale", imGuiScale);
		Write("internal", "RenderDebugFindInRadius", renderDebugFindInRadius);
		Write("internal", "SkipArchiveChecks", skipArchiveChecks);
		Write("internal", "DidInputConfigsImport", didInputConfigsImport);
		Write("internal", "FontSize", fontSize);
		// Write("internal", "FontSelectedPredefined", fontSelectedPredefined); // this is never released to users
		Write("internal", "FontRenderStyle", fontRenderStyle);
		Write("internal", "EnableImGuiMultiView", enableImGuiMultiView);
		Write("internal", "EnableDocking", enableDocking);

#define VF(NAME, VERSION, TRANSLATE, MARK) Write("VanillaFeatures", #NAME, vf##NAME);
#include "ImGuiFeatures/Localization/en_us.inl"
#undef VF
#undef I
#undef V
	}

	mINI::INIStructure ini;
	bool syncVanillaOptions;
	bool syncModsEnabled;
	bool betterVoidGeneration;
	bool hushLaserSpeedFix;
	bool quickRoomClear;
	bool preventModUpdates;
	int sfxPreloadSkip;
	//bool enableUnifont;
	int fontSize;
	int fontSelectedPredefined;
	bool statHUDPlanetarium;
	bool greedWaveTimerParity;
	//int unifontRenderMode;
	bool fastLasers;
	int lastSaveFile;
	bool skipIntro;
	bool interpolV2;
	int marsDoubleTapWindow;
	bool fileMap;
	int imGuiScale;
	int consoleAutofillLimit;
	std::string optionsPath;
	bool renderDebugFindInRadius;
	bool ecoMode;
	bool disableExitPrompt;
	bool skipArchiveChecks;
	bool didInputConfigsImport;

	bool enableImGuiMultiView;
	int fontRenderStyle;
	bool enableDocking;

	int consoleKeyMode;	// 0 is virtualkey (default), 1 is scancode (layout-independent)
	int consoleKeyVK;
	int consoleKeyScancode;
	bool blockUnknownDevices;

#define VF(NAME, VERSION, TRANSLATE, MARK) bool vf##NAME = true;
#include "ImGuiFeatures/Localization/en_us.inl"
#undef VF
#undef I
#undef V
};

extern REPENTOGONOptions repentogonOptions;
