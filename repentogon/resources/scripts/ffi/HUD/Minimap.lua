ffi.cdef[[
    struct Minimap {
        int State : 0x0;
        uint32_t HoldTime : 0x8;
        struct Sprite ItemIconsSprite : 0x2d8;
        struct Sprite IconsSprite : 0x500;
        int ShakeDuration : 0x61c;
        struct Vector ShakeOffset : 0x620;
    } : 0x628;

    struct Minimap* L_Minimap_Get();
    void L_Minimap_GetDisplayedSize(struct Vector*);
    void L_Minimap_Refresh();

    // These two structs are not directly exposed.
    // The data is copied to a table before returning.
    struct BelowMapIcon {
        struct Sprite* Anm2;
        struct StdString AnimationString;
        int Frame;
        bool IsCurse;
        bool IsVanilla;
        padding char[0x2];
        int Priority;
    };
    struct std_vector_BelowMapIcon {
        struct BelowMapIcon* First;
        struct BelowMapIcon* Last;
        struct BelowMapIcon* End;
    } : 0xC;

    void L_Minimap_EnableCustomIcon(const char* modpath, int frame, int priority);
    void L_Minimap_DisableCustomIcon(const char* modpath, int frame);
    bool L_Minimap_CustomIconEnabled(const char* modpath, int frame, bool manualOnly);
    struct std_vector_BelowMapIcon* L_Minimap_GetMapItemIcons();
]]

local ffi = ffi
local repentogon = ffidll
local GetModId = _CBindings.GetModId

local BELOW_MAP_ICON_SIZE = ffi.sizeof("struct BelowMapIcon")

local MinimapMT
MinimapMT = {
    __type = "Minimap",
}

setmetatable(MinimapMT, { __index = function() end })
MinimapMT.__index = MinimapMT

local MinimapT = ffi.metatype("struct Minimap", MinimapMT)

local function GetMinimap()
    local result = repentogon.L_Minimap_Get() return result
end

Minimap = {
    GetDisplayedSize = function()
        local v = Vector(0, 0)
            repentogon.L_Minimap_GetDisplayedSize(v)
        return v
    end,
    GetHoldTime = function()
        return GetMinimap().HoldTime
    end,
    GetIconsSprite = function()
        return GetMinimap().IconsSprite
    end,
    GetItemIconsSprite = function()
        return GetMinimap().ItemIconsSprite
    end,
    GetShakeDuration = function()
        return GetMinimap().ShakeDuration
    end,
    GetShakeOffset = function()
        local v = Vector(GetMinimap().ShakeOffset.X, GetMinimap().ShakeOffset.Y)
        return v
    end,
    GetState = function()
        return GetMinimap().State
    end,
    Refresh = function()
        repentogon.L_Minimap_Refresh()
    end,
    SetHoldTime = function(time)
        time = ffichecks.checkinteger(1, time)
        GetMinimap().HoldTime = time
    end,
    SetShakeDuration = function(duration)
        duration = ffichecks.checkinteger(1, duration)
        GetMinimap().ShakeDuration = duration
    end,
    SetShakeOffset = function(offset)
        ffichecks.checkcdata(1, offset, "Vector")
        GetMinimap().ShakeOffset = offset
    end,
    SetState = function(state)
        state = ffichecks.checkinteger(1, state)
        GetMinimap().State = state
    end,
    EnableCustomIcon = function(mod, frame, priority)
        ffichecks.checktable(1, mod)
        frame = ffichecks.checkinteger(2, frame)
        if frame < 0 then
            ffichecks.argerror(2, "Invalid animation frame")
        end
        priority = ffichecks.optinteger(priority, 0)
        repentogon.L_Minimap_EnableCustomIcon(GetModId(mod), frame, priority)
    end,
    DisableCustomIcon = function(mod, frame)
        ffichecks.checktable(1, mod)
        frame = ffichecks.checkinteger(2, frame)
        repentogon.L_Minimap_DisableCustomIcon(GetModId(mod), frame)
    end,
    CustomIconEnabled = function(mod, frame, manualOnly)
        ffichecks.checktable(1, mod)
        frame = ffichecks.checkinteger(2, frame)
        manualOnly = ffichecks.optboolean(manualOnly, false)
        local result = repentogon.L_Minimap_CustomIconEnabled(GetModId(mod), frame, manualOnly)
        return result
    end,
    GetMapItemIcons = function()
        local list = repentogon.L_Minimap_GetMapItemIcons()
        local first = list.First
        local last = list.Last
        local result = {}
        for i = 0, ffichecks.vectorsize(first, last, BELOW_MAP_ICON_SIZE) - 1 do
            local icon = ffi.getprivate(first, i)
            result[i+1] = {
                Sprite = icon.Anm2,
                Animation = ffichecks.stdstring(icon.AnimationString),
                Frame = icon.Frame,
                IsCurseIcon = icon.IsCurse,
                IsCustomIcon = not icon.IsVanilla,
                Priority = icon.Priority,
            }
        end
        return result
    end,
}
