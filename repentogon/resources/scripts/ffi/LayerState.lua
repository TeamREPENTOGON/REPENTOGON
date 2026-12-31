ffi.cdef[[
struct LayerData {
    unsigned int ID;
    unsigned int spritesheetID;
    private struct StdString Name;
    private struct StdString DefaultSpritesheetPath;
};

struct LayerState {
    private struct LayerData* LayerData;
    private struct Sprite* Animation;
    private struct StdString SpritesheetPath;
    private unsigned int MinFilterMode;
    private unsigned int MagFilterMode;
    private unsigned int WrapSMode;
    private unsigned int WrapTMode;
    private bool SpriteSheetLoaded;
    private bool unk;
    private bool FlipX;
    private bool FlipY;
    private struct Vector Size;
    private float Rotation;
    private struct Vector Pos;
    private struct Color Color;
    private bool Visible;
    padding char[0x3];
    private struct BlendMode BlendMode;
    private unsigned int RenderFlags;
    private struct Vector CropOffset;
    private struct Image Spritesheet;
};

typedef struct LayerState* LayerStatePtr;

void L_LayerState_ClearCustomShader(struct LayerState*, bool);
bool L_LayerState_HasCustomShader(struct LayerState*, bool);
bool L_LayerState_HasCustomShaderWithPath(struct LayerState*, const char*, bool);
bool L_LayerState_SetCustomShader(struct LayerState*, const char*, bool, int*);
void L_LayerState_SetSpritesheet(struct LayerState*, struct Image*);
]]


local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local error = error

local LayerStateMT
LayerStateMT = {
    __type = "LayerState",
    ClearCustomChampionShader = function(self)
        repentogon.L_LayerState_ClearCustomShader(self, true)
    end,
    ClearCustomShader = function(self)
        repentogon.L_LayerState_ClearCustomShader(self, false)
    end, 
    GetBlendMode = function(self)
        local result = ffi.getprivate(self, "BlendMode") return result
    end,
    GetColor = function(self)
        local result = ffi.new("struct Color", ffi.getprivate(self, "Color")) return result
    end,
    GetCropOffset = function(self)
        return ffichecks.copyvector(ffi.getprivate(self, "CropOffset"))
    end,
    GetDefaultSpritesheetPath = function(self)
        return ffichecks.stdstring(ffi.getprivate(ffi.getprivate(self, "LayerData"), "DefaultSpritesheetPath"))
    end,
    GetFlipX = function(self)
        local result = ffi.getprivate(self, "FlipX") return result
    end,
    GetFlipY = function(self)
        local result = ffi.getprivate(self, "FlipY") return result
    end,
    GetLayerID = function(self)
        return ffi.getprivate(self, "LayerData").ID
    end,
    GetName = function(self)
        return ffichecks.stdstring(ffi.getprivate(ffi.getprivate(self, "LayerData"), "Name"))
    end,
    GetPos = function(self)
        return ffichecks.copyvector(ffi.getprivate(self, "Pos"))
    end,
    GetRenderFlags = function(self)
        local result = ffi.getprivate(self, "RenderFlags") return result
    end,
    GetRotation = function(self)
        local result = ffi.getprivate(self, "Rotation") return result
    end,
    GetSize = function(self)
        return ffichecks.copyvector(ffi.getprivate(self, "Size"))
    end,
    GetSpritesheet = function(self)
        local sheet = ffi.getprivate(self, "Spritesheet")
        if ffichecks.isnullptr(ffi.getprivate(sheet, "NativeImage")) then
            return nil
        end
        local result = ffi.new("struct Image")
        repentogon.L_Image_CopyConstruct(result, sheet)
        return result
    end,
    GetSpritesheetPath = function(self)
        return ffichecks.stdstring(ffi.getprivate(self, "SpritesheetPath"))
    end,
    GetWrapSMode = function(self)
        local result = ffi.getprivate(self, "WrapSMode") return result
    end,
    GetWrapTMode = function(self)
        local result = ffi.getprivate(self, "WrapTMode") return result
    end,
    HasCustomChampionShader = function(self, path)
        path = ffichecks.optstring(path, "")
        if path == "" then
            local result = repentogon.L_LayerState_HasCustomShader(self, true) return result
        end
        local result = repentogon.L_LayerState_HasCustomShaderWithPath(self, path, true) return result
    end,
    HasCustomShader = function(self, path)
        path = ffichecks.optstring(path, "")
        if path == "" then
            local result = repentogon.L_LayerState_HasCustomShader(self, false) return result
        end
        local result = repentogon.L_LayerState_HasCustomShaderWithPath(self, path, false) return result
    end,
    IsVisible = function(self)
        local result = ffi.getprivate(self, "Visible") return result
    end,
    SetColor = function(self, color)
        ffichecks.checkcdata(1, color, "Color")
        ffi.setprivate(self, "Color", color)
    end,
    SetCropOffset = function(self, offset)
        ffichecks.checkcdata(1, offset, "Vector")
        ffi.setprivate(self, "CropOffset", offset)
    end,
    SetCustomChampionShader = function(self, path, cycleDuration)
        path = ffichecks.checkstring(1, path)
        cycleDuration = cycleDuration ~= nil and ffichecks.checkinteger(2, cycleDuration) or cycleDuration
        cycleDuration = cycleDuration ~= nil and ffi.new("int[1]", cycleDuration) or nil
        if not repentogon.L_LayerState_SetCustomShader(self, path, true, cycleDuration) then 
            error("Failed to load shader: " .. path)
        end
    end,
    SetCustomShader = function(self, path, cycleDuration)
        path = ffichecks.checkstring(1, path)
        cycleDuration = cycleDuration ~= nil and ffichecks.checkinteger(2, cycleDuration) or cycleDuration
        cycleDuration = cycleDuration ~= nil and ffi.new("int[1]", cycleDuration) or nil
        if not repentogon.L_LayerState_SetCustomShader(self, path, false, cycleDuration) then 
            error("Failed to load shader: " .. path)
        end
    end,
    SetFlipX = function(self, value)
        value = ffichecks.checkboolean(1, value)
        ffi.setprivate(self, "FlipX", value)
    end,
    SetFlipY = function(self, value)
        value = ffichecks.checkboolean(1, value)
        ffi.setprivate(self, "FlipY", value)
    end,
    SetPos = function(self, pos)
        ffichecks.checkcdata(1, pos, "Vector")
        ffi.setprivate(self, "Pos", pos)
    end,
    SetRenderFlags = function(self, flags)
        flags = ffichecks.checkinteger(1, flags)
        ffi.setprivate(self, "RenderFlags", flags)
    end,
    SetRotation = function(self, rotation)
        rotation = ffichecks.checknumber(1, rotation)
        ffi.setprivate(self, "Rotation", rotation)
    end,
    SetSize = function(self, size)
        ffichecks.checkcdata(1, size, "Vector")
        ffi.setprivate(self, "Size", size)
    end,
    SetSpritesheet = function(self, spritesheet)
        ffichecks.checkcdata(1, spritesheet, "Image")
        repentogon.L_LayerState_SetSpritesheet(self, spritesheet)
    end,
    SetVisible = function(self, visible)
        visible = ffichecks.checkboolean(1, visible)
        ffi.setprivate(self, "Visible", visible)
    end,
    SetWrapSMode = function(self, mode)
        mode = ffichecks.checkinteger(1, mode)
        ffi.setprivate(self, "WrapSMode", mode)
    end,
    SetWrapTMode = function(self, mode)
        mode = ffichecks.checkinteger(1, mode)
        ffi.setprivate(self, "WrapTMode", mode)
    end,
}

LayerStateMT.__index = LayerStateMT

local LayerStateT = ffi.metatype("struct LayerState", LayerStateMT)
LayerState = setmetatable({}, {
    __class = LayerStateMT,
})