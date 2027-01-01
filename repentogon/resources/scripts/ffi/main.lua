-- Aw yeah, this is happening!
ffidll = ffi.load("zhlREPENTOGON")
ffichecks = {}
local ffichecks = ffichecks
local lffi = ffi
local lffi_istype = ffi.istype
local pcall = pcall
local error, type, tonumber, tostring = error, type, tonumber, tostring
local ipairs = ipairs
local math_floor = math.floor
local string_match = string.match

local debug_getinfo = debug.getinfo

local ctypeCache = {}
local function resolveCtype(ctype)
	if type(ctype) ~= "string" then return ctype end
	local cached = ctypeCache[ctype]
	if cached then return cached end
	local resolved
	local ok, r = pcall(lffi.typeof, ctype)
	if ok then
		resolved = r
	else
		for _, pre in ipairs({ "struct ", "union ", "enum " }) do
			local ok2, r2 = pcall(lffi.typeof, pre .. ctype)
			if ok2 then resolved = r2; break end
		end
	end
	ctypeCache[ctype] = resolved
	return resolved
end

ffichecks.gettype = function(var)
	local t = type(var)
	if t == "cdata" or t == "userdata" then
		local ok, ct = pcall(lffi.typeof, var)
		if ok and ct then t = tostring(ct) end
	end
	return t
end

ffichecks.checktype = function(index, val, typ, level)
	local t = type(val)
	if t ~= typ then
		error(string.format("bad argument #%d to '%s' (%s expected, got %s)", index, debug_getinfo(level or 2).name, typ, t), (level or 2)+1)
	end
end

ffichecks.argerror = function(index, err, level)
	error(string.format("bad argument #%d to '%s' (%s)", index, debug_getinfo(level or 2).name, err), (level or 2) +1)
end

ffichecks.istype = function(var, typ)
	return type(var) == typ
end

ffichecks.selferror = function(name, self)
	local got = ffichecks.gettype(self)
	got = string_match(got, "struct ([%w_]+)") or got
	local level = 2
	local info = debug_getinfo(level, "S")
	while info and (info.what == "C" or string_match(info.source, "scripts[/\\]ffi[/\\]")) do
		level = level + 1
		info = debug_getinfo(level, "S")
	end
	error(name .. " expected, got " .. got, info and level or 0)
end

local SelfError = ffichecks.selferror
ffichecks.checkself = function(self, ctype, name)
	if not lffi_istype(ctype, self) then
		SelfError(name, self)
	end
	return self
end

local lffi_getprivate = lffi.getprivate
ffichecks.fieldgetter = function(name)
	return function(self, field)
		local ok, result = pcall(lffi_getprivate, self, field)
		if not ok then
			SelfError(name, self)
		end
		return result
	end
end

ffichecks.isnil = function(var) return ffichecks.istype(var, "nil") end
ffichecks.isnullptr = function(cdata) return cdata == nil end
ffichecks.isnumber = function(var) return ffichecks.istype(var, "number") end
ffichecks.isstring = function(var) return ffichecks.istype(var, "string") end
ffichecks.isboolean = function(var) return ffichecks.istype(var, "boolean") end
ffichecks.istable = function(var) return ffichecks.istype(var, "table") end
ffichecks.iscdata = function(var, ctype)
	if not var then return false end
	local ct = resolveCtype(ctype)
	if ct and lffi.istype(ct, var) then
		return true
	end
	-- Also accept a pointer to the target type (reference cdata).
	if type(var) == "cdata" then
		local ptr = resolveCtype(ctype .. "*")
		if ptr and lffi.istype(ptr, var) then
			return true
		end
	end
	return false
end

ffichecks.checknumber = function(index, val, level)
	if type(val) == "number" then return val end
	local n = type(val) == "string" and tonumber(val)
	if n then return n end
	ffichecks.checktype(index, val, "number", (level or 2)+1)
end
ffichecks.checkfunction = function(index, val, level) ffichecks.checktype(index, val, "function", (level or 2)+1) end
ffichecks.checkstring = function(index, val, level)
	if type(val) == "number" then local result = tostring(val) return result end
	ffichecks.checktype(index, val, "string", (level or 2)+1)
	return val
end
ffichecks.checkboolean = function(index, val, level)
	if val == nil then return false end
	return not not val
end
ffichecks.checktable = function(index, val, level) ffichecks.checktype(index, val, "table", (level or 2)+1) end
ffichecks.checkinteger = function(index, val, level)
	if type(val) == "number" and val == math_floor(val) then return val end
	if type(val) == "string" then
		local n = tonumber(val)
		if type(n) == "number" and n == math_floor(n) then return n end
	end
	error(string.format("bad argument #%d to '%s' (integer expected, got %s)", index, debug_getinfo(level or 2).name, type(val)), (level or 2)+1)
end

local int64Type = lffi.typeof("int64_t")
local uint64Type = lffi.typeof("uint64_t")

ffichecks.checkinteger64 = function(index, val, level)
	if type(val) == "number" or lffi.istype(int64Type, val) or lffi.istype(uint64Type, val) then
		return val
	end
	ffichecks.argerror(index, "integer expected, got " .. ffichecks.gettype(val), (level or 2) + 1)
end

-- 64 bit values are numbers while they are exact, and int64_t after that
local MAX_EXACT = 9007199254740992LL
ffichecks.flags64 = function(value)
	local signed = lffi.cast(int64Type, value)
	if signed >= -MAX_EXACT and signed <= MAX_EXACT then
		local result = tonumber(signed) return result
	end
	return signed
end

ffichecks.checkcdata = function(idx, var, ctype, allownil, level)
	if not (ffichecks.iscdata(var, ctype) or (allownil and ffichecks.isnil(var))) then
		local t = ffichecks.gettype(var)

		error(string.format("bad argument #%d to '%s' (%s expected, got %s)", idx, debug_getinfo(level or 2).name, tostring(ctype), t), (level or 2)+1)
	end
end

ffichecks.callcdatafunc = function(this, cdata, ctype, cfunc)
	ffichecks.checkcdata(2, cdata, ctype)
	cfunc(this, cdata)
end

ffichecks.optnumber = function(var, opt)
	if ffichecks.isnumber(var) then
		return var
	end
	return type(var) == "string" and tonumber(var) or opt
end
local MAX_INTEGER = 9007199254740992
ffichecks.mathtype = function(val)
	if type(val) ~= "number" then return nil end
	return (val <= MAX_INTEGER and val >= -MAX_INTEGER and val % 1 == 0) and "integer" or "float"
end
ffichecks.optinteger = function(var, opt)
	if ffichecks.mathtype(var) == "integer" then
		return var
	end
	if type(var) == "string" then
		local n = tonumber(var)
		if ffichecks.mathtype(n) == "integer" then return n end
	end
	return opt
end
ffichecks.optboolean = function(var, opt)
	if var == nil then
		return opt
	end
	-- Cheap enough coercion for me
	return not not var
end
ffichecks.optstring = function(var, opt)
	if ffichecks.isstring(var) then
		return var
	end
	if ffichecks.isnumber(var) then
		local result = tostring(var) return result
	end
	return opt
end
ffichecks.optcdata = function(var, cdata, opt)
	if ffichecks.iscdata(var, cdata) then
		return var
	end
	return opt
end
ffichecks.wrap = function(ptr, ctype)
    if ptr == nil or lffi.cast("void*", ptr) == nil then return nil end
    local o = ctype()
    lffi.copy(o, ptr, lffi.sizeof(ctype))
    return o
end

ffichecks.vectorsize = function(first, last, elemSize)
	if first == nil then return 0 end
	return tonumber(lffi.cast("const char*", last) - lffi.cast("const char*", first)) // elemSize
end
ffichecks.vectortotable = function(first, last, elemSize)
	local result = {}
	for i = 0, ffichecks.vectorsize(first, last, elemSize) - 1 do
		result[i + 1] = lffi.getprivate(first, i)
	end
	return result
end

lffi.cdef [[
	struct StdString {
		private char Storage[0x18];
	} : 0x18;

	const char* L_StdString_CStr(const struct StdString*);
	void L_StdString_Assign(struct StdString*, const char*);
	void L_Isaac_DebugString(const char*);
	const uint32_t* L_LuaEngine_GetPointerMask();
    int L_EntityConfig_GetBossCount();
]]

local repentogon = ffidll
ffichecks.stdstring = function(str)
	local result = lffi.string(repentogon.L_StdString_CStr(str)) return result
end

ffichecks.copyvector = function(vector)
	return Vector(vector.X, vector.Y)
end

local function loadmodule(name)
	local ok, err = pcall(require, "ffi." .. name)
	if not ok then
		repentogon.L_Isaac_DebugString(string.format("[ERROR] Failed to load %s: %s\n", name, tostring(err)))
	end
end

local metatypes = {}
local metatypeclass = {}
ffichecks.metatypeclass = metatypeclass
local ffi_metatype = lffi.metatype
lffi.metatype = function(ct, mt)
	metatypes[#metatypes + 1] = mt
	local finalizer = rawget(mt, "__gc")
	if finalizer then
		local class, type = mt, type
		class.__gc = nil
		mt = {}
		for key, value in pairs(class) do
			if type(key) == "string" and key:sub(1, 2) == "__" then
				mt[key] = value
			end
		end
		mt.__gc = finalizer
		mt.__index = function(self, key)
			local index = class.__index
			if type(index) == "function" then
				return index(self, key)
			end
			return index[key]
		end
		metatypes[#metatypes + 1] = mt
		metatypeclass[mt] = class
	end
	return ffi_metatype(ct, mt)
end

lffi.cdef [[
	unsigned int L_Entity_GetResultsCount();
	struct Entity* L_Entity_GetResult(unsigned int);
]]

do
	local typeof, istype, cast, tonumber, getmetatable, error = lffi.typeof, lffi.istype, lffi.cast, tonumber, getmetatable, error
	local voidptr = typeof("void*")

	local entityPointers = {}
	for i, name in ipairs({
		"Entity", "EntityBomb", "EntityDelirium", "EntityEffect", "EntityFamiliar", "EntityKnife", "EntityLaser",
		"EntityNPC", "EntityPickup", "EntityPlayer", "EntityProjectile", "EntitySlot", "EntityTear",
	}) do
		lffi.cdef("struct " .. name .. ";")
		entityPointers[i] = typeof("struct " .. name .. "*")
	end

	local pointerById = {}
	local function IsEntity(value)
		if getmetatable(value) ~= "ffi" then
			return false
		end
		local id = tonumber(typeof(value))
		local pointer = pointerById[id]
		if pointer == nil then
			pointer = false
			for i = 1, #entityPointers do
				if istype(entityPointers[i], value) then
					pointer = entityPointers[i]
					break
				end
			end
			pointerById[id] = pointer
		end
		return pointer and istype(pointer, value)
	end

	ffichecks.entitytopointer = function(entity)
		if entity == nil then
			return nil
		end
		if IsEntity(entity) then
			local result = cast(voidptr, entity) return result
		end
		error("Entity expected, got " .. ffichecks.gettype(entity), 3)
	end
	ffichecks.checkentity = function(index, entity, level)
		if entity ~= nil and IsEntity(entity) then
			local result = cast(voidptr, entity) return result
		end
		ffichecks.argerror(index, "Entity expected, got " .. ffichecks.gettype(entity), (level or 2) + 1)
	end

	local function ClassToPointer(name)
		local pointer = typeof("struct " .. name .. "*")
		return function(entity)
			if entity == nil then
				return nil
			end
			if istype(pointer, entity) then
				local result = cast(voidptr, entity) return result
			end
			error(name .. " expected, got " .. ffichecks.gettype(entity), 3)
		end
	end
	ffichecks.playertopointer = ClassToPointer("EntityPlayer")
	ffichecks.pickuptopointer = ClassToPointer("EntityPickup")
	ffichecks.effecttopointer = ClassToPointer("EntityEffect")

	local function PointerToClass(name)
		local class = typeof("struct " .. name .. "*")
		return function(pointer)
			if pointer == nil then
				return nil
			end
			local result = cast(class, pointer) return result
		end
	end
	ffichecks.pointertoentity = PointerToClass("Entity")
	ffichecks.pointertoplayer = PointerToClass("EntityPlayer")
	ffichecks.pointertonpc = PointerToClass("EntityNPC")
	ffichecks.pointertoeffect = PointerToClass("EntityEffect")
end

ffichecks.entityresults = function()
	local results = {}
	for i = 0, repentogon.L_Entity_GetResultsCount() - 1 do
		results[i + 1] = repentogon.L_Entity_GetResult(i)
	end
	return results
end

loadmodule("Isaac")
loadmodule("Vector")
loadmodule("VectorList")
loadmodule("GridEntityDesc")
loadmodule("KColor")
loadmodule("Color")
loadmodule("PosVel")
loadmodule("BitSet128")
loadmodule("RNG")
loadmodule("ItemConfigCostume")
loadmodule("ItemConfigItem")
loadmodule("TearParams")
loadmodule("ProjectileParams")
loadmodule("ActiveItemDesc")
loadmodule("QueueItemData")
loadmodule("TemporaryEffect")
loadmodule("TemporaryEffects")
loadmodule("AnimationFrame")
loadmodule("AnimationLayer")
loadmodule("AnimationData")
loadmodule("Shader")
loadmodule("DestinationQuad")
loadmodule("SourceQuad")
loadmodule("Image")
loadmodule("NullFrame")
loadmodule("BlendMode")
loadmodule("LayerState")
loadmodule("AnimationState")
loadmodule("Sprite")
loadmodule("EntityRef")	
loadmodule("GridEntity.GridEntity")
loadmodule("GridEntity.GridEntityDecoration")
loadmodule("GridEntity.GridEntityDoor")
loadmodule("GridEntity.GridEntityFire")
loadmodule("GridEntity.GridEntityGravity")
loadmodule("GridEntity.GridEntityLock")
loadmodule("GridEntity.GridEntityPit")
loadmodule("GridEntity.GridEntityPoop")
loadmodule("GridEntity.GridEntityPressurePlate")
loadmodule("GridEntity.GridEntityRock")
loadmodule("GridEntity.GridEntitySpikes")
loadmodule("GridEntity.GridEntityStairs")
loadmodule("GridEntity.GridEntityStatue")
loadmodule("GridEntity.GridEntityTeleporter")
loadmodule("GridEntity.GridEntityTNT")	
loadmodule("GridEntity.GridEntityTrapDoor")
loadmodule("GridEntity.GridEntityWall")
loadmodule("GridEntity.GridEntityWeb")
loadmodule("Camera")
loadmodule("RailManager")
loadmodule("ColorModifier")
loadmodule("Room.LRoomAreaDesc")
loadmodule("Room.LRoomTileDesc")
loadmodule("Backdrop")
loadmodule("FXParams")
loadmodule("FXLayers")
loadmodule("Room.RoomConfigEntry")
loadmodule("Room.RoomConfigSpawn")
loadmodule("Room.RoomConfigRoom")
loadmodule("Room.RoomConfigSet")
loadmodule("Room.RoomConfigStage")
loadmodule("Room.RoomConfig")
loadmodule("Room.RoomDescriptor")
loadmodule("Room.RoomTransition")
loadmodule("EntityList")
loadmodule("Room.Room")
loadmodule("Input")
loadmodule("SFXManager")
loadmodule("MusicManager")
loadmodule("Ambush")
loadmodule("Menus.MenuManager")
loadmodule("Menus.BestiaryMenu")
loadmodule("Menus.ChallengeMenu")
loadmodule("Menus.CharacterMenu")
loadmodule("Menus.CollectionMenu")
loadmodule("Menus.ControllerSelectMenu")
loadmodule("Menus.CustomChallengeMenu")
loadmodule("Menus.CutscenesMenu")
loadmodule("Menus.DailyChallengeMenu")
loadmodule("Menus.KeyConfigMenu")
loadmodule("Menus.MainMenu")
loadmodule("Menus.ModsMenu")
loadmodule("Menus.OptionsMenu")
loadmodule("Menus.PauseMenu")
loadmodule("Menus.SaveMenu")
loadmodule("Menus.SpecialSeedsMenu")
loadmodule("Menus.StatsMenu")
loadmodule("Menus.TitleMenu")
loadmodule("EntityDesc")
loadmodule("ChallengeParam")
loadmodule("HUD.Minimap")
loadmodule("HUD.MinimapIcon")
loadmodule("HUD.ScoreSheet")
loadmodule("StageTransition")
loadmodule("NightmareScene")
loadmodule("ItemOverlay")
loadmodule("Console")
loadmodule("PersistentGameData")
loadmodule("DailyChallenge")
loadmodule("Capsule")
loadmodule("Shape")
loadmodule("DebugRenderer")
loadmodule("ColorParams")
loadmodule("LootListEntry")
loadmodule("LootList")
loadmodule("WeightedOutcomePicker")
loadmodule("MultiShotParams")
loadmodule("History")
loadmodule("PocketItem")
loadmodule("ProceduralItems.ProceduralEffect")
loadmodule("ProceduralItems.ProceduralItem")
loadmodule("ProceduralItems.ProceduralItemManager")
loadmodule("LevelGenerator.LevelGeneratorRoom")
loadmodule("LevelGenerator.LevelGeneratorEntry")
loadmodule("LevelGenerator.LevelGeneratorParams")
loadmodule("LevelGenerator.LevelGenerator")
loadmodule("LevelGenerator.DungeonGenerator")
loadmodule("BossPool")
loadmodule("CostumeSpriteDesc")
loadmodule("GenericPrompt")
loadmodule("BeamRenderer")
loadmodule("HUD.PlayerHUDHeart")
loadmodule("HUD.PlayerHUD")
loadmodule("HUD.HUDMessage")
loadmodule("HUD.HistoryHUD")
loadmodule("HUD.MinimapConfig")
loadmodule("HUD.HUD")
loadmodule("Weapon")
loadmodule("EntitySaveState.EntitySaveState")
loadmodule("EntitySaveState.EntitiesSaveStateVector")
loadmodule("EntitySaveState.GridEntitiesSaveStateVector")
loadmodule("EntityConfig.EntityConfigEntity")
loadmodule("EntityConfig.EntityConfigPlayer")
loadmodule("EntityConfig.EntityConfigBaby")
loadmodule("EntityConfig.EntityConfig")
loadmodule("EntityConfig.EntityConfigBoss")
loadmodule("EntityConfig.EntityConfigBossAlt")
loadmodule("ImGui")
loadmodule("Renderer.Transformer")
loadmodule("Renderer.SurfaceRenderController")
loadmodule("Renderer.Renderer")
loadmodule("Seeds")
loadmodule("Font.FontRenderSettings")
loadmodule("Font.Font")
loadmodule("ItemConfig.ItemConfigCard")
loadmodule("ItemConfig.ItemConfigPillEffect")
loadmodule("ItemConfig.ItemConfigList")
loadmodule("ItemConfig.CardConfigList")
loadmodule("ItemConfig.PillConfigList")
loadmodule("ItemConfig.ItemConfig")
loadmodule("PlayerManager")
loadmodule("ItemPool")
loadmodule("Level")
loadmodule("Game")
loadmodule("Pathfinder")
loadmodule("Entity.Entity")
loadmodule("Entity.EntityProjectile")
loadmodule("Entity.EntityTear")
loadmodule("Entity.EntityBomb")
loadmodule("Entity.EntityKnife")
loadmodule("HomingLaser")
loadmodule("Entity.EntityLaser")
loadmodule("Entity.EntityEffect")
loadmodule("Entity.EntityPickup")
loadmodule("Entity.EntityFamiliar")
loadmodule("Entity.EntitySlot")
loadmodule("Entity.EntityNPC")
loadmodule("Entity.EntityDelirium")
loadmodule("Options")
loadmodule("Entity.EntityPlayer")
loadmodule("EntityPtr")

lffi.metatype = ffi_metatype

-- Thank you APIOverride, very cool!
local function IndexCall(t, _, k)
	return t[k]
end
local function NilIndex() end
for _, mt in ipairs(metatypes) do
	local index = rawget(mt, "__index")
	if type(index) == "table" then
		local meta = getmetatable(index)
		if meta == nil then
			meta = {}
			setmetatable(index, meta)
		end
		if rawget(meta, "__call") == nil then
			meta.__call = IndexCall
		end
		if rawget(meta, "__index") == nil then
			meta.__index = NilIndex
		end
	end
end

local function InstallPropertyTable(mt, isSet)
	local key = isSet and "__propset" or "__propget"
	if rawget(mt, key) ~= nil then
		return
	end

	local handlerKey = isSet and "__newindex" or "__index"
	local original = rawget(mt, handlerKey)
	if type(original) ~= "function" then
		original = nil
	end

	local hooked = false
	local properties
	properties = setmetatable({}, {
		__index = function(_, name)
			if isSet then
				return function(self, value)
					if original then
						return original(self, name, value)
					end
					self[name] = value
				end
			end
			return function(self)
				if original then
					return original(self, name)
				end
				return self[name]
			end
		end,
		__newindex = function(t, name, accessor)
			rawset(t, name, accessor)
			if original and not hooked then
				hooked = true
				if isSet then
					rawset(mt, handlerKey, function(self, k, v)
						local accessor = rawget(properties, k)
						if accessor then
							return accessor(self, v)
						end
						return original(self, k, v)
					end)
				else
					rawset(mt, handlerKey, function(self, k)
						local accessor = rawget(properties, k)
						if accessor then
							return accessor(self)
						end
						return original(self, k)
					end)
				end
			end
		end,
	})
	rawset(mt, key, properties)
end

for _, mt in ipairs(metatypes) do
	InstallPropertyTable(mt, false)
	InstallPropertyTable(mt, true)
end

local function NoIterate() end
local function EmptyIpairs(object)
	return NoIterate, object, 0
end
for _, mt in ipairs(metatypes) do
	if rawget(mt, "__ipairs") == nil then
		rawset(mt, "__ipairs", EmptyIpairs)
	end
end


ffichecks.ptrhash = function(CGetPtrHash)
	local rawgetmetatable = getmetatable
	local typeof, cast, tonumber = lffi.typeof, lffi.cast, tonumber
	local uintptrT = typeof("uintptr_t")
	local mask = repentogon.L_LuaEngine_GetPointerMask()
	local pointerTypes = {}
	for _, name in ipairs({
		"Entity", "EntityBomb", "EntityDelirium", "EntityEffect", "EntityFamiliar", "EntityKnife", "EntityLaser",
		"EntityNPC", "EntityPickup", "EntityPlayer", "EntityProjectile", "EntitySlot", "EntityTear",
		"GridEntity", "GridEntityDecoration", "GridEntityDoor", "GridEntityFire", "GridEntityGravity", "GridEntityLock",
		"GridEntityPit", "GridEntityPoop", "GridEntityPressurePlate", "GridEntityRock", "GridEntitySpikes",
		"GridEntityStairs", "GridEntityStatue", "GridEntityTNT", "GridEntityTeleporter", "GridEntityTrapDoor",
		"GridEntityWall", "GridEntityWeb",
	}) do
		local ok, ctype = pcall(typeof, "struct " .. name .. "*")
		if ok then pointerTypes[tonumber(ctype)] = true end
	end
	return function(object)
		if rawgetmetatable(object) == "ffi" and pointerTypes[tonumber(typeof(object))] then
			local result = tonumber(cast(uintptrT, object)) ~ mask[0] return result
		end
		local result = CGetPtrHash(object) return result
	end
end

ffichecks.pointertoentity = nil
ffichecks.pointertoplayer = nil
ffichecks.pointertonpc = nil
ffichecks.pointertoeffect = nil
ffi = nil
ffidll = nil
