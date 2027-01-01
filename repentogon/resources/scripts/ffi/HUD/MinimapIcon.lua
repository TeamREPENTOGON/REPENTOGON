ffi.cdef[[
    struct MinimapIcon {
        private struct StdString GroupString;
        private struct StdString AnimationString;
        private int Frame;
        private int Priority;
        private struct Sprite* Anm2;
        private struct StdString ModIdString;
    };
    typedef struct MinimapIcon* MinimapIconPtr;

    void L_MinimapIcon_Delete(struct MinimapIcon*);
]]

local repentogon = ffidll
local ffi = ffi
local ffichecks = ffichecks

local MinimapIconMT
MinimapIconMT = {
    __type = "MinimapIcon",
    __gc = function(self)
        repentogon.L_MinimapIcon_Delete(self)
    end,
    GetGroup = function(self)
        return ffichecks.stdstring(ffi.getprivate(self, "GroupString"))
    end,
    GetAnimation = function(self)
        return ffichecks.stdstring(ffi.getprivate(self, "AnimationString"))
    end,
    GetFrame = function(self)
        local result = ffi.getprivate(self, "Frame") return result
    end,
    GetPriority = function(self)
        local result = ffi.getprivate(self, "Priority") return result
    end,
    GetSprite = function(self)
        local result = ffi.getprivate(self, "Anm2")
        return result or Minimap.GetIconsSprite()
    end,
}

setmetatable(MinimapIconMT, { __index = function() end })
MinimapIconMT.__index = MinimapIconMT

local MinimapIconT = ffi.metatype("struct MinimapIcon", MinimapIconMT)

MinimapIcon = setmetatable({}, {
    __class = MinimapIconMT,
})
