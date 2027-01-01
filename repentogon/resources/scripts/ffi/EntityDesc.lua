ffi.cdef [[
    struct EntityDesc {
        private unsigned int Type;
        private unsigned int Variant;
        private unsigned int Subtype;
        private int ChampionId;
        private float Health;
        private float MaxHealth;
        private bool PlayerControlled;
    } : 0x1c;

    typedef struct EntityDesc* EntityDescPtr;
]]

local repentogon = ffidll
local ffi = ffi
local ffichecks = ffichecks
local CheckSelf = ffichecks.checkself
local EntityDescPtr = ffi.typeof("struct EntityDesc")

local function CheckChampionId(arg, id) 
    if id < -1 or id > 25 then
        ffichecks.argerror(arg, "ChampionId must be between -1 and 25", 3)
    end
    return id
end

local function CheckEntityType(arg, entityType) 
    if entityType < 0 or (entityType >= 1 and entityType <= 9) or entityType >= 1000 then
        ffichecks.argerror(arg, string.format("Invalid Entity Type %d", entityType), 3)
    end
    return entityType
end

local EntityDescMT
EntityDescMT = {
    __type = "EntityDesc",
    GetChampionId = function(self)
        local result = ffi.getprivate(self, "ChampionId") return result
    end,
    GetHealth = function(self)
        local result = ffi.getprivate(self, "Health") return result
    end,
    GetMaxHealth = function(self)
        local result = ffi.getprivate(self, "MaxHealth") return result
    end,
    GetSubtype = function(self)
        local result = ffi.getprivate(self, "Subtype") return result
    end,
    GetType = function(self)
        local result = ffi.getprivate(self, "Type") return result
    end,
    GetVariant = function(self)
        local result = ffi.getprivate(self, "Variant") return result
    end,
    IsPlayerControlled = function(self)
        local result = ffi.getprivate(self, "PlayerControlled") return result
    end,
    SetChampionId = function(self, id)
        id = id == nil and -1 or ffichecks.checkinteger(1, id)
        ffi.setprivate(CheckSelf(self, EntityDescPtr, "EntityDesc"), "ChampionId", CheckChampionId(1, id))
    end,
    SetHealth = function(self, health)
        health = ffichecks.checknumber(1, health)
        ffi.setprivate(CheckSelf(self, EntityDescPtr, "EntityDesc"), "Health", health)
    end,
    SetMaxHealth = function(self, maxHealth)
        maxHealth = ffichecks.checknumber(1, maxHealth)
        ffi.setprivate(CheckSelf(self, EntityDescPtr, "EntityDesc"), "MaxHealth", maxHealth)
    end,
    SetPlayerControlled = function(self, playerControlled)
        playerControlled = ffichecks.checkboolean(1, playerControlled)
        ffi.setprivate(CheckSelf(self, EntityDescPtr, "EntityDesc"), "PlayerControlled", playerControlled)
    end,
    SetSubtype = function(self, subtype)
        subtype = ffichecks.checkinteger(1, subtype)
        ffi.setprivate(CheckSelf(self, EntityDescPtr, "EntityDesc"), "Subtype", subtype)
    end,    
    SetType = function(self, entityType)
        entityType = entityType == nil and 0 or ffichecks.checkinteger(1, entityType)
        ffi.setprivate(CheckSelf(self, EntityDescPtr, "EntityDesc"), "Type", CheckEntityType(1, entityType))
    end,
    SetVariant = function(self, variant)
        variant = ffichecks.checkinteger(1, variant)
        ffi.setprivate(CheckSelf(self, EntityDescPtr, "EntityDesc"), "Variant", variant)
    end,
}

EntityDescMT.__index = EntityDescMT

local EntityDescT = ffi.metatype("struct EntityDesc", EntityDescMT)

EntityDesc = setmetatable({}, {
    __call = function(_, entityType, variant, subtype, championId, health, maxHealth, playerControlled) 
        local desc = EntityDescT(CheckEntityType(1, entityType or 0), variant or 0, subtype or 0, CheckChampionId(4, championId or -1), health or 0, maxHealth or 0, playerControlled or false) 
        return desc 
    end,
    __class = EntityDescMT,
})