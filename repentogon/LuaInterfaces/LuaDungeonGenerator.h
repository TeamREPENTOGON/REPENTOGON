#pragma once
#include "../Patches/Stages/LevelGen.h"

enum DungeonGenerationType {
	DEFAULT,
	BLUE_WOMB,
	BACKWARDS,
	HOME,
	RED_REDEMPTION,
	GREED,
};

struct DungeonGeneratorRoom {
	RoomConfig_Room* room;
	uint32_t col;
	uint32_t row;
	int doors;
	int stage;
	int type;
	int shape;
	int minVariant;
	int maxVariant;
	int minDifficulty;
	int maxDifficulty;
	int subtype;
	int mode;
	int list_index;
	bool explicit_doors = false;
	
	DungeonGeneratorRoom();

	DungeonGeneratorRoom(int list_index, uint32_t col, uint32_t row, int doors, RoomConfig_Room* room, bool explicit_doors = false);
	DungeonGeneratorRoom(int list_index, uint32_t col, uint32_t row, int doors, int stage, int type, int shape, int minVariant, int maxVariant, int minDifficulty, int maxDifficulty, int subtype, int mode, bool explicit_doors = false);

	RoomConfig_Room* GetRoomConfig(uint32_t seed, uint32_t required_doors, Level* level);
};

struct DungeonGenerator {
	DungeonGeneratorRoom rooms[169];
	DungeonGeneratorRoom off_grid_rooms[20];
	RNG* rng;
	Level* level;
	LevelGenerator level_generator;
	DungeonGenerationType generation_type;
	LevelGeneratorParams generator_params;

	bool reset_lil_portal = false;
	int final_boss_index = -1;
	int greed_gold_room_index = -1;

	DungeonGenerator(RNG* rng, Level* level, DungeonGenerationType generation_type, bool reset_lil_portal);
	DungeonGenerator() = delete;

	bool CanRoomBePlaced(XY& base_coords, int shape, int allowed_doors, bool allow_unconnected, bool explicit_doors = false);

	void BlockPositionsFromAllowedDoords(XY& base_coords, int shape, int allowed_doors);

	DungeonGeneratorRoom* TryPlaceRoom(XY& base_coords, int doors, RoomConfig_Room* room_config, bool explicit_doors = false);

	DungeonGeneratorRoom* TryPlaceRoom(XY& base_coords, int doors, int stage, int type, int shape, int minVariant, int maxVariant, int minDifficulty, int maxDifficulty, int subtype, int mode, bool explicit_doors = false);

	DungeonGeneratorRoom* PlaceRoom(XY& base_coords, int doors, RoomConfig_Room* room_config, bool explicit_doors = false);

	DungeonGeneratorRoom* PlaceRoom(XY& base_coords, int doors, int stage, int type, int shape, int minVariant, int maxVariant, int minDifficulty, int maxDifficulty, int subtype, int mode, bool explicit_doors = false);

	DungeonGeneratorRoom* PlaceOffGridRoom(int off_grid_index, RoomConfig_Room* room_config);

	DungeonGeneratorRoom* PlaceOffGridRoom(int off_grid_index, int stage, int type, int shape, int minVariant, int maxVariant, int minDifficulty, int maxDifficulty, int subtype, int mode);

	DungeonGeneratorRoom* TryPlaceDefaultStartingRoom(int explicit_doors);

	void InitializeDefaultOffGridRooms();

	void SetFinalBossRoom(DungeonGeneratorRoom* boss_room);

	void SetGreedGoldRoom(DungeonGeneratorRoom* gold_room);
	
	void SetGreedGoldRoom(int grid_index);

	void SanitizeRoomDoors();

	bool ValidateFloor();

	void CleanFloor(bool keep_custom_off_grid_rooms);

	bool PlaceRoomsInFloor();

	bool Generate();

	void Reset();

	void ResetLevelGenerator();
};
