ffi.cdef[[
struct SourceQuad {
    private struct Vector TopLeft;
    private struct Vector TopRight;
    private struct Vector BottomLeft;
    private struct Vector BottomRight;
    private int CoordinateSpace;
};

typedef struct SourceQuad* SourceQuadPtr;
]]

local ffi = ffi
local ffichecks = ffichecks

local CoordinateSpace = {
    PIXEL = 0,
    NORMALIZED_UV = 1,
}

local QUAD_CORNERS = { "TopLeft", "TopRight", "BottomLeft", "BottomRight" }

local SourceQuadT
local SourceQuadMT
SourceQuadMT = {
    __type = "SourceQuad",
    Copy = function(self) 
        local result = SourceQuadT(self) return result
    end,
    IsUVSpace = function(self) 
        return ffi.getprivate(self, "CoordinateSpace") == CoordinateSpace.NORMALIZED_UV 
    end,
    ConvertToPixelSpace = function(self, image) 
        if ffi.getprivate(self, "CoordinateSpace") == CoordinateSpace.PIXEL then return end
        ffichecks.checkcdata(1, image, "Image")

        local conv = Vector(image:GetWidth(), image:GetHeight())

        for _, field in ipairs(QUAD_CORNERS) do
            ffi.setprivate(self, field, ffi.getprivate(self, field) * conv)
        end 
        ffi.setprivate(self, "CoordinateSpace", CoordinateSpace.PIXEL)
    end,
    ConvertToUVSpace = function(self, image) 
        if ffi.getprivate(self, "CoordinateSpace") == CoordinateSpace.NORMALIZED_UV then return end
        ffichecks.checkcdata(1, image, "Image")

        local conv = Vector(1 / image:GetWidth(), 1 / image:GetHeight())

        for _, field in ipairs(QUAD_CORNERS) do
            ffi.setprivate(self, field, ffi.getprivate(self, field) * conv)
        end
        ffi.setprivate(self, "CoordinateSpace", CoordinateSpace.NORMALIZED_UV)
    end,
    __tostring = function(self)
        return string.format("[SourceQuad: TopLeft %f %f | TopRight %f %f | BottomLeft %f %f | BottomRight %f %f | UV %s]",
            ffi.getprivate(self, "TopLeft").X, ffi.getprivate(self, "TopLeft").Y,
            ffi.getprivate(self, "TopRight").X, ffi.getprivate(self, "TopRight").Y,
            ffi.getprivate(self, "BottomLeft").X, ffi.getprivate(self, "BottomLeft").Y,
            ffi.getprivate(self, "BottomRight").X, ffi.getprivate(self, "BottomRight").Y,
            ffi.getprivate(self, "CoordinateSpace") == CoordinateSpace.NORMALIZED_UV and true or false)
     end,
}

setmetatable(SourceQuadMT, {
    __index = getmetatable(DestinationQuad).__class
})

SourceQuadMT.__index = SourceQuadMT
SourceQuadT = ffi.metatype("struct SourceQuad", SourceQuadMT)
SourceQuad = setmetatable({ 
    NewFromBounds = function(TopLeft, BottomRight, UV)
        ffichecks.checkcdata(1, TopLeft, "Vector")
        ffichecks.checkcdata(2, BottomRight, "Vector")
        UV = ffichecks.checkboolean(3, UV)
        local sq = SourceQuadT(
            ffichecks.copyvector(TopLeft),
            Vector(BottomRight.X, TopLeft.Y),
            Vector(TopLeft.X, BottomRight.Y),
            ffichecks.copyvector(BottomRight),
            UV and CoordinateSpace.NORMALIZED_UV or CoordinateSpace.PIXEL
        )
        return sq
    end, 
    NewFromRectangle = function(TopLeft, Width, Height, UV)
        ffichecks.checkcdata(1, TopLeft, "Vector")
        Width = ffichecks.checknumber(2, Width)
        Height = ffichecks.checknumber(3, Height)
        local sq = SourceQuadT(
            ffichecks.copyvector(TopLeft),
            Vector(TopLeft.X + Width, TopLeft.Y),
            Vector(TopLeft.X, TopLeft.Y + Height),
            Vector(TopLeft.X + Width, TopLeft.Y + Height),
            UV and CoordinateSpace.NORMALIZED_UV or CoordinateSpace.PIXEL
        )
        return sq
    end, 
}, {
    __class = SourceQuadMT,
        __call = function(_, TopLeft, TopRight, BottomLeft, BottomRight, UV) 
        ffichecks.checkcdata(1, TopLeft, "Vector")
        ffichecks.checkcdata(2, TopRight, "Vector")
        ffichecks.checkcdata(3, BottomLeft, "Vector")
        ffichecks.checkcdata(4, BottomRight, "Vector")
        ffichecks.optboolean(UV, false)
        local sq = SourceQuadT(
            ffichecks.copyvector(TopLeft),
            ffichecks.copyvector(TopRight),
            ffichecks.copyvector(BottomLeft),
            ffichecks.copyvector(BottomRight),
            UV and CoordinateSpace.NORMALIZED_UV or CoordinateSpace.PIXEL
        )
        return sq 
    end,
})