ffi.cdef [[
    struct BlendMode {
        private unsigned int Equation;
        private unsigned int RGBSourceFactor;
        private unsigned int RGBDestinationFactor;
        private unsigned int AlphaSourceFactor;
        private unsigned int AlphaDestinationFactor;
    };
]];

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local type = type

-- We load before enums, forgive the magic numbers
local blendModes = {
    {1, 0, 1, 0, 0},
    {1, 7, 1, 7, 0},
    {1, 1, 1, 1, 0},
    {0, 2, 0, 2, 0},
    {4, 7, 4, 7, 0}
}

local function checkValidBlendFactor(idx, factor)
    if factor < 0 or factor >= 10 then
        ffichecks.argerror(idx, "Invalid blend factor", 3)
    end
end

local function checkValidBlendEquation(idx, equation)
    if equation < 0 or equation >= 5 then
        ffichecks.argerror(idx, "Invalid equation", 3)
    end
end

local function setFactors(self, rgbSrc, rgbDst, alphaSrc, alphaDst, equation)
    ffi.setprivate(self, "RGBSourceFactor", rgbSrc)
    ffi.setprivate(self, "RGBDestinationFactor", rgbDst)
    ffi.setprivate(self, "AlphaSourceFactor", alphaSrc)
    ffi.setprivate(self, "AlphaDestinationFactor", alphaDst)
    ffi.setprivate(self, "Equation", equation)
end

local BlendModeMT
BlendModeMT = {
    __type = "BlendMode",
    SetMode = function(self, ...)
        local first = ...
        local parts
        if select("#", ...) > 1 then
            parts = { ... }
        elseif type(first) == "table" then
            parts = first
        else
            first = ffichecks.checknumber(1, first)
            local preset = blendModes[math.floor(first) + 1]
            if preset then
                setFactors(self, preset[1], preset[2], preset[3], preset[4], preset[5])
            end
            return
        end

        local rgbSrc = ffichecks.optnumber(parts[1], self.RGBSourceFactor)
        local rgbDst = ffichecks.optnumber(parts[2], self.RGBDestinationFactor)
        local alphaSrc = ffichecks.optnumber(parts[3], self.AlphaSourceFactor)
        local alphaDst = ffichecks.optnumber(parts[4], self.AlphaDestinationFactor)
        local equation = ffichecks.optnumber(parts[5], self.Equation)
        checkValidBlendFactor(1, rgbSrc)
        checkValidBlendFactor(2, rgbDst)
        checkValidBlendFactor(3, alphaSrc)
        checkValidBlendFactor(4, alphaDst)
        checkValidBlendEquation(5, equation)

        setFactors(self, rgbSrc, rgbDst, alphaSrc, alphaDst, equation)
    end,
}

BlendModeMT.__index = function(self, key)
    if key == "Flag1" or key == "RGBSourceFactor" then
        local result = ffi.getprivate(self, "RGBSourceFactor") return result
    end
    if key == "Flag2" or key == "RGBDestinationFactor" then
        local result = ffi.getprivate(self, "RGBDestinationFactor") return result
    end
    if key == "Flag3" or key == "AlphaSourceFactor" then
        local result = ffi.getprivate(self, "AlphaSourceFactor") return result
    end
    if key == "Flag4" or key == "AlphaDestinationFactor" then
        local result = ffi.getprivate(self, "AlphaDestinationFactor") return result
    end
    if key == "Equation" then
        local result = ffi.getprivate(self, "Equation") return result
    end
    return BlendModeMT[key]
end

BlendModeMT.__newindex = function(self, key, value)
    if key == "Flag1" or key == "RGBSourceFactor" then
        value = ffichecks.checkinteger(1, value)
        checkValidBlendFactor(1, value)
        ffi.setprivate(self, "RGBSourceFactor", value)
    end
    if key == "Flag2" or key == "RGBDestinationFactor" then
        value = ffichecks.checkinteger(1, value)
        checkValidBlendFactor(1, value)
        ffi.setprivate(self, "RGBDestinationFactor", value)
    end
    if key == "Flag3" or key == "AlphaSourceFactor" then
        value = ffichecks.checkinteger(1, value)
        checkValidBlendFactor(1, value)
        ffi.setprivate(self, "AlphaSourceFactor", value)
    end
    if key == "Flag4" or key == "AlphaDestinationFactor" then
        value = ffichecks.checkinteger(1, value)
        checkValidBlendFactor(1, value)
        ffi.setprivate(self, "AlphaDestinationFactor", value)
    end
    if key == "Equation" then
        value = ffichecks.checkinteger(1, value)
        checkValidBlendEquation(1, value)
        ffi.setprivate(self, "Equation", value)
    end
end

local BlendModeT = ffi.metatype("struct BlendMode", BlendModeMT)
BlendMode = setmetatable({
    New = function(srcRGB, dstRGB, srcAlpha, dstAlpha, equation) 
        srcRGB = ffichecks.optnumber(srcRGB, 1)
        dstRGB = ffichecks.optnumber(dstRGB, 0)
        srcAlpha = ffichecks.optnumber(srcAlpha, 1)
        dstAlpha = ffichecks.optnumber(dstAlpha, 0)
        equation = ffichecks.optnumber(equation, 0)

        checkValidBlendFactor(1, srcRGB)
        checkValidBlendFactor(2, dstRGB)
        checkValidBlendFactor(3, srcAlpha)
        checkValidBlendFactor(4, dstAlpha)
        checkValidBlendEquation(5, equation)

        local result = BlendModeT(equation, srcRGB, dstRGB, srcAlpha, dstAlpha) return result
    end,
    NewFromType = function(blendType) 
        blendType = ffichecks.checknumber(1, blendType)
        
        blendType = math.floor(blendType)
        if blendType < 0 or blendType > 4 then
            ffichecks.argerror(1, string.format("invalid blend type %d", blendType))
        end
    
        local mode = blendModes[blendType + 1]
        local result = BlendModeT(mode[5], mode[1], mode[2], mode[3], mode[4]) return result
    end,
}, {
    __class = BlendModeMT,
})