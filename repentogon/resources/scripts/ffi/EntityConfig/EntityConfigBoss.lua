ffi.cdef [[
    struct EntityConfigBoss {
        private int bossID : 0x0;
        private struct StdString name : 0x4;
        private struct StdString namePath : 0x1c;
        private struct StdString portraitPath : 0x34;
        private struct Vector pivot : 0x4c;
        private int achievement : 0x54;
    } : 0x64;
    typedef struct EntityConfigBoss* EntityConfigBossPtr;

    struct EntityConfigBossAlt* L_EntityConfigBoss_GetAlt(struct EntityConfigBoss*, int);
    int L_EntityConfigBoss_GetNumAlt(struct EntityConfigBoss*);
]]

local repentogon = ffidll
local ffi = ffi
local ffichecks = ffichecks

local EntityConfigBossMT
EntityConfigBossMT = {
    __type = "EntityConfigBoss",
    GetBossID = function(self)
        return ffi.getprivate(self, "bossID")
    end,
    GetName = function(self)
        return ffichecks.stdstring(ffi.getprivate(self, "name"))
    end,
    GetNamePath = function(self)
        return ffichecks.stdstring(ffi.getprivate(self, "namePath"))
    end,
    GetPortraitPath = function(self)
        return ffichecks.stdstring(ffi.getprivate(self, "portraitPath"))
    end,
    GetPivot = function(self)
        return ffichecks.copyvector(ffi.getprivate(self, "pivot"))
    end,
    GetAchievement = function(self)
        return ffi.getprivate(self, "achievement")
    end,
    GetAlt = function(self, idx)
        idx = ffichecks.checkinteger(1, idx)
        local result = repentogon.L_EntityConfigBoss_GetAlt(self, idx)
        if not result then
            ffichecks.argerror(1, "index out of range", 2)
        end

        return result
    end,
    GetNumAlts = function(self)
        return repentogon.L_EntityConfigBoss_GetNumAlt(self)
    end
}

setmetatable(EntityConfigBossMT, { __index = function() end })
EntityConfigBossMT.__index = EntityConfigBossMT

ffi.metatype("struct EntityConfigBoss", EntityConfigBossMT)

EntityConfigBoss = setmetatable({}, {
    __class = EntityConfigBossMT,
})
