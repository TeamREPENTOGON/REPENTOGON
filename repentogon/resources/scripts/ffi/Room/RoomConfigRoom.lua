ffi.cdef [[
    struct RoomConfigRoom {
        const int32_t StageID : 0x0;
        const int32_t Mode : 0x4;
        const int32_t Type : 0x8;
        const uint32_t Variant : 0xC;
        const int32_t Subtype : 0x10;
        private struct StdString NameString : 0x14;
        const int32_t Difficulty : 0x2C;
        const float InitialWeight : 0x30;
        const float Weight : 0x34;
        const uint32_t Doors : 0x38;
        private struct RoomConfigSpawn* Spawns : 0x40;
        const uint16_t SpawnCount : 0x44;
        const int8_t Width : 0x46;
        const int8_t Height : 0x47;
        const int32_t Shape : 0x48;
        const uint32_t OriginalVariant : 0x58;
    } : 0x5C;

    typedef struct RoomConfigRoom* RoomConfigRoomPtr;

]];

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks

local RoomConfigRoomMT
RoomConfigRoomMT = {
    __type = "RoomConfigRoom",
}

local function wrapSpawns(ptr, count)
    local s = ffi.new("struct RoomConfigSpawns")
    ffi.setprivate(s, "_begin", ptr)
    ffi.setprivate(s, "_size", count)
    return s
end

RoomConfigRoomMT.__index = function(self, key)
    if key == "Name" then
        return ffichecks.stdstring(ffi.getprivate(self, "NameString"))
    elseif key == "Spawns" then
        return wrapSpawns(ffi.getprivate(self, "Spawns"), self.SpawnCount)
    end
    return RoomConfigRoomMT[key]
end


local RoomConfigRoomT = ffi.metatype("struct RoomConfigRoom", RoomConfigRoomMT)

RoomConfigRoom = setmetatable({}, {
    __class = RoomConfigRoomMT,
})
