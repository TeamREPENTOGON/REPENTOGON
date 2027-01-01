ffi.cdef [[
    struct GridEntitiesSaveStateVector {
        private struct GridEntityDesc* First;
        private struct GridEntityDesc* Last;
        private struct GridEntityDesc* End;
    };
    typedef struct GridEntitiesSaveStateVector* GridEntitiesSaveStateVectorPtr;
]]

local ffi = ffi
local ffichecks = ffichecks
local CheckSelf = ffichecks.checkself
local VectorPtr = ffi.typeof("struct GridEntitiesSaveStateVector*")

local function GetSize(self)
    CheckSelf(self, VectorPtr, "GridEntitiesSaveStateVector")
    return ffichecks.vectorsize(ffi.getprivate(self, "First"), ffi.getprivate(self, "Last"), ffi.sizeof("struct GridEntityDesc"))
end

local GridEntitiesSaveStateVectorMT
GridEntitiesSaveStateVectorMT = {
    __type = "GridEntitiesSaveStateVector",
    __len = function(self)
        return GetSize(self)
    end,
    Clear = function(self)
        local first = ffi.getprivate(CheckSelf(self, VectorPtr, "GridEntitiesSaveStateVector"), "First")
        for i = 0, GetSize(self) - 1 do
            ffi.getprivate(first, i).Type = 0
        end
    end,
    Get = function(self, index)
        index = ffichecks.checkinteger(1, index)
        if index < 0 or index >= GetSize(self) then
            ffichecks.argerror(1, string.format("invalid index for Get(): %d", index))
        end
        return ffi.ptradd(ffi.getprivate(self, "First"), index)
    end,
    GetByType = function(self, type)
        type = ffichecks.checkinteger(1, type)

        local result = {}
        local first = ffi.getprivate(CheckSelf(self, VectorPtr, "GridEntitiesSaveStateVector"), "First")
        for i = 0, GetSize(self) - 1 do
            if ffi.getprivate(first, i).Type == type then
                result[#result + 1] = ffi.ptradd(first, i)
            end
        end
        return result
    end,
}

GridEntitiesSaveStateVectorMT.__index = GridEntitiesSaveStateVectorMT

ffi.metatype("struct GridEntitiesSaveStateVector", GridEntitiesSaveStateVectorMT)

GridEntitiesSaveStateVector = setmetatable({}, {
    __class = GridEntitiesSaveStateVectorMT,
})
