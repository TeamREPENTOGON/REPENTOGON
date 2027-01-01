ffi.cdef [[
    struct RoomDescriptorDoors {
        private int Slots[8];
    };

    struct RoomDescriptor {
        int GridIndex : 0x0;
        int SafeGridIndex : 0x4;
        int ListIndex : 0x8;
        private int Dimension : 0xc;
        struct RoomConfigRoom* Data : 0x10;
        struct RoomConfigRoom* OverrideData : 0x14;
        int AllowedDoors : 0x18;
        private struct RoomDescriptorDoors Doors : 0x1c;
        unsigned int DisplayFlags : 0x3c;
        unsigned int VisitedCount : 0x40;
        unsigned int Flags : 0x44;
        uint16_t ClearCount : 0x4a;
        int16_t PoopCount : 0x50;
        private int16_t TaintedKeeperCoinSpawns : 0x52;
        int PitsCount : 0x54;
        unsigned int DecorationSeed : 0x58;
        unsigned int SpawnSeed : 0x5c;
        unsigned int AwardSeed : 0x60;
        const unsigned int BossDeathSeed: 0x64;
        int16_t ShopItemIdx: 0xac;
        int16_t ShopItemDiscountIdx : 0xae;
        int DeliriumDistance : 0xb0;
        private int Group : 0xb4;
    } : 0xb8;

    typedef struct RoomDescriptor* RoomDescriptorPtr;

    struct RoomDescriptorList {
        private uint32_t _size : 0x0;
        private struct RoomDescriptor* _data : 0x4;
    } : 0x8;

    typedef struct RoomDescriptorList* RoomDescriptorListPtr;

    void L_RoomDescriptor_AddRestrictedGridIndex(struct RoomDescriptor*, int);
    int L_RoomDescriptor_GetErrorTrinketEffect(struct RoomDescriptor*);
    struct EntitiesSaveStateVector* L_RoomDescriptor_GetDecoSaveState(struct RoomDescriptor*);
    struct EntitiesSaveStateVector* L_RoomDescriptor_GetEntitiesSaveState(struct RoomDescriptor*);
    struct GridEntitiesSaveStateVector* L_RoomDescriptor_GetGridEntitiesSaveState(struct RoomDescriptor*);
    void L_RoomDescriptor_InitSeeds(struct RoomDescriptor*, struct RNG*);
    int L_RoomDescriptor_GetNeighboringRooms(struct RoomDescriptor*, int*, struct RoomDescriptor**);
    int L_RoomDescriptor_GetRestrictedGridIndexesCount(struct RoomDescriptor*);
    int L_RoomDescriptor_GetRestrictedGridIndexes(struct RoomDescriptor*, int*, int);
    int L_RoomDescriptor_GetValidNeighborPlacementLocationsCount(struct RoomDescriptor*, int, int, bool, bool);
    int L_RoomDescriptor_GetValidNeighborPlacementLocations(struct RoomDescriptor*, int, int, bool, bool, int*, int);
    bool L_RoomDescriptor_GetMinimapIcon(struct RoomDescriptor*, struct MinimapIcon*);
    bool L_RoomDescriptor_GetMinimapIconOverride(struct RoomDescriptor*, struct MinimapIcon*);
    bool L_RoomDescriptor_SetMinimapIconOverride(struct RoomDescriptor*, const char*, int, const char*);
    void L_RoomDescriptor_ClearMinimapIconOverride(struct RoomDescriptor*);
    void L_RoomDescriptor_HideMinimapIcon(struct RoomDescriptor*);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local error = error
local type = type
local GetModId = _CBindings.GetModId

local RoomDescriptorListMT; RoomDescriptorListMT = { __type = "RoomDescriptorList" }

local function rdl_size(self)
    local result = ffi.getprivate(self, "_size") return result
end

RoomDescriptorListMT.__len = function(self) return rdl_size(self) end

RoomDescriptorListMT.__index = function(self, k)
    if k == "Size" then return rdl_size(self) end
    return RoomDescriptorListMT[k]
end

function RoomDescriptorListMT:Get(idx)
    idx = ffichecks.checkinteger(1, idx)
    if idx < 0 or idx >= rdl_size(self) then return nil end
    return ffi.ptradd(ffi.getprivate(self, "_data"), idx)
end

ffi.metatype("struct RoomDescriptorList", RoomDescriptorListMT)
RoomDescriptorList = setmetatable({}, { __class = RoomDescriptorListMT })

------------------

local RoomDescriptorMT
RoomDescriptorMT = {
    __type = "RoomDescriptor",
    AddRestrictedGridIndex = function(self, gridIndex) 
        gridIndex = ffichecks.checkinteger(1, gridIndex)
        repentogon.L_RoomDescriptor_AddRestrictedGridIndex(self, gridIndex)
    end,
    GetDecoSaveState = function(self)
        local result = repentogon.L_RoomDescriptor_GetDecoSaveState(self) return result
    end,
    GetDimension = function(self)
        local result = ffi.getprivate(self, "Dimension") return result
    end,
    GetEntitiesSaveState = function(self)
        local result = repentogon.L_RoomDescriptor_GetEntitiesSaveState(self) return result
    end,
    GetErrorTrinketEffect = function(self)
        local result = repentogon.L_RoomDescriptor_GetErrorTrinketEffect(self) return result
    end,
    GetGridEntitiesSaveState = function(self)
        local result = repentogon.L_RoomDescriptor_GetGridEntitiesSaveState(self) return result
    end,
    GetGroup = function(self)
        local result = ffi.getprivate(self, "Group") return result
    end,
    GetNeighboringRooms = function(self)
        local slots = ffi.new("int[?]", 8)
        local rooms = ffi.new("struct RoomDescriptor*[?]", 8)

        local count = repentogon.L_RoomDescriptor_GetNeighboringRooms(self, slots, rooms)

        local result = {}
        for i = 0, count - 1 do
            result[slots[i]] = rooms[i]
        end
        return result
    end,
    GetRestrictedGridIndexes = function(self)
        local count = repentogon.L_RoomDescriptor_GetRestrictedGridIndexesCount(self)
        if count == 0 then return {} end

        local indexes = ffi.new("int[?]", count)
        repentogon.L_RoomDescriptor_GetRestrictedGridIndexes(self, indexes, count)

        local result = {}
        for i = 0, count - 1 do
            result[i + 1] = indexes[i]
        end
        return result
    end,
    GetTaintedKeeperCoinSpawns = function(self)
        local result = ffi.getprivate(self, "TaintedKeeperCoinSpawns") return result
    end,
    GetValidNeighborPlacementLocations = function(self, param1, param2, param3, param4)
        local roomShape, doorMask, allowMultipleDoors, allowSpecialNeighbors
        if ffichecks.iscdata(param1, "RoomConfigRoom") then
            roomShape = param1.Shape
            doorMask = param1.Doors
            allowMultipleDoors = ffichecks.optboolean(param2, true)
            allowSpecialNeighbors = ffichecks.optboolean(param3, false)
        else
            roomShape = ffichecks.optinteger(param1, 1)
            doorMask = ffichecks.optinteger(param2, -1)
            allowMultipleDoors = ffichecks.optboolean(param3, true)
            allowSpecialNeighbors = ffichecks.optboolean(param4, false)
        end

        local count = repentogon.L_RoomDescriptor_GetValidNeighborPlacementLocationsCount(
            self, roomShape, doorMask, allowMultipleDoors, allowSpecialNeighbors)

        if count == 0 then return {} end
        local locations = ffi.new("int[?]", count)

        repentogon.L_RoomDescriptor_GetValidNeighborPlacementLocations(
            self, roomShape, doorMask, allowMultipleDoors, allowSpecialNeighbors, locations, count)

        local result = {}
        for i = 0, count - 1 do
            result[i + 1] = locations[i]
        end
        return result
    end,
    InitSeeds = function(self, rng)
        ffichecks.checkcdata(1, rng, "RNG")
        repentogon.L_RoomDescriptor_InitSeeds(self, rng)
    end,
    SetGroup = function(self, group)
        group = ffichecks.checkinteger(1, group)
        ffi.setprivate(self, "Group", group)
    end,
    SetTaintedKeeperCoinSpawns = function(self, num)
        num = ffichecks.checkinteger(1, num)
        ffi.setprivate(self, "TaintedKeeperCoinSpawns", num)
    end,
    GetMinimapIcon = function(self)
        local icon = ffi.new("struct MinimapIcon")
        if repentogon.L_RoomDescriptor_GetMinimapIcon(self, icon) then
            return icon
        end
    end,
    GetMinimapIconOverride = function(self)
        local icon = ffi.new("struct MinimapIcon")
        if repentogon.L_RoomDescriptor_GetMinimapIconOverride(self, icon) then
            return icon
        end
    end,
    SetMinimapIconOverride = function(self, anim, frame, mod)
        anim = ffichecks.checkstring(1, anim)
        if anim == "" then
            ffichecks.argerror(1, "Animation name must be non-empty")
        end
        frame = ffichecks.checkinteger(2, frame)
        if frame < 0 then
            ffichecks.argerror(2, "Invalid animation frame")
        end
        local modid = nil
        if type(mod) == "table" then
            modid = GetModId(mod)
        elseif mod then
            ffichecks.argerror(3, "Expected a Mod Reference table, got " .. type(mod))
        end
        if not repentogon.L_RoomDescriptor_SetMinimapIconOverride(self, anim, frame, modid) then
            error("Failed to load icon\n", 2)
        end
    end,
    ClearMinimapIconOverride = function(self)
        repentogon.L_RoomDescriptor_ClearMinimapIconOverride(self)
    end,
    HideMinimapIcon = function(self)
        repentogon.L_RoomDescriptor_HideMinimapIcon(self)
    end,
}

local FLAG_BITS = {
    Clear                   = 0x01,
    PressurePlatesTriggered = 0x02,
    SacrificeDone           = 0x04,
    ChallengeDone           = 0x08,
    SurpriseMiniboss        = 0x10,
    HasWater                = 0x20,
    NoReward                = 0x80,
}

local function CheckDoorSlot(slot)
    slot = ffichecks.checkinteger(1, slot, 3)
    if slot < 0 or slot > 7 then
        error(string.format("Invalid door slot %d\n", slot), 3)
    end
    return slot
end

ffi.metatype("struct RoomDescriptorDoors", {
    __type = "RoomDescriptorDoors",
    __index = function(self, slot)
        slot = CheckDoorSlot(slot)
        local result = ffi.getprivate(self, "Slots")[slot] return result
    end,
    __newindex = function(self, slot, value)
        slot = CheckDoorSlot(slot)
        ffi.getprivate(self, "Slots")[slot] = ffichecks.checkinteger(2, value)
    end,
})

RoomDescriptorMT.__index = function(self, key)
    local flag = FLAG_BITS[key]
    if flag then
        return (self.Flags & flag) ~= 0
    end
    if key == "Doors" then
        local result = ffi.getprivate(self, "Doors") return result
    end
    return RoomDescriptorMT[key]
end

RoomDescriptorMT.__newindex = function(self, key, value)
    local flag = FLAG_BITS[key]
    if flag then
        if ffichecks.checkboolean(1, value) then
            self.Flags = self.Flags | flag
        else
            self.Flags = self.Flags & ~flag
        end
        return
    end
    error(string.format("cannot assign to RoomDescriptor.%s", tostring(key)), 2)
end


local RoomDescriptorT = ffi.metatype("struct RoomDescriptor", RoomDescriptorMT)

RoomDescriptor = setmetatable({
    CreateGroup = function(groupName)
        groupName = ffichecks.checkstring(1, groupName)
    end,
}, {
    __class = RoomDescriptorMT,
})
