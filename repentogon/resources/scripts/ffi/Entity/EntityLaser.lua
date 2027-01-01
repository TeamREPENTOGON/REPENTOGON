local Entity = require("ffi.Entity.Entity")

ffi.cdef("struct EntityLaser { " .. Entity.Fields .. [[
    private struct Vector ParentOffset : 0x410;
    float StartAngleDegrees : 0x418;
    float AngleDegrees : 0x41c;
    float LastAngleDegrees : 0x420;
    private struct BitSet128 TearFlags : 0x428;
    int Timeout : 0x458;
    private bool FirstUpdate : 0x45c;
    private bool SampleLaser : 0x45d;
    private bool Shrink : 0x45e;
    float LaserLength : 0x460;
    private struct HomingLaser HomingLaser : 0x464;
    // Samples and NonOptimizedSamples overlap HomingLaser but that's fine by FFI cdef convention, we can alias them if we ever properly implement HomingLaser
    private struct VectorList Samples : 0x480;
    private struct VectorList NonOptimizedSamples : 0x48c;
    float CurveStrength : 0x4b8;
    float Radius : 0x4bc;
    private bool IsActiveRotating : 0x4c0;
    unsigned int RotationDelay : 0x4c4;
    float RotationDegrees : 0x4c8;
    float RotationSpd : 0x4cc;
    float MaxDistance : 0x4d0;
    uint32_t HomingType : 0x4d4;
    private struct Vector EndPoint : 0x4d8;
    private float Scale : 0x4e0;
    private bool DisableFollowParent : 0x4e4;
    private struct Entity* BounceLaser : 0x4e8;
    float BlackHpDropChance : 0x4f4;
    private bool MultidimensionalTouched : 0x500;
    private bool PrismTouched : 0x514;
    private bool OneHit : 0x515;
    private bool GridHit : 0x516;
    private float DamageMultiplier : 0x51c;
    private int ChainedLasers : 0x560;
} : 0x568;
typedef struct EntityLaser* EntityLaserPtr;
]])

ffi.cdef [[
    struct EntityLaser* L_EntityLaser_ShootAngle(int, struct Vector*, float, int, struct Vector*, void*, bool);
    void L_EntityLaser_CalculateEndPoint(struct Vector*, struct Vector*, struct Vector*, void*, float, struct Vector*);
    void L_EntityLaser_SetAngle(struct EntityLaser*, float);
    void L_EntityLaser_SetActiveRotation(struct EntityLaser*, int, float, float, bool);
    void L_EntityLaser_ResetSpriteScale(struct EntityLaser*);
    void L_EntityLaser_RotateToAngle(struct EntityLaser*, float, float);
    void L_EntityLaser_RecalculateSamplesNextUpdate(struct EntityLaser*);
    bool L_EntityLaser_SetInitSound(struct EntityLaser*, unsigned int);
    void L_EntityLaser_SetBounceLaser(struct EntityLaser*, void*);
    void L_EntityLaser_SetHomingLaser(struct EntityLaser*, struct HomingLaser*);
    unsigned int L_EntityLaser_GetHitListSize(struct EntityLaser*);
    unsigned int L_EntityLaser_GetHitListEntry(struct EntityLaser*, unsigned int);
    void L_EntityLaser_RemoveFromHitList(struct EntityLaser*, void*);
    void L_EntityLaser_AddToHitList(struct EntityLaser*, void*);
    bool L_EntityLaser_InHitList(struct EntityLaser*, void*);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks

ffi.reentrant(repentogon.L_EntityLaser_AddToHitList)
ffi.reentrant(repentogon.L_EntityLaser_InHitList)
ffi.reentrant(repentogon.L_EntityLaser_RemoveFromHitList)
ffi.reentrant(repentogon.L_EntityLaser_ShootAngle)

local helpers = Entity.HelpersFor("EntityLaser")
local GetField = helpers.GetField
local CheckSelf = helpers.CheckSelf
local Getter = helpers.Getter
local VectorGetter = helpers.VectorGetter
local VectorSetter = helpers.VectorSetter
local BooleanSetter = helpers.BooleanSetter
local EntityGetter = helpers.EntityGetter
local CopyStruct = helpers.CopyStruct
local EntityToPointer = ffichecks.entitytopointer
local CheckEntity = ffichecks.checkentity

local TYPE_LASER = 7

local function NumberSetter(field)
    return function(self, value)
        value = ffichecks.checknumber(1, value)
        ffi.setprivate(self, field, value)
    end
end

local function AnyBooleanSetter(field)
    return function(self, value)
        ffi.setprivate(self, field, not not value)
    end
end

local getters = {
    Angle = function(self)
        return self.AngleDegrees
    end,
    TearFlags = function(self)
        return CopyStruct("struct BitSet128", GetField(self, "TearFlags"))
    end,
    ParentOffset = VectorGetter("ParentOffset"),
    EndPoint = VectorGetter("EndPoint"),
    FirstUpdate = Getter("FirstUpdate"),
    SampleLaser = Getter("SampleLaser"),
    Shrink = Getter("Shrink"),
    IsActiveRotating = Getter("IsActiveRotating"),
    DisableFollowParent = Getter("DisableFollowParent"),
    BounceLaser = EntityGetter("BounceLaser"),
    HomingLaser = Getter("HomingLaser"),
    OneHit = Getter("OneHit"),
    GridHit = Getter("GridHit"),
}

local setters = {
    Angle = function(self, value)
        value = ffichecks.checknumber(1, value)
        repentogon.L_EntityLaser_SetAngle(self, value)
    end,
    TearFlags = function(self, value)
        ffichecks.checkcdata(1, value, "BitSet128")
        ffi.setprivate(self, "TearFlags", value)
    end,
    ParentOffset = VectorSetter("ParentOffset"),
    EndPoint = VectorSetter("EndPoint"),
    FirstUpdate = AnyBooleanSetter("FirstUpdate"),
    SampleLaser = AnyBooleanSetter("SampleLaser"),
    Shrink = AnyBooleanSetter("Shrink"),
    IsActiveRotating = AnyBooleanSetter("IsActiveRotating"),
    DisableFollowParent = AnyBooleanSetter("DisableFollowParent"),
    BounceLaser = function(self, value)
        repentogon.L_EntityLaser_SetBounceLaser(self, EntityToPointer(value))
    end,
    HomingLaser = function(self, value)
        ffichecks.checkcdata(1, value, "HomingLaser")
        repentogon.L_EntityLaser_SetHomingLaser(self, value)
    end,
    OneHit = AnyBooleanSetter("OneHit"),
    GridHit = AnyBooleanSetter("GridHit"),
}

local methods = {
    AddTearFlags = function(self, flags)
        self.TearFlags = self.TearFlags | flags
    end,
    AddToHitList = function(self, entity)
        repentogon.L_EntityLaser_AddToHitList(self, CheckEntity(1, entity))
    end,
    ClearTearFlags = function(self, flags)
        self.TearFlags = self.TearFlags & ~flags
    end,
    FireSplitTear = Entity.Helpers.FireSplitTear,
    GetDamageMultiplier = Getter("DamageMultiplier"),
    GetDisableFollowParent = Getter("DisableFollowParent"),
    GetEndPoint = Getter("EndPoint"),
    GetHitList = function(self)
        local result = {}
        for i = 1, repentogon.L_EntityLaser_GetHitListSize(self) do
            result[i] = repentogon.L_EntityLaser_GetHitListEntry(self, i - 1)
        end
        return result
    end,
    GetNonOptimizedSamples = Getter("NonOptimizedSamples"),
    GetNumChainedLasers = Getter("ChainedLasers"),
    GetOneHit = Getter("OneHit"),
    GetRenderZ = function(self)
        local result = repentogon.L_Entity_GetRenderZ(CheckSelf(self)) return result
    end,
    GetSamples = Getter("Samples"),
    GetScale = Getter("Scale"),
    GetShrink = Getter("Shrink"),
    GetTimeout = function(self)
        return self.Timeout
    end,
    HasTearFlags = function(self, flags)
        return (self.TearFlags & flags) ~= TearFlags.TEAR_NORMAL
    end,
    InHitList = function(self, entity)
        local result = repentogon.L_EntityLaser_InHitList(self, CheckEntity(1, entity)) return result
    end,
    IsCircleLaser = function(self)
        local subType = self.SubType
        return subType == 1 or subType == 2 or subType == 3
    end,
    IsMultidimensionalTouched = Getter("MultidimensionalTouched"),
    IsPrismTouched = Getter("PrismTouched"),
    IsSampleLaser = Getter("SampleLaser"),
    RecalculateSamplesNextUpdate = function(self)
        repentogon.L_EntityLaser_RecalculateSamplesNextUpdate(self)
    end,
    RemoveFromHitList = function(self, entity)
        repentogon.L_EntityLaser_RemoveFromHitList(self, CheckEntity(1, entity))
    end,
    ResetSpriteScale = function(self)
        repentogon.L_EntityLaser_ResetSpriteScale(self)
    end,
    RotateToAngle = function(self, angle, speed)
        angle = ffichecks.checknumber(1, angle)
        repentogon.L_EntityLaser_RotateToAngle(self, angle, ffichecks.optnumber(speed, 8.0))
    end,
    SetActiveRotation = function(self, delay, degrees, speed, setTimeout)
        delay = ffichecks.checkinteger(1, delay)
        degrees = ffichecks.checknumber(2, degrees)
        speed = ffichecks.checknumber(3, speed)
        repentogon.L_EntityLaser_SetActiveRotation(self, delay, degrees, speed, not not setTimeout)
    end,
    SetBlackHpDropChance = function(self, chance)
        chance = ffichecks.checknumber(1, chance)
        self.BlackHpDropChance = chance
    end,
    SetDamageMultiplier = NumberSetter("DamageMultiplier"),
    SetDisableFollowParent = BooleanSetter("DisableFollowParent"),
    SetHomingType = function(self, homingType)
        homingType = ffichecks.checkinteger(1, homingType)
        self.HomingType = homingType
    end,
    SetInitSound = function(self, soundId)
        soundId = ffichecks.checkinteger(1, soundId)
        if not repentogon.L_EntityLaser_SetInitSound(self, soundId) then
            ffichecks.argerror(1, "Invalid SoundEffect", 3)
        end
    end,
    SetMaxDistance = function(self, distance)
        distance = ffichecks.checknumber(1, distance)
        self.MaxDistance = distance
    end,
    SetMultidimensionalTouched = AnyBooleanSetter("MultidimensionalTouched"),
    SetNumChainedLasers = function(self, count)
        count = ffichecks.checkinteger(1, count)
        ffi.setprivate(self, "ChainedLasers", count)
    end,
    SetOneHit = AnyBooleanSetter("OneHit"),
    SetPrismTouched = BooleanSetter("PrismTouched"),
    SetScale = function(self, scale)
        scale = ffichecks.checknumber(1, scale)
        ffi.setprivate(self, "Scale", scale)
        repentogon.L_EntityLaser_ResetSpriteScale(self)
    end,
    SetShrink = BooleanSetter("Shrink"),
    SetTimeout = function(self, timeout)
        timeout = ffichecks.checkinteger(1, timeout)
        self.Timeout = timeout
    end,
}

local LaserMT = Entity.Inherit("EntityLaser", methods, getters, setters)
ffi.metatype("struct EntityLaser", LaserMT)
Entity.SetClassType(TYPE_LASER, ffi.typeof("struct EntityLaser*"))

EntityLaser = setmetatable({
    ShootAngle = function(variant, sourcePosition, angleDegrees, timeout, positionOffset, source, force)
        variant = ffichecks.checkinteger(1, variant)
        ffichecks.checkcdata(2, sourcePosition, "Vector")
        angleDegrees = ffichecks.checknumber(3, angleDegrees)
        timeout = ffichecks.checkinteger(4, timeout)
        ffichecks.checkcdata(5, positionOffset, "Vector")
        local result = repentogon.L_EntityLaser_ShootAngle(variant, sourcePosition, angleDegrees, timeout, positionOffset, EntityToPointer(source), not not force) return result
    end,
    CalculateEndPoint = function(start, direction, positionOffset, parent, margin)
        ffichecks.checkcdata(1, start, "Vector")
        ffichecks.checkcdata(2, direction, "Vector")
        ffichecks.checkcdata(3, positionOffset, "Vector")
        local parentPointer = EntityToPointer(parent)
        margin = ffichecks.checknumber(5, margin)
        local result = Vector(0, 0)
        repentogon.L_EntityLaser_CalculateEndPoint(start, direction, positionOffset, parentPointer, margin, result)
        return result
    end,
}, { __class = LaserMT })
