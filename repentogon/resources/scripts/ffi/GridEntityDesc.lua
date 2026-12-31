ffi.cdef[[

    struct GridEntityDesc
    {
        int Type;
        unsigned int Variant;
        unsigned int State;
        int SpawnCount;
        unsigned int SpawnSeed;
        int VarData;
        bool Initialized;
        padding char[0x3];
        unsigned int VariableSeed;
    };  
    typedef struct GridEntityDesc* GridEntityDescPtr;
]]

local GridEntityDescMT
GridEntityDescMT = {
    __type = "GridEntityDesc",
}

local GridEntityDescT = ffi.metatype("struct GridEntityDesc", GridEntityDescMT)

GridEntityDescMT.__index = GridEntityDescMT

GridEntityDesc = setmetatable({}, {__class = GridEntityDescMT})