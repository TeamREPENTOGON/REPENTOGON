#pragma once

#include <optional>

#include "document.h" // rapidjson
#include "writer.h" // rapidjson
#include "stringbuffer.h" // rapidjson

#include "IsaacRepentance.h"
#include "../Patches/MinimapPatches.h"

namespace ExtraGameState {

struct RoomDescriptorEx {
	std::optional<MinimapIcon> _minimapIconOverride = std::nullopt;

	void Serialize(rapidjson::Value& node, rapidjson::Document::AllocatorType& allocator) const;
	void Deserialize(const rapidjson::Value& node);
};

RoomDescriptorEx* GetRoomData(int listIndex, bool init);
RoomDescriptorEx* GetRoomData(RoomDescriptor* room, bool init);

void WriteGameState(const std::string& fileName, const int slot);
void ReadGameState(const std::string& fileName, const int slot);
void DeleteGameState(const std::string& fileName);

}  // namespace ExtraGameState
