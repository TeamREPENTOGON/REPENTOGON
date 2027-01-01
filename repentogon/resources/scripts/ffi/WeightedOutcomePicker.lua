ffi.cdef[[
struct WeightedOutcomePicker_Outcome {
    uint32_t Value;
    uint32_t Weight;
};

struct WeightedOutcomePicker {
    private struct WeightedOutcomePicker_Outcome* _first;
    private struct WeightedOutcomePicker_Outcome* _last;
    private struct WeightedOutcomePicker_Outcome* _end;
};

typedef struct WeightedOutcomePicker* WeightedOutcomePickerPtr;

struct WeightedOutcomePicker* L_WeightedOutcomePicker_New();
void L_WeightedOutcomePicker_Delete(struct WeightedOutcomePicker*);
void L_WeightedOutcomePicker_AddOutcomeFloat(struct WeightedOutcomePicker*, uint32_t, float, uint32_t);
void L_WeightedOutcomePicker_AddOutcomeWeight(struct WeightedOutcomePicker*, struct WeightedOutcomePicker_Outcome*);
uint32_t L_WeightedOutcomePicker_PickOutcome(struct WeightedOutcomePicker*, struct RNG*);
void L_WeightedOutcomePicker_RemoveOutcome(struct WeightedOutcomePicker* self, uint32_t value);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local CheckSelf = ffichecks.checkself
local PickerPtr = ffi.typeof("struct WeightedOutcomePicker*")

local function DeleteWeightedOutcomePicker(self)
    repentogon.L_WeightedOutcomePicker_Delete(self)
end

local function GetSize(self)
    CheckSelf(self, PickerPtr, "WeightedOutcomePicker")
    return ffichecks.vectorsize(ffi.getprivate(self, "_first"), ffi.getprivate(self, "_last"), ffi.sizeof("struct WeightedOutcomePicker_Outcome"))
end

local WeightedOutcomePickerMT
WeightedOutcomePickerMT = {
    __type = "WeightedOutcomePicker",
    __len = GetSize,
    AddOutcomeFloat = function(self, value, weight, scaleFactor)
        value = ffichecks.checkinteger(1, value)
        weight = ffichecks.checknumber(2, weight)
        scaleFactor = ffichecks.optnumber(scaleFactor, 100)
        repentogon.L_WeightedOutcomePicker_AddOutcomeFloat(self, value, weight, scaleFactor)
    end,
    AddOutcomeWeight = function(self, value, weight)
        value = ffichecks.checkinteger(1, value)
        weight = ffichecks.checkinteger(2, weight)
        local outcome = ffi.new("struct WeightedOutcomePicker_Outcome", { value, weight })
        repentogon.L_WeightedOutcomePicker_AddOutcomeWeight(self, outcome)
    end,
    ClearOutcomes = function(self)
        CheckSelf(self, PickerPtr, "WeightedOutcomePicker")
        ffi.setprivate(self, "_last", ffi.getprivate(self, "_first"))
    end,
    GetNumOutcomes = GetSize,
    GetOutcomes = function(self)
        local ret = {}
        local first = ffi.getprivate(CheckSelf(self, PickerPtr, "WeightedOutcomePicker"), "_first")
        for i = 0, GetSize(self) - 1 do
            local outcome = first[i]
            ret[i + 1] = { Value = outcome.Value, Weight = outcome.Weight }
        end
        return ret
    end,
    PickOutcome = function(self, rng)
        ffichecks.checkcdata(1, rng, "RNG")
        local result = repentogon.L_WeightedOutcomePicker_PickOutcome(self, rng)
        rng:Next()
        return result
    end,
    RemoveOutcome = function(self, value)
        value = ffichecks.checkinteger(1, value)
        repentogon.L_WeightedOutcomePicker_RemoveOutcome(self, value)
    end,
}

WeightedOutcomePickerMT.__index = WeightedOutcomePickerMT

local WeightedOutcomePickerT = ffi.metatype("struct WeightedOutcomePicker", WeightedOutcomePickerMT)
    
WeightedOutcomePicker = setmetatable({}, {
        __class = WeightedOutcomePickerMT,
        __call = function()
            return ffi.gc(repentogon.L_WeightedOutcomePicker_New(), DeleteWeightedOutcomePicker)
        end,
})
