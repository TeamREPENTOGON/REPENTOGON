ffi.cdef [[
    struct EntityConfigEntity* L_EntityConfig_GetEntity(int, int, int);
    struct EntityConfigPlayer* L_EntityConfig_GetPlayer(int);
    int L_EntityConfig_GetPlayerCount();
    struct EntityConfigBaby* L_EntityConfig_GetBaby(int);
    int L_EntityConfig_GetBabyCount();
    int L_EntityConfig_GetEdenHairCount();
    const char* L_EntityConfig_GetEdenHair(int);
    struct EntityConfigBoss* L_EntityConfig_GetBoss(int);
    bool L_EntityConfig_GetMinimapIcon(int, int, int, struct MinimapIcon*);
    bool L_EntityConfig_SetMinimapIcon(int, int, int, const char*, int, const char*, int, const char*);
    void L_EntityConfig_HideMinimapIcon(int, int, int);
]]

local repentogon = ffidll
local ffi = ffi
local ffichecks = ffichecks
local error = error
local type = type
local GetModId = _CBindings.GetModId

EntityConfig = {
    GetBaby = function(id)
        id = ffichecks.checkinteger(1, id)
        local result = repentogon.L_EntityConfig_GetBaby(id) return result
    end,
    GetEntity = function(type, variant, subType)
        type = ffichecks.checkinteger(1, type)
        local result = repentogon.L_EntityConfig_GetEntity(type, ffichecks.optnumber(variant, -1), ffichecks.optnumber(subType, -1)) return result
    end,
    GetMaxBabyID = function()
        return repentogon.L_EntityConfig_GetBabyCount() - 1
    end,
    GetMaxPlayerType = function()
        return repentogon.L_EntityConfig_GetPlayerCount() - 1
    end,
    GetPlayer = function(playerType)
        playerType = ffichecks.checkinteger(1, playerType)
        local result = repentogon.L_EntityConfig_GetPlayer(playerType) return result
    end,
    GetNumEdenHair = function()
        return repentogon.L_EntityConfig_GetEdenHairCount()
    end,
    GetEdenHair = function(id)
        id = ffichecks.checkinteger(1, id)
        local hair = repentogon.L_EntityConfig_GetEdenHair(id)
        if hair == nil then
            return nil
        end
        local result = ffi.string(hair)
        return result
    end,
    GetBoss = function(id)
        id = ffichecks.checkinteger(1, id)
        local result = repentogon.L_EntityConfig_GetBoss(id)
        if not result then
            ffichecks.argerror(1, "index out of range", 2)
        end

        return result
    end,
    GetMaxBossID = function()
        return repentogon.L_EntityConfig_GetBossCount() - 1
    end,
    GetMinimapIcon = function(id, variant, subType)
        id = ffichecks.checkinteger(1, id)
        local icon = ffi.new("struct MinimapIcon")
        if repentogon.L_EntityConfig_GetMinimapIcon(id, ffichecks.optnumber(variant, -1), ffichecks.optnumber(subType, -1), icon) then
            return icon
        end
    end,
    SetMinimapIcon = function(id, variant, subType, group, priority, anim, frame, mod)
        id = ffichecks.checkinteger(1, id)
        variant = ffichecks.checkinteger(2, variant)
        subType = ffichecks.checkinteger(3, subType)
        group = ffichecks.checkstring(4, group)
        priority = ffichecks.checkinteger(5, priority)
        anim = ffichecks.checkstring(6, anim)
        if anim == "" then
            ffichecks.argerror(6, "Animation name must be non-empty")
        end
        frame = ffichecks.checkinteger(7, frame)
        if frame < 0 then
            ffichecks.argerror(7, "Invalid animation frame")
        end
        local modid = nil
        if type(mod) == "table" then
            modid = GetModId(mod)
        elseif mod then
            ffichecks.argerror(8, "Expected a Mod Reference table, got " .. type(mod))
        end
        if not repentogon.L_EntityConfig_SetMinimapIcon(id, variant, subType, group, priority, anim, frame, modid) then
            error("Failed to load icon\n", 2)
        end
    end,
    HideMinimapIcon = function(id, variant, subType)
        id = ffichecks.checkinteger(1, id)
        variant = ffichecks.checkinteger(2, variant)
        subType = ffichecks.checkinteger(3, subType)
        repentogon.L_EntityConfig_HideMinimapIcon(id, variant, subType)
    end,
}
