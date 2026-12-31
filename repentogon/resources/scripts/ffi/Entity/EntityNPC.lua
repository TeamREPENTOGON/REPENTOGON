local Entity = require("ffi.Entity.Entity")

local NPC_FIELDS = [[
    int StateFrame : 0x410;
    private struct PathFinder Pathfinder : 0x414;
    unsigned int State : 0xb64;
    int ProjectileCooldown : 0xba0;
    int ProjectileDelay : 0xba4;
    private struct Vector V1 : 0xbb0;
    private struct Vector V2 : 0xbb8;
    int I1 : 0xbc0;
    int I2 : 0xbc4;
    private uint32_t DeliriumBossType : 0xbc8;
    private uint32_t DeliriumBossVariant : 0xbcc;
    private uint16_t DeliriumTransformationTimer : 0xbd0;
    private uint8_t DeliriumRemainingAttacks : 0xbd2;
    private uint8_t DeliriumState : 0xbd3;
    private uint32_t DeliriumAttackId : 0xbd8;
    private uint8_t DeliriumAttackAngle : 0xbdc;
    private uint32_t DeliriumCycle : 0xbe0;
    private struct Entity* EntityRef : 0xbec;
    private float Scale : 0xc38;
    private float ShieldStrength : 0xc40;
    private bool IsChampion : 0xc63;
    private int ChampionColorIdx : 0xc64;
    private uint16_t ChampionRegenTimer : 0xc74;
    private int BossColorIdx : 0xc78;
    int GroupIdx : 0xc7c;
    private struct Color DirtColor : 0xcac;
    private int32_t ControllerId : 0xf1c;
    private struct Entity* SirenPlayer : 0xf40;
]]

ffi.cdef("struct EntityNPC { " .. Entity.Fields .. NPC_FIELDS .. " } : 0xf60;\ntypedef struct EntityNPC* EntityNPCPtr;")

ffi.cdef [[
    void L_EntityNPC_Morph(struct EntityNPC*, int, int, int, int);
    void L_EntityNPC_KillUnique(struct EntityNPC*);
    void L_EntityNPC_SetCanShutDoors(struct EntityNPC*, bool);
    void L_EntityNPC_SetScale(struct EntityNPC*, float);
    void L_EntityNPC_ResetPathFinderTarget(struct EntityNPC*);
    bool L_EntityNPC_CanReroll(struct EntityNPC*);
    void L_EntityNPC_MakeChampion(struct EntityNPC*, unsigned int, int, bool);
    struct EntityEffect* L_EntityNPC_MakeSplat(struct EntityNPC*, float);
    int L_EntityNPC_GetAliveEnemyCount(struct EntityNPC*);
    void L_EntityNPC_AnimWalkFrame(struct EntityNPC*, const char*, const char*, float);
    int L_EntityNPC_QueryNPCsType(struct EntityNPC*, int, int);
    int L_EntityNPC_QueryNPCsSpawnerType(struct EntityNPC*, int, int, bool);
    int L_EntityNPC_QueryNPCsGroup(struct EntityNPC*, int);
    struct Entity* L_EntityNPC_GetPlayerTarget(struct EntityNPC*);
    void L_EntityNPC_CalcTargetPosition(struct EntityNPC*, float, struct Vector*);
    bool L_EntityNPC_CanBeDamagedFromVelocity(struct EntityNPC*, struct Vector*);
    struct EntityProjectile* L_EntityNPC_FireBossProjectiles(struct EntityNPC*, int, struct Vector*, float, struct ProjectileParams*);
    void L_EntityNPC_FireProjectiles(struct EntityNPC*, struct Vector*, struct Vector*, unsigned int, struct ProjectileParams*);
    int L_EntityNPC_FireBossProjectilesEx(struct EntityNPC*, int, struct Vector*, float, struct ProjectileParams*);
    int L_EntityNPC_FireProjectilesEx(struct EntityNPC*, struct Vector*, struct Vector*, unsigned int, struct ProjectileParams*);
    struct EntityProjectile* L_EntityNPC_GetProjectileResult(unsigned int);
    int L_EntityNPC_GetBackdropId();
    struct EntityProjectile* L_EntityNPC_FireGridEntity(struct EntityNPC*, struct Sprite*, struct GridEntityDesc*, struct Vector*, int);
    void L_EntityNPC_PlaySound(struct EntityNPC*, int, float, int, bool, float);
    struct EntityEffect* L_EntityNPC_MakeBloodCloud(struct EntityNPC*, struct Vector*, struct Color*);
    void L_EntityNPC_MakeBloodSplash(struct EntityNPC*);
    void L_EntityNPC_UpdateDirtColor(struct EntityNPC*, bool);
    bool L_EntityNPC_TryForceTarget(struct EntityNPC*, void*, int);
    unsigned int L_EntityNPC_GetHitListSize(struct EntityNPC*);
    unsigned int L_EntityNPC_GetHitListEntry(struct EntityNPC*, unsigned int);
    void L_EntityNPC_SetEntityRef(struct EntityNPC*, void*);
    int L_EntityNPC_GetFlyingOverride(struct EntityNPC*);
    void L_EntityNPC_SetFlyingOverride(struct EntityNPC*, bool);
    void L_EntityNPC_ClearFlyingOverride(struct EntityNPC*);
    void L_EntityNPC_ApplyTearflagEffects(struct EntityNPC*, struct Vector*, struct BitSet128*, void*, float);
    bool L_EntityNPC_IsBossColor(struct EntityNPC*);
    bool L_EntityNPC_TrySplit(struct EntityNPC*, float, struct EntityRef*, bool);
    bool L_EntityNPC_ReplaceSpritesheet(struct EntityNPC*, int, const char*, bool);
    void L_EntityNPC_UpdatePickupGhosts(struct EntityNPC*);
    void L_EntityNPC_GetLootList(struct EntityNPC*, bool, struct LootList*);
    void L_EntityNPC_GetFireplaceLoot(struct EntityNPC*, bool, struct LootList*);
    void L_EntityNPC_GetShopkeeperLoot(struct EntityNPC*, bool, struct LootList*);
    struct EntityNPC* L_EntityNPC_ThrowSpider(struct Vector*, void*, struct Vector*, bool, float);
    struct EntityNPC* L_EntityNPC_ThrowMaggot(struct Vector*, struct Vector*, float, float);
    struct EntityNPC* L_EntityNPC_ThrowMaggotAtPos(struct Vector*, struct Vector*, float);
    struct EntityNPC* L_EntityNPC_ShootMaggotProjectile(struct Vector*, struct Vector*, float, float);
    struct EntityNPC* L_EntityNPC_ThrowStrider(struct Vector*, void*, struct Vector*);
    struct EntityNPC* L_EntityNPC_ThrowRockSpider(struct Vector*, void*, struct Vector*, int, float);
    struct EntityNPC* L_EntityNPC_ThrowLeech(struct Vector*, void*, struct Vector*, float, bool);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local error = error

ffi.reentrant(repentogon.L_EntityNPC_ApplyTearflagEffects)
ffi.reentrant(repentogon.L_EntityNPC_CalcTargetPosition)
ffi.reentrant(repentogon.L_EntityNPC_FireBossProjectiles)
ffi.reentrant(repentogon.L_EntityNPC_FireBossProjectilesEx)
ffi.reentrant(repentogon.L_EntityNPC_FireGridEntity)
ffi.reentrant(repentogon.L_EntityNPC_FireProjectiles)
ffi.reentrant(repentogon.L_EntityNPC_FireProjectilesEx)
ffi.reentrant(repentogon.L_EntityNPC_GetFireplaceLoot)
ffi.reentrant(repentogon.L_EntityNPC_GetLootList)
ffi.reentrant(repentogon.L_EntityNPC_GetPlayerTarget)
ffi.reentrant(repentogon.L_EntityNPC_GetShopkeeperLoot)
ffi.reentrant(repentogon.L_EntityNPC_KillUnique)
ffi.reentrant(repentogon.L_EntityNPC_MakeBloodCloud)
ffi.reentrant(repentogon.L_EntityNPC_MakeBloodSplash)
ffi.reentrant(repentogon.L_EntityNPC_MakeChampion)
ffi.reentrant(repentogon.L_EntityNPC_MakeSplat)
ffi.reentrant(repentogon.L_EntityNPC_Morph)
ffi.reentrant(repentogon.L_EntityNPC_PlaySound)
ffi.reentrant(repentogon.L_EntityNPC_ReplaceSpritesheet)
ffi.reentrant(repentogon.L_EntityNPC_ShootMaggotProjectile)
ffi.reentrant(repentogon.L_EntityNPC_ThrowLeech)
ffi.reentrant(repentogon.L_EntityNPC_ThrowMaggot)
ffi.reentrant(repentogon.L_EntityNPC_ThrowMaggotAtPos)
ffi.reentrant(repentogon.L_EntityNPC_ThrowRockSpider)
ffi.reentrant(repentogon.L_EntityNPC_ThrowSpider)
ffi.reentrant(repentogon.L_EntityNPC_ThrowStrider)
ffi.reentrant(repentogon.L_EntityNPC_TrySplit)
ffi.reentrant(repentogon.L_EntityNPC_UpdatePickupGhosts)

local helpers = Entity.HelpersFor("EntityNPC")
local GetField = helpers.GetField
local CheckSelf = helpers.CheckSelf
local Getter = helpers.Getter
local VectorSetter = helpers.VectorSetter
local CopyStruct = helpers.CopyStruct
local EntityGetter = helpers.EntityGetter
local EntityToPointer = ffichecks.entitytopointer
local PointerToPlayer = ffichecks.pointertoplayer

local pathfinderSize = ffi.sizeof("struct PathFinder")

local SIREN = 904

local npcType = ffi.typeof("struct EntityNPC*")
local deliriumType = ffi.typeof("struct EntityDelirium*")

local function ToNPC(self)
    if ffi.istype(deliriumType, self) then
        local result = ffi.cast(npcType, self) return result
    end
    return self
end

local function QueryResults(count)
    local results = {}
    if count > 0 then
        for _, entity in ipairs(ffichecks.entityresults()) do
            local npc = entity:ToNPC()
            if npc ~= nil then
                results[#results + 1] = npc
            end
        end
    end
    return results
end

local function ProjectileResults(count)
    local results = {}
    for i = 0, count - 1 do
        results[i + 1] = repentogon.L_EntityNPC_GetProjectileResult(i)
    end
    return results
end

local getters = {
    CanShutDoors = function(self)
        local result = repentogon.L_Entity_CanShutDoors(CheckSelf(self)) return result
    end,
    ChildNPC = function(self)
        local child = self.Child
        return child ~= nil and child:ToNPC() or nil
    end,
    EntityRef = EntityGetter("EntityRef"),
    ParentNPC = function(self)
        local parent = self.Parent
        return parent ~= nil and parent:ToNPC() or nil
    end,
    Pathfinder = function(self)
        local copy = ffi.new("struct PathFinder")
        ffi.copy(copy, GetField(self, "Pathfinder"), pathfinderSize)
        return copy
    end,
    Scale = Getter("Scale"),
    V1 = Getter("V1"),
    V2 = Getter("V2"),
}

local setters = {
    CanShutDoors = function(self, value)
        repentogon.L_EntityNPC_SetCanShutDoors(ToNPC(self), not not value)
    end,
    EntityRef = function(self, value)
        repentogon.L_EntityNPC_SetEntityRef(ToNPC(self), EntityToPointer(value))
    end,
    Pathfinder = function(self, value)
        ffichecks.checkcdata(1, value, "PathFinder")
        ffi.copy(GetField(self, "Pathfinder"), value, pathfinderSize)
    end,
    Scale = function(self, value)
        value = ffichecks.checknumber(1, value)
        repentogon.L_EntityNPC_SetScale(ToNPC(self), value)
    end,
    V1 = VectorSetter("V1"),
    V2 = VectorSetter("V2"),
}

local methods = {
    AnimWalkFrame = function(self, horizontalAnim, verticalAnim, threshold)
        horizontalAnim = ffichecks.checkstring(1, horizontalAnim)
        verticalAnim = ffichecks.checkstring(2, verticalAnim)
        threshold = ffichecks.checknumber(3, threshold)
        repentogon.L_EntityNPC_AnimWalkFrame(ToNPC(self), horizontalAnim, verticalAnim, threshold)
    end,
    ApplyTearflagEffects = function(self, position, flags, source, damage)
        ffichecks.checkcdata(1, position, "Vector")
        ffichecks.checkcdata(2, flags, "BitSet128")
        damage = ffichecks.optnumber(damage, 3.5)
        if damage < 0 then
            damage = 0
        end
        repentogon.L_EntityNPC_ApplyTearflagEffects(ToNPC(self), position, flags, EntityToPointer(source), damage)
    end,
    CalcTargetPosition = function(self, distanceLimit)
        distanceLimit = ffichecks.checknumber(1, distanceLimit)
        local result = Vector(0, 0)
        repentogon.L_EntityNPC_CalcTargetPosition(ToNPC(self), distanceLimit, result)
        return result
    end,
    CanBeDamagedFromVelocity = function(self, velocity)
        ffichecks.checkcdata(1, velocity, "Vector")
        local result = repentogon.L_EntityNPC_CanBeDamagedFromVelocity(ToNPC(self), velocity) return result
    end,
    CanReroll = function(self)
        local result = repentogon.L_EntityNPC_CanReroll(ToNPC(self)) return result
    end,
    ClearFlyingOverride = function(self)
        repentogon.L_EntityNPC_ClearFlyingOverride(ToNPC(self))
    end,
    FireBossProjectiles = function(self, numProjectiles, targetPosition, trajectoryModifier, params)
        numProjectiles = ffichecks.checkinteger(1, numProjectiles)
        if numProjectiles <= 0 then
            error(string.format("Invalid amount of projectiles %d\n", numProjectiles), 2)
        end
        ffichecks.checkcdata(2, targetPosition, "Vector")
        trajectoryModifier = ffichecks.checknumber(3, trajectoryModifier)
        ffichecks.checkcdata(4, params, "ProjectileParams")
        local result = repentogon.L_EntityNPC_FireBossProjectiles(ToNPC(self), numProjectiles, targetPosition, trajectoryModifier, params) return result
    end,
    FireBossProjectilesEx = function(self, numProjectiles, targetPosition, trajectoryModifier, params)
        numProjectiles = ffichecks.checkinteger(1, numProjectiles)
        if numProjectiles <= 0 then
            error(string.format("Invalid amount of projectiles %d\n", numProjectiles), 2)
        end
        ffichecks.checkcdata(2, targetPosition, "Vector")
        trajectoryModifier = ffichecks.checknumber(3, trajectoryModifier)
        ffichecks.checkcdata(4, params, "ProjectileParams")
        return ProjectileResults(repentogon.L_EntityNPC_FireBossProjectilesEx(ToNPC(self), numProjectiles, targetPosition, trajectoryModifier, params))
    end,
    FireGridEntity = function(self, sprite, desc, velocity, backdrop)
        ffichecks.checkcdata(1, sprite, "Sprite")
        ffichecks.checkcdata(2, desc, "GridEntityDesc")
        ffichecks.checkcdata(3, velocity, "Vector")
        if backdrop == nil then
            backdrop = repentogon.L_EntityNPC_GetBackdropId()
        else
            backdrop = ffichecks.checkinteger(4, backdrop)
        end
        local result = repentogon.L_EntityNPC_FireGridEntity(ToNPC(self), sprite, desc, velocity, math.min(backdrop, 1)) return result
    end,
    FireProjectiles = function(self, position, velocity, mode, params)
        ffichecks.checkcdata(1, position, "Vector")
        ffichecks.checkcdata(2, velocity, "Vector")
        mode = ffichecks.checkinteger(3, mode)
        if mode < 0 or mode > 9 then
            error(string.format("Invalid projectile mode %d\n", mode % 4294967296), 2)
        end
        ffichecks.checkcdata(4, params, "ProjectileParams")
        repentogon.L_EntityNPC_FireProjectiles(ToNPC(self), position, velocity, mode, params)
    end,
    FireProjectilesEx = function(self, position, velocity, mode, params)
        ffichecks.checkcdata(1, position, "Vector")
        ffichecks.checkcdata(2, velocity, "Vector")
        mode = ffichecks.checkinteger(3, mode)
        if mode < 0 or mode > 9 then
            error(string.format("Invalid projectile mode %d\n", mode % 4294967296), 2)
        end
        ffichecks.checkcdata(4, params, "ProjectileParams")
        return ProjectileResults(repentogon.L_EntityNPC_FireProjectilesEx(ToNPC(self), position, velocity, mode, params))
    end,
    GetAliveEnemyCount = function(self)
        local result = repentogon.L_EntityNPC_GetAliveEnemyCount(ToNPC(self)) return result
    end,
    GetBossColorIdx = Getter("BossColorIdx"),
    GetChampionColorIdx = Getter("ChampionColorIdx"),
    GetControllerId = Getter("ControllerId"),
    GetDarkRedChampionRegenTimer = Getter("ChampionRegenTimer"),
    GetDirtColor = function(self)
        return CopyStruct("struct Color", GetField(self, "DirtColor"))
    end,
    GetFireplaceLoot = function(self, shouldAdvance)
        local list = LootList()
        repentogon.L_EntityNPC_GetFireplaceLoot(ToNPC(self), ffichecks.optboolean(shouldAdvance, false), list)
        return list
    end,
    GetFlyingOverride = function(self)
        local override = repentogon.L_EntityNPC_GetFlyingOverride(ToNPC(self))
        if override < 0 then
            return nil
        end
        return override == 1
    end,
    GetHitList = function(self)
        local result = {}
        for i = 1, repentogon.L_EntityNPC_GetHitListSize(ToNPC(self)) do
            result[i] = repentogon.L_EntityNPC_GetHitListEntry(ToNPC(self), i - 1)
        end
        return result
    end,
    GetLootList = function(self, shouldAdvance)
        local list = LootList()
        repentogon.L_EntityNPC_GetLootList(ToNPC(self), ffichecks.optboolean(shouldAdvance, false), list)
        return list
    end,
    GetPathfinder = Getter("Pathfinder"),
    GetPlayerTarget = function(self)
        local result = repentogon.L_EntityNPC_GetPlayerTarget(ToNPC(self)) return result
    end,
    GetShieldStrength = Getter("ShieldStrength"),
    GetShopkeeperLoot = function(self, shouldAdvance)
        local list = LootList()
        repentogon.L_EntityNPC_GetShopkeeperLoot(ToNPC(self), ffichecks.optboolean(shouldAdvance, false), list)
        return list
    end,
    GetSirenPlayerEntity = function(self)
        if GetField(self, "Type") == SIREN then
            return PointerToPlayer(GetField(self, "SirenPlayer"))
        end
        return nil
    end,
    IsBossColor = function(self)
        local result = repentogon.L_EntityNPC_IsBossColor(ToNPC(self)) return result
    end,
    IsChampion = Getter("IsChampion"),
    KillUnique = function(self)
        repentogon.L_EntityNPC_KillUnique(ToNPC(self))
    end,
    MakeChampion = function(self, seed, championColorIdx, init)
        seed = ffichecks.checkinteger(1, seed)
        if championColorIdx == nil then
            championColorIdx = -1
        else
            championColorIdx = ffichecks.checkinteger(2, championColorIdx)
        end
        repentogon.L_EntityNPC_MakeChampion(ToNPC(self), seed, championColorIdx, not not init)
    end,
    MakeSplat = function(self, scale)
        scale = ffichecks.checknumber(1, scale)
        local result = repentogon.L_EntityNPC_MakeSplat(ToNPC(self), scale) return result
    end,
    Morph = function(self, entityType, variant, subType, championColorIdx)
        entityType = ffichecks.checkinteger(1, entityType)
        variant = ffichecks.checkinteger(2, variant)
        subType = ffichecks.checkinteger(3, subType)
        championColorIdx = ffichecks.checkinteger(4, championColorIdx)
        repentogon.L_EntityNPC_Morph(ToNPC(self), entityType, variant, subType, championColorIdx)
    end,
    PlaySound = function(self, id, volume, frameDelay, loop, pitch)
        id = ffichecks.checkinteger(1, id)
        repentogon.L_EntityNPC_PlaySound(ToNPC(self), id, ffichecks.optnumber(volume, 1.0), ffichecks.optnumber(frameDelay, 2),
            ffichecks.optboolean(loop, false), ffichecks.optnumber(pitch, 1.0))
    end,
    QueryNPCsGroup = function(self, groupIdx)
        groupIdx = ffichecks.checkinteger(1, groupIdx)
        return QueryResults(repentogon.L_EntityNPC_QueryNPCsGroup(ToNPC(self), groupIdx))
    end,
    QueryNPCsSpawnerType = function(self, entityType, variant, onlyEnemies)
        entityType = ffichecks.checkinteger(1, entityType)
        variant = ffichecks.checkinteger(2, variant)
        return QueryResults(repentogon.L_EntityNPC_QueryNPCsSpawnerType(ToNPC(self), entityType, variant, not not onlyEnemies))
    end,
    QueryNPCsType = function(self, entityType, variant)
        entityType = ffichecks.checkinteger(1, entityType)
        variant = ffichecks.checkinteger(2, variant)
        return QueryResults(repentogon.L_EntityNPC_QueryNPCsType(ToNPC(self), entityType, variant))
    end,
    ReplaceSpritesheet = function(self, layerId, spritesheet, loadGraphics)
        layerId = ffichecks.checkinteger(1, layerId)
        spritesheet = ffichecks.checkstring(2, spritesheet)
        local result = repentogon.L_EntityNPC_ReplaceSpritesheet(ToNPC(self), layerId, spritesheet, ffichecks.optboolean(loadGraphics, false)) return result
    end,
    ResetPathFinderTarget = function(self)
        repentogon.L_EntityNPC_ResetPathFinderTarget(ToNPC(self))
    end,
    SetControllerId = function(self, controllerId)
        controllerId = ffichecks.checknumber(1, controllerId)
        ffi.setprivate(self, "ControllerId", controllerId)
    end,
    SetFlyingOverride = function(self, isFlying)
        isFlying = ffichecks.checkboolean(1, isFlying)
        repentogon.L_EntityNPC_SetFlyingOverride(ToNPC(self), isFlying)
    end,
    SetShieldStrength = function(self, strength)
        strength = ffichecks.checknumber(1, strength)
        ffi.setprivate(self, "ShieldStrength", strength)
    end,
    SpawnBloodCloud = function(self, position, color)
        ffichecks.checkcdata(1, position, "Vector", true)
        ffichecks.checkcdata(2, color, "Color", true)
        local result = repentogon.L_EntityNPC_MakeBloodCloud(ToNPC(self), position, color) return result
    end,
    SpawnBloodSplash = function(self)
        repentogon.L_EntityNPC_MakeBloodSplash(ToNPC(self))
    end,
    TryForceTarget = function(self, target, duration)
        local pointer = EntityToPointer(target)
        if pointer == nil then
            ffichecks.argerror(1, "Entity expected, got " .. ffichecks.gettype(target), 3)
        end
        duration = ffichecks.checkinteger(2, duration)
        local result = repentogon.L_EntityNPC_TryForceTarget(ToNPC(self), pointer, duration) return result
    end,
    TrySplit = function(self, defaultDamage, source, doScreenEffects)
        defaultDamage = ffichecks.checknumber(1, defaultDamage)
        ffichecks.checkcdata(2, source, "EntityRef")
        local result = repentogon.L_EntityNPC_TrySplit(ToNPC(self), defaultDamage, source, ffichecks.optboolean(doScreenEffects, true)) return result
    end,
    UpdateDirtColor = function(self, lerp)
        lerp = ffichecks.checkboolean(1, lerp)
        repentogon.L_EntityNPC_UpdateDirtColor(ToNPC(self), lerp)
    end,
    UpdatePickupGhosts = function(self)
        repentogon.L_EntityNPC_UpdatePickupGhosts(ToNPC(self))
    end,
}

-- Deprecated name
methods.GetPathFinder = methods.GetPathfinder

local NPCMT = Entity.Inherit("EntityNPC", methods, getters, setters)
ffi.metatype("struct EntityNPC", NPCMT)

EntityNPC = setmetatable({
    ShootMaggotProjectile = function(origin, target, velocity, yOffset)
        ffichecks.checkcdata(1, origin, "Vector")
        ffichecks.checkcdata(2, target, "Vector")
        local result = repentogon.L_EntityNPC_ShootMaggotProjectile(origin, target, ffichecks.optnumber(velocity, -8), ffichecks.optnumber(yOffset, -24)) return result
    end,
    ThrowLeech = function(origin, spawner, target, yPosOffset, big)
        ffichecks.checkcdata(1, origin, "Vector")
        ffichecks.checkcdata(3, target, "Vector")
        local result = repentogon.L_EntityNPC_ThrowLeech(origin, EntityToPointer(spawner), target, ffichecks.optnumber(yPosOffset, -10), ffichecks.optboolean(big, false)) return result
    end,
    ThrowMaggot = function(origin, target, yOffset, fallSpeed)
        ffichecks.checkcdata(1, origin, "Vector")
        ffichecks.checkcdata(2, target, "Vector")
        local result = repentogon.L_EntityNPC_ThrowMaggot(origin, target, ffichecks.optnumber(yOffset, -10), ffichecks.optnumber(fallSpeed, -8)) return result
    end,
    ThrowMaggotAtPos = function(origin, target, yOffset)
        ffichecks.checkcdata(1, origin, "Vector")
        ffichecks.checkcdata(2, target, "Vector")
        local result = repentogon.L_EntityNPC_ThrowMaggotAtPos(origin, target, ffichecks.optnumber(yOffset, -8)) return result
    end,
    ThrowRockSpider = function(origin, spawner, target, variant, yPosOffset)
        ffichecks.checkcdata(1, origin, "Vector")
        ffichecks.checkcdata(3, target, "Vector")
        local result = repentogon.L_EntityNPC_ThrowRockSpider(origin, EntityToPointer(spawner), target, ffichecks.optnumber(variant, 0), ffichecks.optnumber(yPosOffset, -10)) return result
    end,
    ThrowSpider = function(position, spawner, targetPosition, big, yOffset)
        ffichecks.checkcdata(1, position, "Vector")
        ffichecks.checkcdata(3, targetPosition, "Vector")
        big = ffichecks.checkboolean(4, big)
        yOffset = ffichecks.checknumber(5, yOffset)
        local result = repentogon.L_EntityNPC_ThrowSpider(position, EntityToPointer(spawner), targetPosition, big, yOffset) return result
    end,
    ThrowStrider = function(origin, spawner, target)
        ffichecks.checkcdata(1, origin, "Vector")
        ffichecks.checkcdata(3, target, "Vector")
        local result = repentogon.L_EntityNPC_ThrowStrider(origin, EntityToPointer(spawner), target) return result
    end,
}, { __class = NPCMT })

return {
    Fields = NPC_FIELDS,
    Class = NPCMT,
}
