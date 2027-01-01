ffi.cdef [[
    struct GridEntity {
        padding void* vtable;
        private struct GridEntityDesc Desc;
        private int GridIndex;
        private int SpawnFrame;
        private struct RNG RNG;
        int CollisionClass;
        private struct Sprite Sprite;
    };

    typedef struct GridEntity* GridEntityPtr;

    bool L_GridEntity_Destroy(struct GridEntity*, int, struct EntityRef*);
    void L_GridEntity_GetPosition(struct GridEntity*, struct Vector*);
    void L_GridEntity_GetRenderPosition(struct GridEntity*, struct Vector*);
    unsigned int L_GridEntity_GetWaterClipFlags(struct GridEntity*);
    bool L_GridEntity_Hurt(struct GridEntity*, int, struct EntityRef*);
    void L_GridEntity_HurtSurroundings(struct GridEntity*, float, float, float, int, uint64_t, bool);
    void L_GridEntity_HurtDamage(struct GridEntity*, void*, int, uint64_t, float, bool);
    void L_GridEntity_Init(struct GridEntity*, unsigned int);
    void L_GridEntity_PostInit(struct GridEntity*);
    void L_GridEntity_Render(struct GridEntity*, struct Vector*);
    void L_GridEntity_ResetWaterClipFlags(struct GridEntity*);
    void L_GridEntity_SetWaterClipFlags(struct GridEntity*, unsigned int);
    void L_GridEntity_Update(struct GridEntity*);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local GetField = ffichecks.fieldgetter("GridEntity")
local CheckEntity = ffichecks.checkentity

ffi.reentrant(repentogon.L_GridEntity_Destroy)
ffi.reentrant(repentogon.L_GridEntity_Hurt)
ffi.reentrant(repentogon.L_GridEntity_HurtDamage)
ffi.reentrant(repentogon.L_GridEntity_HurtSurroundings)
ffi.reentrant(repentogon.L_GridEntity_Init)
ffi.reentrant(repentogon.L_GridEntity_PostInit)
ffi.reentrant(repentogon.L_GridEntity_Render)
ffi.reentrant(repentogon.L_GridEntity_Update)

local GridEntityType = {
	GRID_NULL = 0,
	GRID_DECORATION = 1,
	GRID_ROCK = 2,
	GRID_ROCKB = 3,	
	GRID_ROCKT = 4,	
	GRID_ROCK_BOMB = 5,	
	GRID_ROCK_ALT = 6,	
	GRID_PIT = 7,
	GRID_SPIKES = 8,
	GRID_SPIKES_ONOFF = 9,
	GRID_SPIDERWEB = 10,
	GRID_LOCK = 11,
	GRID_TNT = 12,
	GRID_FIREPLACE = 13, -- not used!
	GRID_POOP = 14,
	GRID_WALL = 15,
	GRID_DOOR = 16,
	GRID_TRAPDOOR = 17,
	GRID_STAIRS = 18,
	GRID_GRAVITY = 19,
	GRID_PRESSURE_PLATE = 20,
	GRID_STATUE = 21,
	GRID_ROCK_SS = 22,
	
	-- Repentance
	GRID_TELEPORTER = 23,
	GRID_PILLAR = 24,
	GRID_ROCK_SPIKED = 25,
	GRID_ROCK_ALT2 = 26, -- special skull in Depths 2
	GRID_ROCK_GOLD = 27,
}

local rocks = {
    GridEntityType.GRID_ROCK,
    GridEntityType.GRID_ROCKB,
    GridEntityType.GRID_ROCKT,
    GridEntityType.GRID_ROCK_BOMB,
    GridEntityType.GRID_ROCK_ALT,
    GridEntityType.GRID_ROCK_SS,
    GridEntityType.GRID_PILLAR,
    GridEntityType.GRID_ROCK_SPIKED,
    GridEntityType.GRID_ROCK_ALT2,
    GridEntityType.GRID_ROCK_GOLD,
}

local breakableRocks = {}
for _, rock in ipairs(rocks) do
    breakableRocks[rock] = rock ~= GridEntityType.GRID_ROCKB and rock ~= GridEntityType.GRID_PILLAR
end

local GridEntityPtr = ffi.typeof("struct GridEntity*")
local getprivate, cast = ffi.getprivate, ffi.cast
local SelfError = ffichecks.selferror
local pcall, ipairs = pcall, ipairs

local function CheckSelf(self)
    if not pcall(getprivate, self, "SpawnFrame") then
        SelfError("GridEntity", self)
    end
    return self
end

local function ToGridEntity(self)
    local result = cast(GridEntityPtr, CheckSelf(self)) return result
end

local GRID_ENTITY_TYPES = {
    "GridEntity", "GridEntityDecoration", "GridEntityDoor", "GridEntityFire", "GridEntityGravity", "GridEntityLock",
    "GridEntityPit", "GridEntityPoop", "GridEntityPressurePlate", "GridEntityRock", "GridEntitySpikes", "GridEntityStairs",
    "GridEntityStatue", "GridEntityTNT", "GridEntityTeleporter", "GridEntityTrapDoor", "GridEntityWall", "GridEntityWeb",
}

ffichecks.optgridentity = function(index, gridEntity)
    if gridEntity == nil then return nil end
    for _, ctype in ipairs(GRID_ENTITY_TYPES) do
        if ffichecks.iscdata(gridEntity, ctype) then
            local result = cast(GridEntityPtr, gridEntity) return result
        end
    end
    ffichecks.argerror(index, "GridEntity expected, got " .. ffichecks.gettype(gridEntity), 3)
end

local function GetGridType(self)
    return getprivate(CheckSelf(self), "Desc").Type
end

local GridEntityMT
GridEntityMT = {
    __type = "GridEntity",
    Destroy = function(self, immediate)
        immediate = ffichecks.optboolean(immediate, false)
        local result = repentogon.L_GridEntity_Destroy(ToGridEntity(self), immediate, EntityRef()) return result
    end,
    DestroyWithSource = function(self, immediate, source)
        immediate = ffichecks.optboolean(immediate, false)
        ffichecks.checkcdata(2, source, "EntityRef")
        local result = repentogon.L_GridEntity_Destroy(ToGridEntity(self), immediate, source) return result
    end,
    GetGridIndex = function(self)
        local result = GetField(self, "GridIndex") return result
    end,
    GetRenderPosition = function(self)
        local ret = Vector()
        repentogon.L_GridEntity_GetRenderPosition(ToGridEntity(self), ret)
        return ret
    end,
    GetRNG = function(self)
        local result = GetField(self, "RNG") return result
    end,
    GetSaveState = function(self)
        return GetField(self, "Desc")
    end,
    GetSprite = function(self)
        local result = GetField(self, "Sprite") return result
    end,
    GetType = function(self)
        return GetField(self, "Desc").Type
    end,
    GetVariant = function(self)
        return GetField(self, "Desc").Variant
    end,
    GetWaterClipFlags = function(self)
        local result = repentogon.L_GridEntity_GetWaterClipFlags(ToGridEntity(self)) return result
    end,
    Hurt = function(self, damage)
        damage = ffichecks.checkinteger(1, damage)
        local result = repentogon.L_GridEntity_Hurt(ToGridEntity(self), damage, EntityRef()) return result
    end,
    HurtDamage = function(self, ent, playerDamage, damageFlags, damage, ignoreGridCollision)
        playerDamage = ffichecks.checkinteger(2, playerDamage)
        damageFlags = ffichecks.checkinteger(3, damageFlags)
        damage = ffichecks.checknumber(4, damage)
        repentogon.L_GridEntity_HurtDamage(ToGridEntity(self), CheckEntity(1, ent), playerDamage, damageFlags, damage, ffichecks.checkboolean(5, ignoreGridCollision))
    end,
    HurtSurroundings = function(self, enemyDistance, playerDistance, enemyDamage, playerDamage, damageFlags, ignoreGridCol)
        enemyDistance = ffichecks.checknumber(1, enemyDistance)
        playerDistance = ffichecks.checknumber(2, playerDistance)
        enemyDamage = ffichecks.checknumber(3, enemyDamage)
        playerDamage = ffichecks.checkinteger(4, playerDamage)
        damageFlags = ffichecks.checkinteger(5, damageFlags)
        ignoreGridCol = ffichecks.checkboolean(6, ignoreGridCol)
        repentogon.L_GridEntity_HurtSurroundings(ToGridEntity(self), enemyDistance, playerDistance, enemyDamage, playerDamage, damageFlags, ignoreGridCol)
    end,
    HurtWithSource = function(self, damage, source)
        damage = ffichecks.checkinteger(1, damage)
        ffichecks.checkcdata(2, source, "EntityRef")
        local result = repentogon.L_GridEntity_Hurt(ToGridEntity(self), damage, source) return result
    end,
    Init = function(self, seed)
        seed = ffichecks.checkinteger(1, seed)
        repentogon.L_GridEntity_Init(ToGridEntity(self), seed)
    end,
    IsBreakableRock = function(self)
        return breakableRocks[GetField(self, "Desc").Type] == true
    end,
    PostInit = function(self)
        repentogon.L_GridEntity_PostInit(ToGridEntity(self))
    end,
    Render = function(self, offset)
        ffichecks.checkcdata(1, offset, "Vector")
        repentogon.L_GridEntity_Render(ToGridEntity(self), offset)
    end,
    ResetWaterClipFlags = function(self)
        repentogon.L_GridEntity_ResetWaterClipFlags(ToGridEntity(self))
    end,
    SetType = function(self, newType)
        newType = ffichecks.checkinteger(1, newType)
        GetField(self, "Desc").Type = newType
    end,
    SetVariant = function(self, variant)
        variant = ffichecks.checkinteger(1, variant)
        GetField(self, "Desc").Variant = variant
    end,
    SetWaterClipFlags = function(self, flags)
        flags = ffichecks.checkinteger(1, flags)
        repentogon.L_GridEntity_SetWaterClipFlags(ToGridEntity(self), flags)
    end,
    ToDecoration = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_DECORATION then return nil end
        local result = ffi.cast("struct GridEntityDecoration*", self) return result
    end,
    ToDoor = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_DOOR then return nil end
        local result = ffi.cast("struct GridEntityDoor*", self) return result
    end,
    ToFire = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_FIREPLACE then return nil end
        local result = ffi.cast("struct GridEntityFire*", self) return result
    end,
    ToGravity = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_GRAVITY then return nil end
        local result = ffi.cast("struct GridEntityGravity*", self) return result
    end,    
    ToLock = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_LOCK then return nil end
        local result = ffi.cast("struct GridEntityLock*", self) return result
    end,
    ToPit = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_PIT then return nil end
        local result = ffi.cast("struct GridEntityPit*", self) return result
    end,
    ToPoop = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_POOP then return nil end
        local result = ffi.cast("struct GridEntityPoop*", self) return result
    end,
    ToPressurePlate = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_PRESSURE_PLATE then return nil end
        local result = ffi.cast("struct GridEntityPressurePlate*", self) return result
    end,
    ToRock = function(self)
        local gridType = GetGridType(self)
        for i, rock in ipairs(rocks) do
            if gridType == rock then 
                local result = ffi.cast("struct GridEntityRock*", self) return result
            end
        end   
    end,
    ToSpikes = function(self)
        local gridType = GetGridType(self)
        if gridType == GridEntityType.GRID_SPIKES or gridType == GridEntityType.GRID_SPIKES_ONOFF then 
            local result = ffi.cast("struct GridEntitySpikes*", self) return result
        end
    end,
    ToStairs = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_STAIRS then return nil end
        local result = ffi.cast("struct GridEntityStairs*", self) return result
    end,
    ToStatue = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_STATUE then return nil end
        local result = ffi.cast("struct GridEntityStatue*", self) return result
    end,
    ToTeleporter = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_TELEPORTER then return nil end
        local result = ffi.cast("struct GridEntityTeleporter*", self) return result
    end,
    ToTNT = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_TNT then return nil end
        local result = ffi.cast("struct GridEntityTNT*", self) return result
    end,
    ToTrapDoor = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_TRAPDOOR then return nil end
        local result = ffi.cast("struct GridEntityTrapDoor*", self) return result
    end,
    ToWall = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_WALL then return nil end
        local result = ffi.cast("struct GridEntityWall*", self) return result
    end,
    ToWeb = function(self)
        if GetGridType(self) ~= GridEntityType.GRID_SPIDERWEB then return nil end
        local result = ffi.cast("struct GridEntityWeb*", self) return result
    end,
    Update = function(self)
        repentogon.L_GridEntity_Update(ToGridEntity(self))
    end,
}

GridEntityMT.__index = function(self, key)
    if key == "Desc" then
        local copy = ffi.new("struct GridEntityDesc")
        ffi.copy(copy, GetField(self, "Desc"), ffi.sizeof("struct GridEntityDesc"))
        return copy
    end
    if key == "Position" then
        local ret = Vector()
        repentogon.L_GridEntity_GetPosition(ToGridEntity(self), ret)
        return ret
    end
    if key == "State" then
        return GetField(self, "Desc").State
    end 
    if key == "VarData" then
        return GetField(self, "Desc").VarData
    end
    return GridEntityMT[key]
end

GridEntityMT.__newindex = function(self, key, value)
    if key == "Desc" then
        ffichecks.checkcdata(1, value, "GridEntityDesc")
        ffi.setprivate(self, "Desc", value)
        return
    end
    if key == "State" then
        value = ffichecks.checkinteger(1, value)
        GetField(self, "Desc").State = value
    end
    if key == "VarData" then
        value = ffichecks.checkinteger(1, value)
        GetField(self, "Desc").VarData = value
    end
end

local GridEntityT = ffi.metatype("struct GridEntity", GridEntityMT)
GridEntity = setmetatable({}, {__class = GridEntityMT})
