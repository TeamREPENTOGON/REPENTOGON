ffi.cdef [[
    struct LevelGeneratorParams_ExtraSpecialRoom {
        struct RoomConfigRoom* RoomData;
        int Failures;
        bool Failed;
        padding char[0x3];
    };

    struct LevelGeneratorParams_ExtraSpecialRoomVector {
        struct LevelGeneratorParams_ExtraSpecialRoom* First;
        struct LevelGeneratorParams_ExtraSpecialRoom* Last;
        struct LevelGeneratorParams_ExtraSpecialRoom* End;
    };

    struct LevelGeneratorParams {
        private int NumLoops;
        private int NumDeadEnds;
        bool AllowTreasureRooms;
        bool AllowShops;
        bool AllowOtherSpecialRooms;
        bool AllowBedrooms;
        private struct LevelGeneratorParams_ExtraSpecialRoomVector HighPriorityExtraSpecialRooms;
        private struct LevelGeneratorParams_ExtraSpecialRoomVector MediumPriorityExtraSpecialRooms;
        private struct LevelGeneratorParams_ExtraSpecialRoomVector LowPriorityExtraSpecialRooms;
        padding char[0x8];  // std::set<int> roomFilter;
        private bool IsCustomGeneration;
        private bool RanCallback;
        padding char[0x2];
    };
    typedef struct LevelGeneratorParams* LevelGeneratorParamsPtr;

    void L_LevelGeneratorParams_AddHighPriorityExtraSpecialRoom(struct LevelGeneratorParams*, struct RoomConfigRoom*);
    void L_LevelGeneratorParams_AddMediumPriorityExtraSpecialRoom(struct LevelGeneratorParams*, struct RoomConfigRoom*);
    void L_LevelGeneratorParams_AddLowPriorityExtraSpecialRoom(struct LevelGeneratorParams*, struct RoomConfigRoom*);
    void L_LevelGeneratorParams_BlockRoomType(struct LevelGeneratorParams*, int);
    bool L_LevelGeneratorParams_IsRoomTypeBlocked(struct LevelGeneratorParams*, int);
]]

local repentogon = ffidll
local ffi = ffi
local ffichecks = ffichecks
local math_min = math.min

local NUM_ROOMTYPES = 31

-- The maximum here is arbitrary and completely impossible as is, but I needed to set SOME sort of max to make overflow impossible.
local MAX_DEAD_ENDS = 50

-- This max is also arbitrary. Void only does like, 50.
local MAX_GENERATION_LOOPS = 100
local MIN_GENERATION_LOOPS = 1

local function ExtraRoomVectorToTable(vec)
    local internalrooms = ffichecks.vectortotable(vec.First, vec.Last, ffi.sizeof("struct LevelGeneratorParams_ExtraSpecialRoom"))
    local outrooms = {}
    for _, room in ipairs(internalrooms) do
        table.insert(outrooms, room.RoomData)
    end
    return outrooms
end

local LevelGeneratorParamsMT
LevelGeneratorParamsMT = {
    __type = "LevelGeneratorParams",
    GetNumGenerationLoops = function(self)
        local result = ffi.getprivate(self, "NumLoops") return result
    end,
    SetNumGenerationLoops = function(self, value)
        value = ffichecks.checkinteger(1, value)
        if value < MIN_GENERATION_LOOPS or value > MAX_GENERATION_LOOPS then
            ffichecks.argerror(1, string.format("Invalid NumGenerationLoops value %d (must be between %d and %d)", value, MIN_GENERATION_LOOPS, MAX_GENERATION_LOOPS))
        end
        ffi.setprivate(self, "NumLoops", value)
    end,
    AddGenerationLoops = function(self, value)
        value = ffichecks.checkinteger(1, value)
        local current = ffi.getprivate(self, "NumLoops")
        local new = current + value
        if new > MAX_GENERATION_LOOPS or value > MAX_GENERATION_LOOPS then
            new = MAX_GENERATION_LOOPS
        elseif new < MIN_GENERATION_LOOPS then
            new = MIN_GENERATION_LOOPS
        end
        ffi.setprivate(self, "NumLoops", new)
    end,
    GetNumDeadEnds = function(self)
        local result = ffi.getprivate(self, "NumDeadEnds") return result
    end,
    AddDeadEnd = function(self, num)
        if num then
            num = ffichecks.checkinteger(1, num)
            if num < 1 then
                ffichecks.argerror(1, "Number of dead ends to add must be positive!")
            elseif num > MAX_DEAD_ENDS then
                num = MAX_DEAD_ENDS  -- wtf are you doing
            end
        else
            num = 1
        end
        local current = ffi.getprivate(self, "NumDeadEnds")
        local new = math_min(current + num, MAX_DEAD_ENDS)
        ffi.setprivate(self, "NumDeadEnds", new)
    end,
    GetHighPriorityExtraSpecialRooms = function(self)
        return ExtraRoomVectorToTable(ffi.getprivate(self, "HighPriorityExtraSpecialRooms"))
    end,
    AddHighPriorityExtraSpecialRoom = function(self, room)
        ffichecks.checkcdata(1, room, "RoomConfigRoom")
        repentogon.L_LevelGeneratorParams_AddHighPriorityExtraSpecialRoom(self, room)
    end,
    GetMediumPriorityExtraSpecialRooms = function(self)
        return ExtraRoomVectorToTable(ffi.getprivate(self, "MediumPriorityExtraSpecialRooms"))
    end,
    AddMediumPriorityExtraSpecialRoom = function(self, room)
        ffichecks.checkcdata(1, room, "RoomConfigRoom")
        repentogon.L_LevelGeneratorParams_AddMediumPriorityExtraSpecialRoom(self, room)
    end,
    GetLowPriorityExtraSpecialRooms = function(self)
        return ExtraRoomVectorToTable(ffi.getprivate(self, "LowPriorityExtraSpecialRooms"))
    end,
    AddLowPriorityExtraSpecialRoom = function(self, room)
        ffichecks.checkcdata(1, room, "RoomConfigRoom")
        repentogon.L_LevelGeneratorParams_AddLowPriorityExtraSpecialRoom(self, room)
    end,
    BlockRoomType = function(self, roomType)
        roomType = ffichecks.checkinteger(1, roomType)
        if roomType <= 0 or roomType >= NUM_ROOMTYPES then
            ffichecks.argerror(1, "Invalid RoomType!")
        end
        repentogon.L_LevelGeneratorParams_BlockRoomType(self, roomType)
    end,
    IsRoomTypeBlocked = function(self, roomType)
        roomType = ffichecks.checkinteger(1, roomType)
        if roomType <= 0 or roomType >= NUM_ROOMTYPES then
            ffichecks.argerror(1, "Invalid RoomType!")
        end
        local result = repentogon.L_LevelGeneratorParams_IsRoomTypeBlocked(self, roomType) return result
    end,
}

setmetatable(LevelGeneratorParamsMT, { __index = function() end })
LevelGeneratorParamsMT.__index = LevelGeneratorParamsMT

ffi.metatype("struct LevelGeneratorParams", LevelGeneratorParamsMT)

LevelGeneratorParams = setmetatable({}, {
    __class = LevelGeneratorParamsMT,
})
