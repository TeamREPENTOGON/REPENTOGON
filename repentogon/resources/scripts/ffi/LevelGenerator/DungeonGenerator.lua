ffi.cdef [[
    struct DungeonGenerator {};
    typedef struct DungeonGenerator* DungeonGeneratorPtr;

    struct DungeonGeneratorRoom {};
    typedef struct DungeonGeneratorRoom* DungeonGeneratorRoomPtr;

    struct DungeonGeneratorRoom* L_DungeonGenerator_PlaceRoom(struct DungeonGenerator*, int, struct RoomConfigRoom*, int);
    struct DungeonGeneratorRoom* L_DungeonGenerator_PlaceRandomRoom(struct DungeonGenerator*, int, int, int, int, int, int, int, int, int, int, int);
    struct DungeonGeneratorRoom* L_DungeonGenerator_PlaceOffGridRoom(struct DungeonGenerator*, int, struct RoomConfigRoom*);
    struct DungeonGeneratorRoom* L_DungeonGenerator_TryPlaceDefaultStartingRoom(struct DungeonGenerator*, int);
    void L_DungeonGenerator_SetFinalBossRoom(struct DungeonGenerator*, struct DungeonGeneratorRoom*);
    void L_DungeonGenerator_SetGreedGoldRoom(struct DungeonGenerator*, struct DungeonGeneratorRoom*);
    void L_DungeonGenerator_BlockIndex(struct DungeonGenerator*, int);
    bool L_DungeonGenerator_Validate(struct DungeonGenerator*);
    void L_DungeonGenerator_Reset(struct DungeonGenerator*);
    void L_DungeonGenerator_InitializeDefaultOffGridRooms(struct DungeonGenerator*);
    struct RNG* L_DungeonGenerator_GetRNG(struct DungeonGenerator*);
    struct LevelGeneratorParams* L_DungeonGenerator_GetLevelGeneratorParams(struct DungeonGenerator*);
]]

local repentogon = ffidll
local ffi = ffi

local STB_UNUSED1 = 18
local STB_ULTRA_GREED = 25
local STB_THE_VOID = 26

local function ExtractOption(tab, name, defaultValue)
    local value = tab[name]
    if value == nil then
        return defaultValue
    end
    tab[name] = nil
    if type(value) == "number" and value == math.floor(value) then
        return value
    end
    error(string.format("bad option '%s' for 'PlaceRandomRoom' (integer expected, got %s)", name, type(value)), 3)
end

local DungeonGeneratorMT
DungeonGeneratorMT = {
    __type = "DungeonGenerator",
    PlaceRoom = function(self, idx, room, doors)
        idx = ffichecks.checkinteger(1, idx)
        if idx < 0 or idx > 168 then
            ffichecks.argerror(1, string.format("invalid grid index %d", idx))
        end
        ffichecks.checkcdata(2, room, "RoomConfigRoom")
        doors = ffichecks.optinteger(doors, -1)
        local result = repentogon.L_DungeonGenerator_PlaceRoom(self, idx, room, doors)
        return result
    end,
    -- PlaceRandomRoom(int GridIndex, table Options)
    -- PlaceRandomRoom(int Row, int Column, table Options)
    PlaceRandomRoom = function(self, a, b, c)
        local idx, opt, optidx
        if type(b) == "number" then
            local row = ffichecks.checkinteger(1, a)
            if row < 0 or row > 12 then
                ffichecks.argerror(1, string.format("invalid row %d", row))
            end
            local col = ffichecks.checkinteger(2, b)
            if col < 0 or col > 12 then
                ffichecks.argerror(2, string.format("invalid column %d", col))
            end
            idx = row * 13 + col
            opt = c
            optidx = 3
        else
            idx = ffichecks.checkinteger(1, a)
            if idx < 0 or idx > 168 then
                ffichecks.argerror(1, string.format("invalid grid index %d", idx))
            end
            opt = b
            optidx = 2
        end

        opt = opt or {}
        ffichecks.checktable(optidx, opt)

        local stage = ExtractOption(opt, "Stage", -1)
        if stage < -1 or (stage >= STB_UNUSED1 and stage <= STB_ULTRA_GREED) or stage == STB_THE_VOID or stage >= RoomConfig.GetNumStages() then
            ffichecks.argerror(optidx, string.format("invalid Stage %d", stage))
        end

        local roomType = ExtractOption(opt, "Type", RoomType.ROOM_DEFAULT)
        if roomType < RoomType.ROOM_DEFAULT or roomType >= RoomType.NUM_ROOMTYPES then
            ffichecks.argerror(optidx, string.format("invalid RoomType %d", roomType))
        end

        local roomShape = ExtractOption(opt, "Shape", RoomShape.ROOMSHAPE_1x1)
        if roomShape < RoomShape.ROOMSHAPE_1x1 or roomShape >= RoomShape.NUM_ROOMSHAPES then
            ffichecks.argerror(optidx, string.format("invalid RoomShape %d", roomShape))
        end

        local minVariant = ExtractOption(opt, "MinVariant", 0)
        local maxVariant = ExtractOption(opt, "MaxVariant", -1)
        if minVariant < 0 or maxVariant < -1 or (maxVariant > -1 and maxVariant < minVariant) then
            ffichecks.argerror(optidx, string.format("invalid MinVariant~MaxVariant range (%d~%d)", minVariant, maxVariant))
        end

        local minDifficulty = ExtractOption(opt, "MinDifficulty", nil)
        local maxDifficulty = ExtractOption(opt, "MaxDifficulty", nil)
        if not minDifficulty and not maxDifficulty then
            minDifficulty = -1
            maxDifficulty = -1
        elseif not minDifficulty or not maxDifficulty then
            ffichecks.argerror(optidx, "MaxDifficulty and MinDifficulty must both be specified, if either are.")
        else
            CheckInteger_PlaceRandomRoom(minDifficulty, "MinDifficulty")
            CheckInteger_PlaceRandomRoom(maxDifficulty, "MaxDifficulty")
            if maxDifficulty < minDifficulty or minDifficulty < 0 or maxDifficulty < 0 then
                ffichecks.argerror(optidx, string.format("invalid MinDifficulty~MaxDifficulty range (%d~%d)", minDifficulty, maxDifficulty))
            end
        end

        local doors = ExtractOption(opt, "Doors", -1)
        if doors < -1 then
            ffichecks.argerror(optidx, string.format("invalid Doors value %d", doors))
        end

        local subType = ExtractOption(opt, "SubType", nil)
        if not subType then
            subType = -2  -- Special cside value for "unspecified"
        elseif subType < -1 then
            ffichecks.argerror(optidx, string.format("invalid SubType %d", subType))
        end

        local mode = ExtractOption(opt, "Mode", -1)
        if mode < -1 or mode > 1 then
            ffichecks.argerror(optidx, string.format("invalid Mode %d", mode))
        end

        for k, v in pairs(opt) do
            ffichecks.argerror(optidx, string.format("unrecognized option '%s'", tostring(k)))
        end

        local result = repentogon.L_DungeonGenerator_PlaceRandomRoom(self, idx, stage, roomType, roomShape, minVariant, maxVariant, minDifficulty, maxDifficulty, doors, subType, mode)
        return result
    end,
    PlaceOffGridRoom = function(self, idx, room)
        idx = ffichecks.checkinteger(1, idx)
        if idx < -GridRooms.NUM_OFF_GRID_ROOMS or idx >=0 then
            ffichecks.argerror(1, string.format("invalid off-grid index %d", idx))
        end
        ffichecks.checkcdata(2, room, "RoomConfigRoom")
        local result = repentogon.L_DungeonGenerator_PlaceOffGridRoom(self, idx, room)
        return result
    end,
    TryPlaceDefaultStartingRoom = function(self, doors)
        doors = ffichecks.optinteger(doors, -1)
        local result = repentogon.L_DungeonGenerator_TryPlaceDefaultStartingRoom(self, doors) return result
    end,
    SetFinalBossRoom = function(self, generatorRoom)
        ffichecks.checkcdata(1, generatorRoom, "DungeonGeneratorRoom")
        repentogon.L_DungeonGenerator_SetFinalBossRoom(self, generatorRoom)
    end,
    SetGreedGoldRoom = function(self, generatorRoom)
        ffichecks.checkcdata(1, generatorRoom, "DungeonGeneratorRoom")
        repentogon.L_DungeonGenerator_SetGreedGoldRoom(self, generatorRoom)
    end,
    BlockIndex = function(self, idx)
        idx = ffichecks.checkinteger(2, idx)
        if idx < 0 or idx > 168 then
            ffichecks.argerror(1, string.format("invalid grid index %d", idx))
        end
        repentogon.L_DungeonGenerator_BlockIndex(self, idx)
    end,
    Validate = function(self)
        local result = repentogon.L_DungeonGenerator_Validate(self) return result
    end,
    Reset = function(self)
        repentogon.L_DungeonGenerator_Reset(self)
    end,
    InitializeDefaultOffGridRooms = function(self)
        repentogon.L_DungeonGenerator_InitializeDefaultOffGridRooms(self)
    end,
    GetRNG = function(self)
        local result = repentogon.L_DungeonGenerator_GetRNG(self) return result
    end,
    GetLevelGeneratorParams = function(self)
        local result = repentogon.L_DungeonGenerator_GetLevelGeneratorParams(self) return result
    end,
}

setmetatable(DungeonGeneratorMT, { __index = function() end })
DungeonGeneratorMT.__index = DungeonGeneratorMT

ffi.metatype("struct DungeonGenerator", DungeonGeneratorMT)

DungeonGenerator = setmetatable({}, {
    __class = DungeonGeneratorMT,
})
