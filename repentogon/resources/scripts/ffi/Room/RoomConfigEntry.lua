ffi.cdef [[
    struct RoomConfigEntry {
        uint32_t Type : 0x0;
        uint16_t Variant : 0x4;
        uint16_t Subtype : 0x6;
        float Weight : 0x8;
    } : 0xc;

    struct RoomConfigEntries {
        private struct RoomConfigEntry* _begin;
        private uint32_t _size;
    };
]];


local ffi = ffi
local ffichecks = ffichecks

local RoomConfigEntriesMT; RoomConfigEntriesMT = { __type = "RoomConfigEntries" }

local function el_size(self)
    local result = ffi.getprivate(self, "_size") return result
end

RoomConfigEntriesMT.__len = function(self) return el_size(self) end

RoomConfigEntriesMT.__index = function(self, k)
    if k == "Size" then return el_size(self) end
    return RoomConfigEntriesMT[k]
end

function RoomConfigEntriesMT:Get(idx)
    idx = ffichecks.checkinteger(1, idx)
    if idx < 0 or idx >= el_size(self) then return nil end
    return ffi.ptradd(ffi.getprivate(self, "_begin"), idx)
end

ffi.metatype("struct RoomConfigEntries", RoomConfigEntriesMT)
RoomConfigEntries = setmetatable({}, { __class = RoomConfigEntriesMT })

------------------

local RoomConfigEntryMT
RoomConfigEntryMT = {
    __type = "RoomConfigEntry",
}

RoomConfigEntryMT.__index = RoomConfigEntryMT

local RoomConfigEntryT = ffi.metatype("struct RoomConfigEntry", RoomConfigEntryMT)

RoomConfigEntry = setmetatable({}, {
    __class = RoomConfigEntryMT,
})
