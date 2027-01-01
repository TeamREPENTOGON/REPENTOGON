ffi.cdef[[
struct Image {
    private void* NativeImage;
    private void* Counter;
};

typedef struct Image* ImagePtr;

void L_Image_DecrRef(struct Image*);
void L_Image_CopyConstruct(struct Image*, const struct Image*);
int L_Image_GetHeight(struct Image*);
const char* L_Image_GetName(struct Image*);
int L_Image_GetPaddedWidth(struct Image*);
int  L_Image_GetPaddedHeight(struct Image*);    
void L_Image_GetTexelRegion(struct Image*, int, int, uint32_t, uint32_t, void*);
int L_Image_GetWidth(struct Image*);
void L_Image_Render(struct Image*, struct SourceQuad*, struct DestinationQuad*, struct KColor*, struct Color*, struct BlendMode*);
void L_Image_RenderWithShader(struct Image*, struct SourceQuad*, struct DestinationQuad*, struct KColor*, struct Shader*, struct BlendMode*);
float* L_Image_SubmitQuadForShader(struct Image*, struct SourceQuad*, struct DestinationQuad*, struct KColor*, struct Shader*, struct BlendMode*);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local error = error
local type = type

local FMT_SIZE = { [1]=1, [2]=2, [3]=3, [4]=4, [5]=3, [6]=4, [7]=2, [8]=1 }

local function fill_shader_vertices(vb, shader, params)
    local attrs = ffi.getprivate(shader, "VertexAttributes")
    local n = ffi.getprivate(shader, "NumVertexAttributes")
    local errs

    local vertexSize = 0
    for i = 0, n - 1 do
        vertexSize = vertexSize + (FMT_SIZE[attrs[i].Format] or 0)
    end

    local off = 0
    for i = 0, n - 1 do
        local a, fmt = attrs[i], attrs[i].Format

        if fmt == 1 then
            local name = ffi.string(a.Name)
            local v = params[name]
            if type(v) ~= "number" then
                errs = errs or {}; errs[#errs + 1] = name
            else
                for q = 0, 3 do vb[off + q * vertexSize] = v end
            end
            off = off + 1

        elseif fmt == 2 or fmt == 3 or fmt == 4 then
            local name = ffi.string(a.Name)
            local t = params[name]
            local ok = type(t) == "table"
            if ok then
                for k = 1, fmt do if type(t[k]) ~= "number" then ok = false break end end
            end
            if not ok then
                errs = errs or {}; errs[#errs + 1] = name
            else
                for k = 0, fmt - 1 do
                    local e = t[k + 1]
                    for q = 0, 3 do vb[off + k + q * vertexSize] = e end
                end
            end
            off = off + fmt

        else
            off = off + (FMT_SIZE[fmt] or 0)
        end
    end

    return errs
end

local ImageMT
ImageMT = {
    __type  = "Image",
    __gc = function(self)
        repentogon.L_Image_DecrRef(self)
    end,

    GetWidth = function(self) 
        local result = repentogon.L_Image_GetWidth(self) return result 
    end,
    GetHeight = function(self) 
        local result = repentogon.L_Image_GetHeight(self) return result 
    end,
    GetPaddedWidth  = function(self) 
        local result = repentogon.L_Image_GetPaddedWidth(self) return result 
    end,
    GetPaddedHeight = function(self) 
        local result = repentogon.L_Image_GetPaddedHeight(self) return result 
    end,
    GetName = function(self)
        local p = repentogon.L_Image_GetName(self)
        if p == nil then return nil end
        local result = ffi.string(p) return result
    end,

    GetTexelRegion = function(self, x, y, w, h)
        x = ffichecks.checkinteger(1, x)
        y = ffichecks.checkinteger(2, y)
        w = ffichecks.checkinteger(3, w)
        h = ffichecks.checkinteger(4, h)

        local n = w * h * 4
        local buf = ffi.new("uint8_t[?]", n)
        repentogon.L_Image_GetTexelRegion(self, x, y, w, h, buf)
        local result = ffi.string(buf, n) return result
    end,

    Render = function(self, sourceQuad, destQuad, color, colorMod, blendMode)
        ffichecks.checkcdata(1, sourceQuad, "SourceQuad")
        ffichecks.checkcdata(2, destQuad, "DestinationQuad")
        ffichecks.checkcdata(3, color, "KColor")

        colorMod = ffichecks.optcdata(colorMod, "Color", Color())

        if blendMode ~= nil then
            ffichecks.checkcdata(5, blendMode, "BlendMode")
        end

        repentogon.L_Image_Render(self, sourceQuad, destQuad, color, colorMod, blendMode)
    end,

     RenderWithShader = function(self, sourceQuad, destQuad, color, shader, params, blendMode)
        ffichecks.checkcdata(1, sourceQuad, "SourceQuad")
        ffichecks.checkcdata(2, destQuad, "DestinationQuad")
        ffichecks.checkcdata(3, color, "KColor")
        ffichecks.checkcdata(4, shader, "Shader")
        if not shader.Initialized then
            error("bad argument #4 to 'RenderWithShader' (invalid shader used)")
        end
        ffichecks.checktable(5, params)
        
        if blendMode ~= nil then
            ffichecks.checkcdata(6, blendMode, "BlendMode")
        end

        local vb = repentogon.L_Image_SubmitQuadForShader(self, sourceQuad, destQuad, color, shader, blendMode)
        if vb == nil then return end

        -- no reserve, since the error path should be a rare and non desirable occurrence.
        local errs = fill_shader_vertices(vb, shader, params)
        if errs then
            -- field not being setup correctly is purely the caller's fault, so even tho we can safely continue it's better to error.
            error("bad argument #5 to 'RenderWithShader' (some fields were not properly set : "
                  .. table.concat(errs, ", ") .. ")", 2)
        end
    end,
}

ImageMT.__index = ImageMT

local ImageT = ffi.metatype("struct Image", ImageMT)