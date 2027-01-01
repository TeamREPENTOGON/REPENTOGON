-- The fields every entity has. Subclasses repeat them at the start of their own struct.
local ENTITY_FIELDS = [[
    padding void* vtable;
    private float AccumulatedDamage : 0x14;
    private uint32_t Index : 0x20;
    private uint32_t Type : 0x28;
    private uint32_t Variant : 0x2c;
    uint32_t SubType : 0x30;
    int SpawnerType : 0x34;
    uint32_t SpawnerVariant : 0x38;
    private struct Vector SpriteOffset : 0xdc;
    private struct Vector SpriteScale : 0xe4;
    private struct Color SpriteColor : 0xf0;
    float SpriteRotation : 0xec;
    private bool FlipX : 0x148;
    private float ShadowSize : 0x15c;
    private uint64_t EntityFlags : 0x168;
    private bool Visible : 0x171;
    private bool Exists : 0x172;
    private bool Dead : 0x173;
    int GridCollisionClass : 0x184;
    int EntityCollisionClass : 0x188;
    private bool CollidesWithGrid : 0x190;
    private struct Color Color : 0x1b8;
    private struct Color SplatColor : 0x1e4;
    private int FireDamageCooldown : 0x210;
    private int DamageCountdown : 0x214;
    private int FreezeCountdown : 0x218;
    private int PoisonCountdown : 0x21c;
    private int SlowingCountdown : 0x220;
    private int CharmedCountdown : 0x224;
    private int ConfusionCountdown : 0x228;
    private int MidasFreezeCountdown : 0x22c;
    private int FearCountdown : 0x230;
    private int BurnCountdown : 0x234;
    private int BossStatusEffectCooldown : 0x238;
    private int ShrinkCountdown : 0x23c;
    private float PoisonDamage : 0x278;
    private float BurnDamage : 0x27c;
    private int PoisonDamageTimer : 0x2e0;
    private int BurnDamageTimer : 0x2e4;
    private int BleedingCountdown : 0x2e8;
    private int MagnetizedCountdown : 0x2f0;
    private int BaitedCountdown : 0x2f4;
    private int KnockbackCountdown : 0x2f8;
    private int WeaknessCountdown : 0x2fc;
    private int IceCountdown : 0x300;
    private int BrimstoneMarkCountdown : 0x304;
    private struct Vector KnockbackDirection : 0x308;
    private int PauseTime : 0x31c;
    private int SpawnGridIndex : 0x32c;
    private struct Vector TargetPosition : 0x334;
    private struct Vector Position : 0x33c;
    private struct Vector PositionOffset : 0x34c;
    int RenderZOffset : 0x354;
    float DepthOffset : 0x358;
    int SortingLayer : 0x35c;
    private struct Vector Velocity : 0x360;
    float Friction : 0x36c;
    private float Size : 0x370;
    private struct Vector SizeMulti : 0x374;
    float Mass : 0x37c;
    float HitPoints : 0x380;
    float MaxHitPoints : 0x384;
    private float CollisionDamage : 0x388;
    private float SpeedMultiplier : 0x39c;
    private bool Invincible : 0x3b0;
    private struct Entity* Parent : 0x3bc;
    private struct Entity* Child : 0x3c0;
    private struct Entity* Target : 0x3c4;
    private struct Entity* SpawnerEntity : 0x3c8;
    private uint32_t DropSeed : 0x3dc;
    private uint32_t InitSeed : 0x3ec;
]]

ffi.cdef("struct Entity { " .. ENTITY_FIELDS .. " } : 0x410;")

ffi.cdef [[
    typedef struct Entity* EntityPtr;

    void L_Entity_Update(void*);
    void L_Entity_PostRender(void*);
    void L_Entity_Render(void*, struct Vector*);
    bool L_Entity_RenderShadowLayer(void*, struct Vector*);
    bool L_Entity_TakeDamage(void*, float, uint64_t, struct EntityRef*, int);
    void L_Entity_Kill(void*);
    void L_Entity_KillWithSource(void*, struct EntityRef*);
    void L_Entity_Remove(void*);
    int L_Entity_GetRenderZ(void*);
    void L_Entity_BloodExplode(void*);
    bool L_Entity_CanShutDoors(void*);
    bool L_Entity_IsBoss(void*);
    void L_Entity_SetCollisionDamage(void*, float);
    void L_Entity_SetColor(void*, struct Color*, int, int, bool, bool);
    void L_Entity_AddVelocity(void*, struct Vector*, bool);
    void L_Entity_SetSize(void*, float, struct Vector*, int);
    void L_Entity_SetSizeKeepingMulti(void*, float);
    bool L_Entity_TryThrow(void*, struct EntityRef*, struct Vector*, float);
    void L_Entity_TeleportToRandomPosition(void*);
    bool L_Entity_ForceCollide(void*, void*, bool);
    void L_Entity_SetVariant(void*, unsigned int);
    void L_Entity_SetParent(void*, void*);
    void L_Entity_SetChild(void*, void*);
    void L_Entity_SetTarget(void*, void*);
    void L_Entity_SetSpawnerEntity(void*, void*);
    void* L_Entity_GetMinecart(void*);
    void* L_Entity_GiveMinecart(void*, struct Vector*, struct Vector*);
    bool L_Entity_HasCommonParentWithEntity(void*, void*);
    bool L_Entity_IsEnemy(void*);
    bool L_Entity_IsActiveEnemy(void*, bool);
    bool L_Entity_IsVulnerableEnemy(void*, void*);
    bool L_Entity_IsFlying(void*);
    bool L_Entity_IsFrame(void*, int, int);
    bool L_Entity_CanDevolve(void*);
    unsigned int L_Entity_GetHitListIndex(void*);
    int L_Entity_GetFrameCount(void*);
    int L_Entity_GetBossID(void*);
    void L_Entity_RemoveStatusEffects(void*);
    void L_Entity_AddBaited(void*, struct EntityRef*, int);
    void L_Entity_AddBleeding(void*, struct EntityRef*, int);
    void L_Entity_AddMagnetized(void*, struct EntityRef*, int);
    void L_Entity_AddWeakness(void*, struct EntityRef*, int);
    void L_Entity_AddBrimstoneMark(void*, struct EntityRef*, int);
    void L_Entity_AddIce(void*, struct EntityRef*, int);
    void L_Entity_AddKnockback(void*, struct EntityRef*, struct Vector*, int, bool);
    void L_Entity_AddBurn(void*, struct EntityRef*, int, float, bool);
    void L_Entity_AddCharmed(void*, struct EntityRef*, int, bool, bool);
    void L_Entity_AddConfusion(void*, struct EntityRef*, int, bool);
    void L_Entity_AddFear(void*, struct EntityRef*, int, bool);
    void L_Entity_AddFreeze(void*, struct EntityRef*, int, bool);
    void L_Entity_AddMidasFreeze(void*, struct EntityRef*, int, bool);
    void L_Entity_AddPoison(void*, struct EntityRef*, int, float, bool);
    void L_Entity_AddShrink(void*, struct EntityRef*, int, bool, bool);
    void L_Entity_AddSlowing(void*, struct EntityRef*, int, float, struct Color*, bool);
    unsigned int L_Entity_ComputeStatusEffectDuration(void*, int, struct EntityRef*);
    bool L_Entity_IgnoreEffectFromFriendly(void*, struct EntityRef*);
    void L_Entity_CopyStatusEffects(void*, void*, bool);
    unsigned int L_Entity_GetColorParamsCount(void*);
    struct ColorParams* L_Entity_GetColorParam(void*, unsigned int);
    void L_Entity_SetColorParams(void*, struct ColorParams*, unsigned int);
    void L_Entity_GetNullOffset(void*, const char*, struct Vector*);
    void L_Entity_GetNullCapsule(void*, const char*, struct Capsule*);
    void L_Entity_GetCollisionCapsule(void*, struct Vector*, struct Capsule*);
    void L_Entity_GetPredictedTargetPosition(void*, void*, float, struct Vector*);
    void L_Entity_SpawnWaterImpactEffects(struct Vector*, struct Vector*, float);
    struct Sprite* L_Entity_GetSprite(void*);
    struct RNG* L_Entity_GetDropRNG(void*);
    struct Shape* L_Entity_GetDebugShape(void*, bool);
    struct EntityConfigEntity* L_Entity_GetEntityConfigEntity(void*);
    void* L_Entity_SpawnBloodEffect(void*, int, struct Vector*, struct Vector*, struct Color*, struct Vector*);
    void* L_Entity_MakeBloodPoof(void*, struct Vector*, struct Color*, float);
    void* L_Entity_MakeGroundPoof(void*, struct Vector*, struct Color*, float);
    unsigned int L_Entity_GetWaterClipFlags(void*);
    void L_Entity_SetWaterClipFlags(void*, uint32_t);
    void L_Entity_ResetWaterClipFlags(void*);
    void* L_Entity_ToPlayer(void*);
    void* L_Entity_ToNPC(void*);
    void* L_Entity_ToFamiliar(void*);
    void* L_Entity_ToPickup(void*);
    void* L_Entity_ToProjectile(void*);
    void* L_Entity_FireSplitTear(void*, struct Vector*, struct Vector*, float, float, int, int, const char*);
    bool L_Entity_GetMinimapIcon(void*, struct MinimapIcon*);
    bool L_Entity_GetMinimapIconOverride(void*, struct MinimapIcon*);
    bool L_Entity_SetMinimapIconOverride(void*, const char*, int, const char*, int, const char*);
    void L_Entity_ClearMinimapIconOverride(void*);
    void L_Entity_HideMinimapIcon(void*);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local getprivate = ffi.getprivate
local SelfError = ffichecks.selferror
local pcall = pcall
local error = error
local type = type
local math_max = math.max
local GetModId = _CBindings.GetModId

ffi.reentrant(repentogon.L_Entity_Update)
ffi.reentrant(repentogon.L_Entity_TakeDamage)
ffi.reentrant(repentogon.L_Entity_Kill)
ffi.reentrant(repentogon.L_Entity_KillWithSource)
ffi.reentrant(repentogon.L_Entity_Remove)
ffi.reentrant(repentogon.L_Entity_BloodExplode)
ffi.reentrant(repentogon.L_Entity_SpawnWaterImpactEffects)
ffi.reentrant(repentogon.L_Entity_AddBleeding)
ffi.reentrant(repentogon.L_Entity_AddBaited)
ffi.reentrant(repentogon.L_Entity_AddMagnetized)
ffi.reentrant(repentogon.L_Entity_AddWeakness)
ffi.reentrant(repentogon.L_Entity_AddBrimstoneMark)
ffi.reentrant(repentogon.L_Entity_AddIce)
ffi.reentrant(repentogon.L_Entity_AddKnockback)
ffi.reentrant(repentogon.L_Entity_AddBurn)
ffi.reentrant(repentogon.L_Entity_AddCharmed)
ffi.reentrant(repentogon.L_Entity_AddConfusion)
ffi.reentrant(repentogon.L_Entity_AddFear)
ffi.reentrant(repentogon.L_Entity_AddFreeze)
ffi.reentrant(repentogon.L_Entity_AddMidasFreeze)
ffi.reentrant(repentogon.L_Entity_AddPoison)
ffi.reentrant(repentogon.L_Entity_AddShrink)
ffi.reentrant(repentogon.L_Entity_AddSlowing)
ffi.reentrant(repentogon.L_Entity_FireSplitTear)
ffi.reentrant(repentogon.L_Entity_ForceCollide)
ffi.reentrant(repentogon.L_Entity_GetHitListIndex)
ffi.reentrant(repentogon.L_Entity_GiveMinecart)
ffi.reentrant(repentogon.L_Entity_MakeBloodPoof)
ffi.reentrant(repentogon.L_Entity_MakeGroundPoof)
ffi.reentrant(repentogon.L_Entity_SetColor)
ffi.reentrant(repentogon.L_Entity_SpawnBloodEffect)
ffi.reentrant(repentogon.L_Entity_TeleportToRandomPosition)
ffi.reentrant(repentogon.L_Entity_TryThrow)

local EntityToPointer = ffichecks.entitytopointer
local PointerToEntity = ffichecks.pointertoentity
local PointerToPlayer = ffichecks.pointertoplayer
local PointerToNPC = ffichecks.pointertonpc
local uintptrType = ffi.typeof("uintptr_t")
local projectileType

-- 64 bit values are numbers while they are exact, and int64_t after that
local MAX_EXACT = 9007199254740992LL
local function Flags64(value)
    local signed = ffi.cast("int64_t", value)
    if signed >= -MAX_EXACT and signed <= MAX_EXACT then
        local result = tonumber(signed) return result
    end
    return signed
end

local function CopyStruct(ctype, reference)
    local copy = ffi.new(ctype)
    ffi.copy(copy, reference, ffi.sizeof(ctype))
    return copy
end

local function CheckSelf(self)
    if not pcall(getprivate, self, "AccumulatedDamage") then
        SelfError("Entity", self)
    end
    return self
end

local GetField = ffichecks.fieldgetter("Entity")

local function GettersFor(name)
    local function Getter(field)
        return function(self)
            local ok, result = pcall(getprivate, self, field)
            if not ok then
                SelfError(name, self)
            end
            return result
        end
    end

    local function VectorGetter(field)
        return function(self)
            local ok, vector = pcall(getprivate, self, field)
            if not ok then
                SelfError(name, self)
            end
            return Vector(vector.X, vector.Y)
        end
    end

    return Getter, VectorGetter
end

local Getter, VectorGetter = GettersFor("Entity")
local VectorReferenceGetter = Getter
local EntityGetter = Getter

local function VectorSetter(field)
    return function(self, value)
        ffichecks.checkcdata(1, value, "Vector")
        ffi.setprivate(self, field, value)
    end
end

local function IntegerSetter(field)
    return function(self, value)
        value = ffichecks.checkinteger(1, value)
        ffi.setprivate(self, field, value)
    end
end

local function NumberSetter(field)
    return function(self, value)
        value = ffichecks.checknumber(1, value)
        ffi.setprivate(self, field, value)
    end
end

local function BooleanSetter(field)
    return function(self, value)
        value = ffichecks.checkboolean(1, value)
        ffi.setprivate(self, field, value)
    end
end

local getters = {
    Type = Getter("Type"),
    Variant = Getter("Variant"),
    Index = Getter("Index"),
    SpawnGridIndex = Getter("SpawnGridIndex"),
    InitSeed = Getter("InitSeed"),
    DropSeed = Getter("DropSeed"),
    FrameCount = function(self)
        local result = repentogon.L_Entity_GetFrameCount(CheckSelf(self)) return result
    end,
    Position = VectorGetter("Position"),
    Velocity = VectorGetter("Velocity"),
    SizeMulti = VectorGetter("SizeMulti"),
    PositionOffset = VectorReferenceGetter("PositionOffset"),
    SpriteOffset = VectorReferenceGetter("SpriteOffset"),
    SpriteScale = VectorReferenceGetter("SpriteScale"),
    TargetPosition = VectorReferenceGetter("TargetPosition"),
    Color = function(self)
        return CopyStruct("struct Color", GetField(self, "Color"))
    end,
    SplatColor = Getter("SplatColor"),
    Visible = Getter("Visible"),
    FlipX = Getter("FlipX"),
    Size = Getter("Size"),
    CollisionDamage = Getter("CollisionDamage"),
    Parent = EntityGetter("Parent"),
    Child = EntityGetter("Child"),
    Target = EntityGetter("Target"),
    SpawnerEntity = EntityGetter("SpawnerEntity"),
}

local setters = {
    Variant = function(self, value)
        value = ffichecks.checkinteger(1, value)
        repentogon.L_Entity_SetVariant(CheckSelf(self), value)
    end,
    Position = VectorSetter("Position"),
    Velocity = VectorSetter("Velocity"),
    SizeMulti = VectorSetter("SizeMulti"),
    PositionOffset = VectorSetter("PositionOffset"),
    SpriteOffset = VectorSetter("SpriteOffset"),
    SpriteScale = VectorSetter("SpriteScale"),
    TargetPosition = VectorSetter("TargetPosition"),
    Color = function(self, value)
        ffichecks.checkcdata(1, value, "Color")
        repentogon.L_Entity_SetColor(CheckSelf(self), value, -1, 255, false, true)
    end,
    SplatColor = function(self, value)
        ffichecks.checkcdata(1, value, "Color")
        ffi.setprivate(self, "SplatColor", value)
    end,
    Visible = function(self, value)
        ffi.setprivate(self, "Visible", not not value)
    end,
    FlipX = function(self, value)
        ffi.setprivate(self, "FlipX", not not value)
    end,
    Size = function(self, value)
        value = ffichecks.checknumber(1, value)
        repentogon.L_Entity_SetSizeKeepingMulti(CheckSelf(self), value)
    end,
    CollisionDamage = function(self, value)
        value = ffichecks.checknumber(1, value)
        repentogon.L_Entity_SetCollisionDamage(CheckSelf(self), value)
    end,
    Parent = function(self, value)
        repentogon.L_Entity_SetParent(CheckSelf(self), EntityToPointer(value))
    end,
    Child = function(self, value)
        repentogon.L_Entity_SetChild(CheckSelf(self), EntityToPointer(value))
    end,
    Target = function(self, value)
        repentogon.L_Entity_SetTarget(CheckSelf(self), EntityToPointer(value))
    end,
    SpawnerEntity = function(self, value)
        repentogon.L_Entity_SetSpawnerEntity(CheckSelf(self), EntityToPointer(value))
    end,
}

local methods = {}

local COUNTERS = {
    { "FireDamageCooldown", "FireDamageCooldown" },
    { "FreezeCountdown", "FreezeCountdown" },
    { "PoisonCountdown", "PoisonCountdown" },
    { "SlowingCountdown", "SlowingCountdown" },
    { "CharmedCountdown", "CharmedCountdown" },
    { "ConfusionCountdown", "ConfusionCountdown" },
    { "MidasFreezeCountdown", "MidasFreezeCountdown" },
    { "FearCountdown", "FearCountdown" },
    { "BurnCountdown", "BurnCountdown" },
    { "ShrinkCountdown", "ShrinkCountdown" },
    { "BleedingCountdown", "BleedingCountdown" },
    { "MagnetizedCountdown", "MagnetizedCountdown" },
    { "BaitedCountdown", "BaitedCountdown" },
    { "KnockbackCountdown", "KnockbackCountdown" },
    { "WeaknessCountdown", "WeaknessCountdown" },
    { "IceCountdown", "IceCountdown" },
    { "BrimstoneMarkCountdown", "BrimstoneMarkCountdown" },
    { "PoisonDamageTimer", "PoisonDamageTimer" },
    { "BurnDamageTimer", "BurnDamageTimer" },
    { "BossStatusEffectCooldown", "BossStatusEffectCooldown" },
    { "PauseTime", "PauseTime" },
}
for _, counter in ipairs(COUNTERS) do
    local field = counter[2]
    methods["Get" .. counter[1]] = Getter(field)
    methods["Set" .. counter[1]] = IntegerSetter(field)
end

local NUMBERS = {
    { "PoisonDamage", "PoisonDamage" },
    { "BurnDamage", "BurnDamage" },
    { "SpeedMultiplier", "SpeedMultiplier" },
    { "ShadowSize", "ShadowSize" },
}
for _, number in ipairs(NUMBERS) do
    local field = number[2]
    methods["Get" .. number[1]] = Getter(field)
    methods["Set" .. number[1]] = NumberSetter(field)
end

local function DurationEffect(export)
    return function(self, source, duration)
        ffichecks.checkcdata(1, source, "EntityRef")
        duration = ffichecks.checkinteger(2, duration)
        export(CheckSelf(self), source, duration)
    end
end

local function BossEffect(export, bossDefault)
    return function(self, source, duration, ignoreBosses)
        ffichecks.checkcdata(1, source, "EntityRef")
        duration = ffichecks.checkinteger(2, duration)
        export(CheckSelf(self), source, duration, ffichecks.optboolean(ignoreBosses, bossDefault))
    end
end

local function TwoBoolEffect(export)
    return function(self, source, duration, ignoreBosses, extra)
        ffichecks.checkcdata(1, source, "EntityRef")
        duration = ffichecks.checkinteger(2, duration)
        export(CheckSelf(self), source, duration, ffichecks.optboolean(ignoreBosses, false), ffichecks.optboolean(extra, false))
    end
end

local function DamageEffect(export, bossDefault)
    return function(self, source, duration, damage, ignoreBosses)
        ffichecks.checkcdata(1, source, "EntityRef")
        duration = ffichecks.checkinteger(2, duration)
        damage = ffichecks.checknumber(3, damage)
        export(CheckSelf(self), source, duration, damage, ffichecks.optboolean(ignoreBosses, bossDefault))
    end
end

local function VoidMethod(export)
    return function(self)
        export(CheckSelf(self))
    end
end

local function BoolMethod(export)
    return function(self)
        return export(CheckSelf(self))
    end
end

local function EntityResult(pointer)
    if pointer == nil then
        return nil
    end
    return PointerToEntity(pointer)
end

local TYPE_PLAYER = 1
local TYPE_TEAR = 2
local TYPE_FAMILIAR = 3
local TYPE_BOMB = 4
local TYPE_PICKUP = 5
local TYPE_SLOT = 6
local TYPE_LASER = 7
local TYPE_KNIFE = 8
local TYPE_EFFECT = 1000

local classTypes = {}

local function ToClass(self, wantedType)
    if ffi.getprivate(CheckSelf(self), "Type") ~= wantedType then
        return nil
    end
    local result = ffi.cast(classTypes[wantedType], self) return result
end

local function EffectResult(pointer)
    if pointer == nil then
        return nil
    end
    local result = ffi.cast(classTypes[TYPE_EFFECT], pointer) return result
end

local function Methods(table)
    for name, fn in pairs(table) do
        methods[name] = fn
    end
end

Methods {
    AddBaited = DurationEffect(repentogon.L_Entity_AddBaited),
    AddBleeding = DurationEffect(repentogon.L_Entity_AddBleeding),
    AddBrimstoneMark = DurationEffect(repentogon.L_Entity_AddBrimstoneMark),
    AddBurn = DamageEffect(repentogon.L_Entity_AddBurn, false),
    AddCharmed = TwoBoolEffect(repentogon.L_Entity_AddCharmed),
    AddConfusion = BossEffect(repentogon.L_Entity_AddConfusion, false),
    AddEntityFlags = function(self, flags)
        flags = ffichecks.checkinteger64(1, flags)
        ffi.setprivate(self, "EntityFlags", GetField(self, "EntityFlags") | flags)
    end,
    AddFear = BossEffect(repentogon.L_Entity_AddFear, false),
    AddFreeze = BossEffect(repentogon.L_Entity_AddFreeze, false),
    AddHealth = function(self, amount)
        amount = ffichecks.checknumber(1, amount)
        local sum = self.HitPoints + amount
        local max = self.MaxHitPoints
        if max <= sum then
            self.HitPoints = max
        else
            self.HitPoints = sum
        end
    end,
    AddIce = DurationEffect(repentogon.L_Entity_AddIce),
    AddKnockback = function(self, source, pushDirection, duration, takeImpactDamage)
        ffichecks.checkcdata(1, source, "EntityRef")
        ffichecks.checkcdata(2, pushDirection, "Vector")
        duration = ffichecks.checkinteger(3, duration)
        takeImpactDamage = ffichecks.checkboolean(4, takeImpactDamage)
        repentogon.L_Entity_AddKnockback(CheckSelf(self), source, pushDirection, duration, takeImpactDamage)
    end,
    AddMagnetized = DurationEffect(repentogon.L_Entity_AddMagnetized),
    AddMidasFreeze = BossEffect(repentogon.L_Entity_AddMidasFreeze, false),
    AddPoison = DamageEffect(repentogon.L_Entity_AddPoison, false),
    AddShrink = TwoBoolEffect(repentogon.L_Entity_AddShrink),
    AddSlowing = function(self, source, duration, amount, color, ignoreBosses)
        ffichecks.checkcdata(1, source, "EntityRef")
        duration = ffichecks.checkinteger(2, duration)
        amount = ffichecks.checknumber(3, amount)
        ffichecks.checkcdata(4, color, "Color")
        repentogon.L_Entity_AddSlowing(CheckSelf(self), source, duration, amount, color, ffichecks.optboolean(ignoreBosses, false))
    end,
    AddVelocity = function(self, velocity, ignoreTimeScale)
        ffichecks.checkcdata(1, velocity, "Vector")
        repentogon.L_Entity_AddVelocity(CheckSelf(self), velocity, not not ignoreTimeScale)
    end,
    AddWeakness = DurationEffect(repentogon.L_Entity_AddWeakness),
    BloodExplode = VoidMethod(repentogon.L_Entity_BloodExplode),
    CanDevolve = BoolMethod(repentogon.L_Entity_CanDevolve),
    CanShutDoors = BoolMethod(repentogon.L_Entity_CanShutDoors),
    ClearEntityFlags = function(self, flags)
        flags = ffichecks.checkinteger64(1, flags)
        ffi.setprivate(self, "EntityFlags", GetField(self, "EntityFlags") & ~ffi.cast("uint64_t", flags))
    end,
    CollidesWithGrid = Getter("CollidesWithGrid"),
    ComputeStatusEffectDuration = function(self, initial, source)
        initial = ffichecks.checkinteger(1, initial)
        ffichecks.checkcdata(2, source, "EntityRef")
        local result = repentogon.L_Entity_ComputeStatusEffectDuration(CheckSelf(self), initial, source) return result
    end,
    CopyStatusEffects = function(self, other, overwrite)
        repentogon.L_Entity_CopyStatusEffects(CheckSelf(self), EntityToPointer(other), ffichecks.optboolean(overwrite, false))
    end,
    Die = function(self)
        ffi.setprivate(CheckSelf(self), "Dead", true)
    end,
    Exists = Getter("Exists"),
    ForceCollide = function(self, collider, low)
        low = ffichecks.checkboolean(2, low)
        local result = repentogon.L_Entity_ForceCollide(CheckSelf(self), ffichecks.checkentity(1, collider), low) return result
    end,
    GetBossID = function(self)
        local result = repentogon.L_Entity_GetBossID(CheckSelf(self)) return result
    end,
    GetCollisionCapsule = function(self, offset)
        ffichecks.checkcdata(1, offset, "Vector", true)
        local capsule = Capsule()
        repentogon.L_Entity_GetCollisionCapsule(CheckSelf(self), offset or Vector(0, 0), capsule)
        return capsule
    end,
    GetColor = Getter("SpriteColor"),
    GetColorParams = function(self)
        local result = {}
        for i = 0, repentogon.L_Entity_GetColorParamsCount(CheckSelf(self)) - 1 do
            result[i + 1] = CopyStruct("struct ColorParams", repentogon.L_Entity_GetColorParam(CheckSelf(self), i))
        end
        return result
    end,
    GetDamageCountdown = Getter("DamageCountdown"),
    GetData = function(self)
        return _GetEntityData(self)
    end,
    GetDebugShape = function(self, unk)
        unk = ffichecks.checkboolean(1, unk)
        local result = repentogon.L_Entity_GetDebugShape(CheckSelf(self), unk) return result
    end,
    GetDropRNG = function(self)
        local result = repentogon.L_Entity_GetDropRNG(CheckSelf(self)) return result
    end,
    GetEntityConfigEntity = function(self)
        local result = repentogon.L_Entity_GetEntityConfigEntity(CheckSelf(self)) return result
    end,
    GetEntityFlags = function(self)
        return Flags64(GetField(self, "EntityFlags"))
    end,
    GetHitListIndex = function(self)
        local result = repentogon.L_Entity_GetHitListIndex(CheckSelf(self)) return result
    end,
    GetLastChild = function(self)
        local entity = self
        while entity.Child ~= nil do
            entity = entity.Child
        end
        return entity
    end,
    GetLastParent = function(self)
        local entity = self
        while entity.Parent ~= nil do
            entity = entity.Parent
        end
        return entity
    end,
    GetMinecart = function(self)
        local minecart = repentogon.L_Entity_GetMinecart(CheckSelf(self))
        if minecart == nil then
            return nil
        end
        if repentogon.L_Entity_ToNPC(minecart) ~= nil then
            return PointerToNPC(minecart)
        end
        return PointerToEntity(minecart)
    end,
    GetNullCapsule = function(self, nullLayerName)
        nullLayerName = ffichecks.checkstring(1, nullLayerName)
        local capsule = Capsule()
        repentogon.L_Entity_GetNullCapsule(CheckSelf(self), nullLayerName, capsule)
        return capsule
    end,
    GetNullOffset = function(self, nullLayerName)
        nullLayerName = ffichecks.checkstring(1, nullLayerName)
        local offset = Vector(0, 0)
        repentogon.L_Entity_GetNullOffset(CheckSelf(self), nullLayerName, offset)
        return offset
    end,
    GetPosVel = function(self)
        local result = ffi.new("struct PosVel")
        ffi.setprivate(result, "Position", GetField(self, "Position"))
        ffi.setprivate(result, "Velocity", GetField(self, "Velocity"))
        return result
    end,
    GetPredictedTargetPosition = function(self, target, delay)
        delay = ffichecks.checknumber(2, delay)
        local result = Vector(0, 0)
        repentogon.L_Entity_GetPredictedTargetPosition(CheckSelf(self), ffichecks.checkentity(1, target), delay, result)
        return result
    end,
    GetKnockbackDirection = function(self)
        local direction = GetField(self, "KnockbackDirection")
        return Vector(direction.X, direction.Y)
    end,
    GetSprite = function(self)
        local result = repentogon.L_Entity_GetSprite(CheckSelf(self)) return result
    end,
    GetType = Getter("Type"),
    GetWaterClipFlags = function(self)
        local result = repentogon.L_Entity_GetWaterClipFlags(CheckSelf(self)) return result
    end,
    GiveMinecart = function(self, ...)
        local count = select("#", ...)
        if count ~= 2 then
            error(string.format("Expected two parameters, got %d\n", count), 2)
        end
        local position, velocity = ...
        ffichecks.checkcdata(1, position, "Vector")
        ffichecks.checkcdata(2, velocity, "Vector")
        return PointerToNPC(repentogon.L_Entity_GiveMinecart(CheckSelf(self), position, velocity))
    end,
    HasCommonParentWithEntity = function(self, other)
        local result = repentogon.L_Entity_HasCommonParentWithEntity(CheckSelf(self), EntityToPointer(other)) return result
    end,
    HasEntityFlags = function(self, flags)
        flags = ffichecks.checkinteger64(1, flags)
        return (GetField(self, "EntityFlags") & ffi.cast("uint64_t", flags)) ~= 0
    end,
    HasFullHealth = function(self)
        return self.HitPoints >= self.MaxHitPoints
    end,
    HasMortalDamage = function(self)
        return GetField(self, "AccumulatedDamage") >= self.HitPoints
    end,
    IgnoreEffectFromFriendly = function(self, source)
        ffichecks.checkcdata(1, source, "EntityRef")
        local result = repentogon.L_Entity_IgnoreEffectFromFriendly(CheckSelf(self), source) return result
    end,
    IsActiveEnemy = function(self, includeDead)
        local result = repentogon.L_Entity_IsActiveEnemy(CheckSelf(self), ffichecks.optboolean(includeDead, false)) return result
    end,
    IsBoss = BoolMethod(repentogon.L_Entity_IsBoss),
    IsDead = Getter("Dead"),
    IsEnemy = BoolMethod(repentogon.L_Entity_IsEnemy),
    IsFlying = BoolMethod(repentogon.L_Entity_IsFlying),
    IsFrame = function(self, frame, offset)
        frame = ffichecks.checkinteger(1, frame)
        offset = ffichecks.checkinteger(2, offset)
        local result = repentogon.L_Entity_IsFrame(CheckSelf(self), frame, offset) return result
    end,
    IsInvincible = Getter("Invincible"),
    IsVisible = Getter("Visible"),
    IsVulnerableEnemy = function(self, source)
        local result = repentogon.L_Entity_IsVulnerableEnemy(CheckSelf(self), EntityToPointer(source)) return result
    end,
    Kill = VoidMethod(repentogon.L_Entity_Kill),
    KillWithSource = function(self, source)
        ffichecks.checkcdata(1, source, "EntityRef")
        repentogon.L_Entity_KillWithSource(CheckSelf(self), source)
    end,
    MakeBloodPoof = function(self, position, color, scale)
        ffichecks.checkcdata(1, position, "Vector", true)
        ffichecks.checkcdata(2, color, "Color", true)
        return EffectResult(repentogon.L_Entity_MakeBloodPoof(CheckSelf(self), position, color, ffichecks.optnumber(scale, 1.0)))
    end,
    MakeGroundPoof = function(self, position, color, scale)
        ffichecks.checkcdata(1, position, "Vector", true)
        ffichecks.checkcdata(2, color, "Color", true)
        return EffectResult(repentogon.L_Entity_MakeGroundPoof(CheckSelf(self), position, color, ffichecks.optnumber(scale, 1.0)))
    end,
    MultiplyFriction = function(self, value)
        value = ffichecks.checknumber(1, value)
        self.Friction = self.Friction * value
    end,
    PostRender = VoidMethod(repentogon.L_Entity_PostRender),
    Remove = VoidMethod(repentogon.L_Entity_Remove),
    RemoveStatusEffects = VoidMethod(repentogon.L_Entity_RemoveStatusEffects),
    Render = function(self, offset)
        ffichecks.checkcdata(1, offset, "Vector")
        repentogon.L_Entity_Render(CheckSelf(self), offset)
    end,
    RenderShadowLayer = function(self, offset)
        ffichecks.checkcdata(1, offset, "Vector")
        local result = repentogon.L_Entity_RenderShadowLayer(CheckSelf(self), offset) return result
    end,
    ResetWaterClipFlags = VoidMethod(repentogon.L_Entity_ResetWaterClipFlags),
    SetColor = function(self, color, duration, priority, fadeout, share)
        ffichecks.checkcdata(1, color, "Color")
        duration = ffichecks.checkinteger(2, duration)
        priority = ffichecks.checkinteger(3, priority)
        fadeout = ffichecks.checkboolean(4, fadeout)
        share = ffichecks.checkboolean(5, share)
        repentogon.L_Entity_SetColor(CheckSelf(self), color, duration, priority, fadeout, share)
    end,
    SetColorParams = function(self, params)
        ffichecks.checktable(1, params)
        local count = #params
        if not (count >= 0) then
            count = 0
        end
        local list = ffi.new("struct ColorParams[?]", math_max(count, 1))
        for i = 1, count do
            ffichecks.checkcdata(1, params[i], "ColorParams")
            list[i - 1] = params[i]
        end
        repentogon.L_Entity_SetColorParams(CheckSelf(self), list, count)
    end,
    SetDamageCountdown = function(self, countdown)
        countdown = ffichecks.checkinteger(1, countdown)
        if countdown < 0 then
            countdown = 0
        end
        ffi.setprivate(self, "DamageCountdown", countdown)
    end,
    SetDead = function(self, dead)
        ffi.setprivate(self, "Dead", ffichecks.checkboolean(1, dead))
    end,
    SetInvincible = function(self, invincible)
        ffi.setprivate(self, "Invincible", ffichecks.checkboolean(1, invincible))
    end,
    SetKnockbackDirection = function(self, direction)
        ffichecks.checkcdata(1, direction, "Vector")
        ffi.setprivate(self, "KnockbackDirection", direction)
    end,
    SetSize = function(self, size, sizeMulti, numGridCollisionPoints)
        size = ffichecks.checknumber(1, size)
        ffichecks.checkcdata(2, sizeMulti, "Vector")
        numGridCollisionPoints = ffichecks.checkinteger(3, numGridCollisionPoints)
        repentogon.L_Entity_SetSize(CheckSelf(self), size, sizeMulti, numGridCollisionPoints)
    end,
    SetSpriteFrame = function(self, animation, frame)
        animation = ffichecks.checkstring(1, animation)
        frame = ffichecks.checkinteger(2, frame)
        repentogon.L_Entity_GetSprite(CheckSelf(self)):SetFrame(animation, frame)
    end,
    SetSpriteOverlayFrame = function(self, animation, frame)
        animation = ffichecks.checkstring(1, animation)
        frame = ffichecks.checkinteger(2, frame)
        repentogon.L_Entity_GetSprite(CheckSelf(self)):SetOverlayFrame(animation, frame)
    end,
    SetWaterClipFlags = function(self, flags)
        flags = ffichecks.checkinteger(1, flags)
        repentogon.L_Entity_SetWaterClipFlags(CheckSelf(self), flags)
    end,
    SpawnBloodEffect = function(self, subtype, position, offset, color, velocity)
        subtype = ffichecks.optnumber(subtype, 0)
        ffichecks.checkcdata(2, position, "Vector", true)
        ffichecks.checkcdata(3, offset, "Vector", true)
        ffichecks.checkcdata(4, color, "Color", true)
        ffichecks.checkcdata(5, velocity, "Vector", true)
        return EffectResult(repentogon.L_Entity_SpawnBloodEffect(CheckSelf(self), subtype, position, offset, color, velocity))
    end,
    SpawnWaterImpactEffects = function(self, position, velocity, scale)
        ffichecks.checkcdata(1, position, "Vector")
        ffichecks.checkcdata(2, velocity, "Vector", true)
        scale = ffichecks.checknumber(3, scale)
        repentogon.L_Entity_SpawnWaterImpactEffects(position, velocity or Vector(0, 0), scale)
    end,
    TakeDamage = function(self, damage, flags, source, damageCountdown)
        damage = ffichecks.checknumber(1, damage)
        flags = ffichecks.checkinteger64(2, flags)
        ffichecks.checkcdata(3, source, "EntityRef")
        damageCountdown = ffichecks.checkinteger(4, damageCountdown)
        local result = repentogon.L_Entity_TakeDamage(CheckSelf(self), damage, flags, source, damageCountdown) return result
    end,
    TeleportToRandomPosition = VoidMethod(repentogon.L_Entity_TeleportToRandomPosition),
    ToBomb = function(self)
        return ToClass(self, TYPE_BOMB)
    end,
    ToEffect = function(self)
        return ToClass(self, TYPE_EFFECT)
    end,
    ToFamiliar = function(self)
        return ToClass(self, TYPE_FAMILIAR)
    end,
    ToKnife = function(self)
        return ToClass(self, TYPE_KNIFE)
    end,
    ToLaser = function(self)
        return ToClass(self, TYPE_LASER)
    end,
    ToNPC = function(self)
        local entityType = ffi.getprivate(CheckSelf(self), "Type")
        if entityType < 10 or entityType == TYPE_EFFECT then
            return nil
        end
        local npc = repentogon.L_Entity_ToNPC(self)
        if npc == nil then
            return nil
        end
        return PointerToNPC(npc)
    end,
    ToPickup = function(self)
        return ToClass(self, TYPE_PICKUP)
    end,
    ToPlayer = function(self)
        local player = repentogon.L_Entity_ToPlayer(CheckSelf(self))
        if player == nil then
            return nil
        end
        return PointerToPlayer(player)
    end,
    ToProjectile = function(self)
        local projectile = repentogon.L_Entity_ToProjectile(CheckSelf(self))
        if projectile == nil then
            return nil
        end
        local result = ffi.cast(projectileType, projectile) return result
    end,
    ToSlot = function(self)
        return ToClass(self, TYPE_SLOT)
    end,
    ToTear = function(self)
        return ToClass(self, TYPE_TEAR)
    end,
    TryThrow = function(self, source, direction, force)
        ffichecks.checkcdata(1, source, "EntityRef")
        ffichecks.checkcdata(2, direction, "Vector")
        force = ffichecks.checknumber(3, force)
        local result = repentogon.L_Entity_TryThrow(CheckSelf(self), source, direction, force) return result
    end,
    Update = VoidMethod(repentogon.L_Entity_Update),

    GetMinimapIcon = function(self)
        local icon = ffi.new("struct MinimapIcon")
        if repentogon.L_Entity_GetMinimapIcon(CheckSelf(self), icon) then
            return icon
        end
    end,
    GetMinimapIconOverride = function(self)
        local icon = ffi.new("struct MinimapIcon")
        if repentogon.L_Entity_GetMinimapIconOverride(CheckSelf(self), icon) then
            return icon
        end
    end,
    SetMinimapIconOverride = function(self, group, priority, anim, frame, mod)
        group = ffichecks.checkstring(1, group)
        priority = ffichecks.checkinteger(2, priority)
        anim = ffichecks.checkstring(3, anim)
        if anim == "" then
            ffichecks.argerror(3, "Animation name must be non-empty")
        end
        frame = ffichecks.checkinteger(4, frame)
        if frame < 0 then
            ffichecks.argerror(4, "Invalid animation frame")
        end
        local modid = nil
        if type(mod) == "table" then
            modid = GetModId(mod)
        elseif mod then
            ffichecks.argerror(5, "Expected a Mod Reference table, got " .. type(mod))
        end
        if not repentogon.L_Entity_SetMinimapIconOverride(CheckSelf(self), group, priority, anim, frame, modid) then
            error("Failed to load icon\n", 2)
        end
    end,
    ClearMinimapIconOverride = function(self)
        repentogon.L_Entity_ClearMinimapIconOverride(CheckSelf(self))
    end,
    HideMinimapIcon = function(self)
        repentogon.L_Entity_HideMinimapIcon(CheckSelf(self))
    end,
}

local Entity = {}

function Entity.SetProjectileType(ctype)
    projectileType = ctype
end

function Entity.SetClassType(entityType, ctype)
    classTypes[entityType] = ctype
end

local function FireSplitTear(self, position, velocity, damageMultiplier, sizeMultiplier, variant, splitType)
    ffichecks.checkcdata(1, position, "Vector")
    ffichecks.checkcdata(2, velocity, "Vector")
    damageMultiplier = ffichecks.optnumber(damageMultiplier, 0.5)
    sizeMultiplier = ffichecks.optnumber(sizeMultiplier, 0.6)
    if variant == nil then
        variant = 0
    else
        variant = ffichecks.checkinteger(5, variant)
    end

    local splitTypeId, splitTypeName = 0, nil
    if splitType ~= nil then
        if type(splitType) == "number" then
            splitType = ffichecks.checkinteger(6, splitType)
            splitTypeId = splitType
        else
            splitTypeName = ffichecks.checkstring(6, splitType)
        end
    end

    local tear = repentogon.L_Entity_FireSplitTear(CheckSelf(self), position, velocity, damageMultiplier, sizeMultiplier, variant, splitTypeId, splitTypeName)
    if tear == nil then
        return nil
    end
    local result = ffi.cast(classTypes[TYPE_TEAR], tear) return result
end

Entity.Helpers = {
    CheckSelf = CheckSelf,
    FireSplitTear = FireSplitTear,
    Flags64 = Flags64,
    CopyStruct = CopyStruct,
    Getter = Getter,
    VectorGetter = VectorGetter,
    VectorSetter = VectorSetter,
    BooleanSetter = BooleanSetter,
    EntityGetter = EntityGetter,
}

function Entity.HelpersFor(name)
    local Getter, VectorGetter = GettersFor(name)
    return setmetatable({
        GetField = ffichecks.fieldgetter(name),
        Getter = Getter,
        VectorGetter = VectorGetter,
        EntityGetter = Getter,
    }, { __index = Entity.Helpers })
end

Entity.Fields = ENTITY_FIELDS
Entity.Getters = getters
Entity.Setters = setters
Entity.Methods = methods

-- parent is the metatable of the class being extended, which is Entity's by default
function Entity.Inherit(typeName, ownMethods, ownGetters, ownSetters, parent)
    local parentGetters = parent and parent.__propget or getters
    local parentSetters = parent and parent.__propset or setters
    local classGetters = ownGetters == getters and getters or setmetatable(ownGetters or {}, { __index = parentGetters })
    local classSetters = ownSetters == setters and setters or setmetatable(ownSetters or {}, { __index = parentSetters })
    local class = ownMethods == methods and methods or setmetatable(ownMethods or {}, { __index = parent or methods })

    class.__type = typeName
    class.__index = function(self, key)
        local getter = classGetters[key]
        if getter then
            return getter(self)
        end
        return class[key]
    end
    class.__newindex = function(self, key, value)
        local setter = classSetters[key]
        if setter then
            return setter(self, value)
        end
        error(string.format("cannot set '%s'", tostring(key)))
    end
    class.__propget = classGetters
    class.__propset = classSetters
    return class
end

local EntityMT = Entity.Inherit("Entity", methods, getters, setters)
local EntityT = ffi.metatype("struct Entity", EntityMT)

Entity.Class = setmetatable({}, { __class = EntityMT })

_G.Entity = Entity.Class

return Entity
