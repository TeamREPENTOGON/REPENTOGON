ffi.cdef[[
struct FXParams {
    private struct KColor RoomColor : 0x0;
    private float Brightness : 0x14;
	private float Contrast : 0x18;
	bool UseWaterV2 : 0x1c;
	private struct KColor WaterColor : 0x20;
    private struct KColor WaterColorMultiplier : 0x34;
	float ShadowAlpha : 0x48;
    private struct KColor ShadowColor : 0x4c;
    private struct KColor LightColor : 0x60;
	private struct Color WaterEffectColor : 0x74;
} : 0xa0;

]]

local repentogon = ffidll
local ffi = ffi
local ffichecks = ffichecks

local COLORS = {
    WaterColor = "KColor",
    WaterColorMultiplier = "KColor",
    ShadowColor = "KColor",
    LightColor = "KColor",
    WaterEffectColor = "Color",
}

local FXParamsMT
FXParamsMT = {
    __type = "FXParams",
}

FXParamsMT.__index = function(self, key)
    if key == "ColorModifier" then
        -- It was discovered in rep+ that FXParams does not actually contain a ColorModState, its KColor+floats, and KColor gained a new field.
        -- This logic provides backwards compatability.

        local roomColor = ffi.getprivate(self, "RoomColor")
        return ColorModifier(roomColor.Red, roomColor.Green, roomColor.Blue, roomColor.Alpha, ffi.getprivate(self, "Brightness"), ffi.getprivate(self, "Contrast"))
    end
    local color = COLORS[key]
    if color then
        local copy = ffi.new("struct " .. color)
        ffi.copy(copy, ffi.getprivate(self, key), ffi.sizeof(copy))
        return copy
    end
    return FXParamsMT[key]
end

FXParamsMT.__newindex = function(self, key, value)
    if key == "ColorModifier" then
        -- It was discovered in rep+ that FXParams does not actually contain a ColorModState, its KColor+floats, and KColor gained a new field.
        -- This logic provides backwards compatability.

        ffichecks.checkcdata(2, value, "ColorModifier")
        ffi.setprivate(self, "RoomColor", KColor(value.R, value.G, value.B, value.A))
        ffi.setprivate(self, "Brightness", value.Brightness)
        ffi.setprivate(self, "Contrast", value.Contrast)
        return
    end
    local color = COLORS[key]
    if color then
        ffichecks.checkcdata(2, value, color)
        ffi.setprivate(self, key, value)
    end
end

local FXParamsT = ffi.metatype("struct FXParams", FXParamsMT)

FXParams = setmetatable({}, {
    __class = FXParamsMT,
})