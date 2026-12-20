#include "IsaacRepentance.h"

#include "../Patches/Stages/LevelGen.h"

MOD_EXPORT void L_LevelGeneratorParams_AddHighPriorityExtraSpecialRoom(LevelGeneratorParams* params, RoomConfig_Room* room) {
	params->highPriorityExtraSpecialRooms.push_back(room);
}

MOD_EXPORT void L_LevelGeneratorParams_AddMediumPriorityExtraSpecialRoom(LevelGeneratorParams* params, RoomConfig_Room* room) {
	params->mediumPriorityExtraSpecialRooms.push_back(room);
}

MOD_EXPORT void L_LevelGeneratorParams_AddLowPriorityExtraSpecialRoom(LevelGeneratorParams* params, RoomConfig_Room* room) {
	params->lowPriorityExtraSpecialRooms.push_back(room);
}

MOD_EXPORT void L_LevelGeneratorParams_BlockRoomType(LevelGeneratorParams* params, int roomType) {
	params->roomFilter.insert(roomType);
}

MOD_EXPORT bool L_LevelGeneratorParams_IsRoomTypeBlocked(LevelGeneratorParams* params, int roomType) {
	return params->roomFilter.count(roomType) > 0 || g_Game->GetChallengeParams()->_roomset.count(roomType) > 0;
}
