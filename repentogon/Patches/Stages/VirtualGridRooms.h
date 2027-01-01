#pragma once

#include <stdint.h>
#include <string>
#include <vector>
#include <functional>
#include <map>

#include "IsaacRepentance.h"

using VirtualGridRoomsMap = std::map<int, RoomDescriptor, std::greater<int>>;

struct VirtualGridRoomSaveState {
    struct Room {
		std::string name;
		RoomDescriptor desc{};
		GameStateRoomConfig data{};
		std::optional<GameStateRoomConfig> overrideData = std::nullopt;
		bool persistent = false;
    };

    std::vector<Room> rooms;
};

namespace VirtualGridRooms {
	constexpr uint32_t SAVE_DATA_VERSION = 1;
	constexpr uint32_t MAX_NAME_SIZE = 1024;

	VirtualGridRoomsMap& GetVirtualRoomDescs();
    std::vector<VirtualGridRoomSaveState::Room>& GetVirtualRoomDescsFromGameState(GameState& state);

	int RegisterIndex(const std::string& name, const bool persistent);
	std::optional<int> GetIndex(const std::string& name);
	std::optional<std::string> GetName(const int idx);
	RoomDescriptor* InitRoom(const int idx, RoomConfig_Room* roomData, RNG* rng);
	RoomDescriptor* GetRoom(const int idx);
	bool IsPersistentRoom(const int idx);
    bool IsValidGridIdx(int idx);

	void ResetRoomList_KeepCustomOffGridRooms(bool resetLilPortalRoom);

    void WriteGameState(const std::string& fileName);
    void ReadGameState(const std::string& fileName);
    void DeleteGameState(const std::string& fileName);

	void ApplyPatches();
}  // namespace VirtualGridRooms