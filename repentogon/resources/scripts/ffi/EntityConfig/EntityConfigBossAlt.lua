ffi.cdef [[
    struct EntityConfigBossAlt {
        private int stageId : 0x0;
        private struct StdString portraitPath : 0x4;
    } : 0x1c;
    typedef struct EntityConfigBossAlt* EntityConfigBossAltPtr;
]]

local ffi = ffi
local ffichecks = ffichecks

local EntityConfigBossAltMT
EntityConfigBossAltMT = {
    __type = "EntityConfigBossAlt",
    GetStageID = function(self)
        return ffi.getprivate(self, "stageId")
    end,
    GetPortraitPath = function(self)
        return ffichecks.stdstring(ffi.getprivate(self, "portraitPath"))
    end,
}

setmetatable(EntityConfigBossAltMT, { __index = function() end })
EntityConfigBossAltMT.__index = EntityConfigBossAltMT

ffi.metatype("struct EntityConfigBossAlt", EntityConfigBossAltMT)

EntityConfigBossAlt = setmetatable({}, {
    __class = EntityConfigBossAltMT,
})
