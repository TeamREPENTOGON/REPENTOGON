ffi.cdef[[
struct QueueItemData {
    private struct ItemConfigItem* Item;
    int Charge;
    private unsigned int _flags;
    padding char[0x4];
};

typedef struct QueueItemData* QueueItemDataPtr;
]]

local TOUCHED_FLAG = 0x1

local ffi = ffi
local ffichecks = ffichecks

local QueueItemDataMT
QueueItemDataMT = {
    __type = "QueueItemData",
}

QueueItemDataMT.__index = function(self, key)
    if key == "Touched" then
        return ffi.getprivate(self, "_flags") & TOUCHED_FLAG ~= 0
    end
    if key == "Item" then
        local result = ffi.getprivate(self, "Item") return result
    end

    return QueueItemDataMT[key]
end

QueueItemDataMT.__newindex = function(self, key, value)
    if key == "Item" then
        ffichecks.checkcdata(1, value, "ItemConfigItem", true)
        ffi.setprivate(self, "Item", value)
        return
    end

    if key == "Touched" then
        local currentFlag = ffi.getprivate(self, "_flags")

        if value == true then
            ffi.setprivate(self, "_flags", currentFlag | TOUCHED_FLAG)
        else
            ffi.setprivate(self, "_flags", currentFlag & ~TOUCHED_FLAG)
        end

        return
    end

    return QueueItemDataMT[key]
end

local QueueItemDataT = ffi.metatype("struct QueueItemData", QueueItemDataMT)

QueueItemData = setmetatable({}, { __class = QueueItemDataMT })
