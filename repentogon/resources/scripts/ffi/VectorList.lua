ffi.cdef[[
struct VectorList {
    private struct Vector* _first;
    private struct Vector* _last;
    private struct Vector* _end;
};
typedef struct VectorList* VectorListPtr;
]]

local ffi = ffi
local ffichecks = ffichecks
local CheckSelf = ffichecks.checkself
local VectorListPtr = ffi.typeof("struct VectorList*")

local VectorListMT; VectorListMT = { __type = "VectorList" }

local function el_size(self)
    CheckSelf(self, VectorListPtr, "VectorList")
    return ffichecks.vectorsize(ffi.getprivate(self, "_first"), ffi.getprivate(self, "_last"), ffi.sizeof("struct Vector"))
end

VectorListMT.__len = function(self) return el_size(self) end

function VectorListMT:Get(idx)
    idx = ffichecks.checkinteger(1, idx)
    if idx < 0 or idx >= el_size(self) then
        ffichecks.argerror(1, "invalid vector subscript")
    end
    local result = ffi.ptradd(ffi.getprivate(self, "_first"), idx) return result
end

VectorListMT.__index = function(self, key)
    if key == "Size" then
        return el_size(self)
    end
    return VectorListMT[key]
end

ffi.metatype("struct VectorList", VectorListMT)
VectorList = setmetatable({}, { __class = VectorListMT })
