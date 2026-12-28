
#include <stdio.h>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <memory>

#include <cstring>

#include "XMLData.h"
#include "StagesStuff.h"

#include "SigScan.h"
#include "IsaacRepentance.h"
#include "HookSystem.h"
#include "mologie_detours.h"
#include "rapidxml.hpp"
#include "rapidxml_print.hpp"

#include "../ImGuiFeatures/LogViewer.h"
#include <lua.hpp>
#include "LuaCore.h"
#include <filesystem>
#include <regex>
#include "Stages/StageManager.h"

// Legacy Pre-StageManager stages.xml hijackies

int bckmstage = -1;
int bckmmusic = -1;

int bckbstage = -1;
int bckbbackdrop = -1;

int bcknstage = -1;
string bcknname;
HOOK_METHOD(Level, Init, (bool unk)-> void) {
	if (bckmmusic > -1) {
		g_Game->_roomConfig._stages[bckmstage]._musicId = bckmmusic;
		bckmstage = -1;
		bckmmusic = -1;
	}
	if (bckbbackdrop > -1) {
		g_Game->_roomConfig._stages[bckbstage]._backdrop = bckbbackdrop;
		bckbstage = -1;
		bckbbackdrop = -1;
	}
	if (bcknstage > -1) {
		g_Game->_roomConfig._stages[bcknstage]._displayName = bcknname;
		bcknstage = -1;
	}
	super(unk);
}

void SetCurrentFloorMusic(int etype) {
	int currstageid = RoomConfig::GetStageID(g_Game->_stage, g_Game->_stageType, -1);
	if (bckmmusic == -1) {
		bckmstage = currstageid;
		bckmmusic = g_Game->_roomConfig._stages[currstageid]._musicId;
	}
	if (g_Manager->_musicmanager._currentId == g_Game->_roomConfig._stages[currstageid]._musicId) {
		g_Manager->_musicmanager.Play(etype, 0.1f);
		g_Manager->_musicmanager.UpdateVolume();
	}
	g_Game->_roomConfig._stages[currstageid]._musicId = etype;
}

void SetCurrentFloorBackdrop(int etype) {
	int currstageid = RoomConfig::GetStageID(g_Game->_stage, g_Game->_stageType, -1);
	if (bckbbackdrop == -1) {
		bckbstage = currstageid;
		bckbbackdrop = g_Game->_roomConfig._stages[currstageid]._backdrop;
	}
	Backdrop* bck = g_Game->_room->GetBackdrop();
	if (bck->backdropId == g_Game->_roomConfig._stages[currstageid]._backdrop) {
		bck->Init(etype, true);
	}
	g_Game->_roomConfig._stages[currstageid]._backdrop = etype;
}

void SetCurrentFloorName(string etype) {
	int currstageid = RoomConfig::GetStageID(g_Game->_stage, g_Game->_stageType, -1);
	if (bcknstage == -1) {
		bcknstage = currstageid;
		bcknname = g_Game->_roomConfig._stages[currstageid]._displayName;
	}
	g_Game->_roomConfig._stages[currstageid]._displayName = etype;
}

const char* suffixes[35] = {
	"_basement",
	"_cellar",
	"_burningbasement",
	"_caves",
	"_catacombs",
	"_downpour", // rip
	"_depths",
	"_necropolis",
	"_dankdepths",
	"_womb",
	"_utero",
	"_scarredwomb",
	"_bluewomb",
	"_sheol",
	"_cathedral",
	"_darkroom",
	"_chest",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"", // void doesn't work, local stage ids are used
	"_downpour",
	"_dross",
	"_mines",
	"_ashpit",
	"_mausoleum",
	"_gehenna",
	"_corpse",
	"", // there will never be a mortis
	"_home"
};

// helper for asm patch
HOOK_METHOD(RoomConfig, LoadStageBinary, (unsigned int Stage, unsigned int Mode) -> void) {
	super(Stage, Mode);

	if (Stage != 0 && Stage < 36) {
		this->_stages[Stage]._suffix = suffixes[Stage-1];
	}
}

MOD_EXPORT void L_Isaac_SetCurrentFloorMusic(int musicId)
{
	SetCurrentFloorMusic(musicId);
}

MOD_EXPORT void L_Isaac_SetCurrentFloorBackdrop(int backdropId)
{
	SetCurrentFloorBackdrop(backdropId);
}

MOD_EXPORT void L_Isaac_SetCurrentFloorName(const char* floorName)
{
	SetCurrentFloorName(floorName);
}

