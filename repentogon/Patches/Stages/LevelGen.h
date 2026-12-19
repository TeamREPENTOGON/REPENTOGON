#pragma once

#include <vector>

#include "IsaacRepentance.h"

struct LevelGeneratorParams {
	LevelGeneratorParams(int numLoops, int numDeadEnds, bool isCustomGen);
	LevelGeneratorParams() = delete;

	void RunCallback(RNG& rng);

	struct ExtraSpecialRoom {
		RoomConfig_Room* data = nullptr;
		int failures = 0;
		bool failed = false;

		ExtraSpecialRoom(RoomConfig_Room* room) : data(room) {};
	};

	int numLoops;
	int numDeadEnds;
	bool allowTreasureRooms;
	bool allowShops;
	bool allowGeneralSpecialRooms;
	bool allowBedrooms;
	std::vector<ExtraSpecialRoom> highPriorityExtraSpecialRooms;
	std::vector<ExtraSpecialRoom> mediumPriorityExtraSpecialRooms;
	std::vector<ExtraSpecialRoom> lowPriorityExtraSpecialRooms;
	std::set<int> roomFilter;
	bool isCustomGeneration;
	bool ranCallback;
};

void ApplyLevelGenPatches();
