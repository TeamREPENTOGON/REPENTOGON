ffi.cdef [[
    struct RoomConfigSpawn {
        int16_t X : 0x0;
        int16_t Y : 0x2;
        private struct RoomConfigEntry* Entries : 0x4;
        private uint8_t EntryCount : 0x8;
        float SumWeights : 0xC;
    } : 0x10;

    struct RoomConfigSpawns {
        private struct RoomConfigSpawn* _begin;
        private uint32_t _size;
    };

    struct RoomConfigEntry* L_RoomConfigSpawn_PickEntry(struct RoomConfigSpawn*, float);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks

local RoomConfigSpawnsMT; RoomConfigSpawnsMT = { __type = "RoomConfigSpawns" }

local function el_size(self)
    local result = ffi.getprivate(self, "_size") return result
end

RoomConfigSpawnsMT.__len = function(self) return el_size(self) end

RoomConfigSpawnsMT.__index = function(self, k)
    if k == "Size" then return el_size(self) end
    return RoomConfigSpawnsMT[k]
end

function RoomConfigSpawnsMT:Get(idx)
    idx = ffichecks.checkinteger(1, idx)
    if idx < 0 or idx >= el_size(self) then return nil end
    return ffi.ptradd(ffi.getprivate(self, "_begin"), idx)
end

ffi.metatype("struct RoomConfigSpawns", RoomConfigSpawnsMT)
RoomConfigSpawns = setmetatable({}, { __class = RoomConfigSpawnsMT })

local function wrapEntries(ptr, count)
    local e = ffi.new("struct RoomConfigEntries")
    ffi.setprivate(e, "_begin", ptr)
    ffi.setprivate(e, "_size", count)
    return e
end

------------------

local RoomConfigSpawnMT
RoomConfigSpawnMT = {
    __type = "RoomConfigSpawn",
    PickEntry = function(self, r)
        r = ffichecks.checknumber(1, r)
        local entry = repentogon.L_RoomConfigSpawn_PickEntry(self, r)
        if entry == nil then return nil end
        return entry
    end,
}

RoomConfigSpawnMT.__index = function(self, key)
    if key == "Entries" then
        return wrapEntries(ffi.getprivate(self, "Entries"), ffi.getprivate(self, "EntryCount"))
    end
    if key == "EntryCount" then
        local result = ffi.getprivate(self, "EntryCount") return result
    end
    return RoomConfigSpawnMT[key]
end

local RoomConfigSpawnT = ffi.metatype("struct RoomConfigSpawn", RoomConfigSpawnMT)

RoomConfigSpawn = setmetatable({}, {
    __class = RoomConfigSpawnMT,
})
