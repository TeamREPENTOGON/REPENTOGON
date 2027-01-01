ffi.cdef[[
struct TemporaryEffect {
    private struct ItemConfigItem* Item;
    int Count;
    int Cooldown;
    padding char[0x4]; // Internally this is something Mars related but we haven't fully identified it.
};

typedef struct TemporaryEffect* TemporaryEffectPtr;
]]

local ffi = ffi
local ffichecks = ffichecks
local error = error

local TemporaryEffectMT
TemporaryEffectMT = {
    __type = "TemporaryEffect",
}

TemporaryEffectMT.__index = function(self, key)
    if key == "Item" then
        local result = ffi.getprivate(self, "Item") return result
    end
    return TemporaryEffectMT[key]
end

TemporaryEffectMT.__newindex = function(self, key, value)
    if key == "Item" then
        ffichecks.checkcdata(1, value, "ItemConfigItem", true)
        ffi.setprivate(self, "Item", value)
        return
    end
    error("cannot set '" .. tostring(key) .. "'")
end

local TemporaryEffectT = ffi.metatype("struct TemporaryEffect", TemporaryEffectMT)

TemporaryEffect = setmetatable({}, {
    __class = TemporaryEffectMT,
})
