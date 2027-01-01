ffi.cdef [[
    struct OptionsConfig {
        float MusicVolume : 0x18;
        float SFXVolume : 0x1c;
        float MapOpacity : 0x20;
        bool Fullscreen : 0x24;
        bool Filter : 0x25;
        float Gamma : 0x28;
        float Exposure : 0x2c;
        float Brightness : 0x30;
        float Contrast : 0x34;
        int DisplayPopups : 0x3c;
        bool FoundHUD : 0x40;
        int CameraStyle : 0x44;
        int ExtraHUDStyle : 0x48;
        float HUDOffset : 0x4c;
        bool RumbleEnabled : 0x52;
        bool ChargeBars : 0x53;
        bool BulletVisibility : 0x54;
        bool AimLockEnabled : 0x55;
        int TouchMode : 0x58;
        bool DebugConsoleEnabled : 0x5c;
        bool VSync : 0x5d;
        bool PauseOnFocusLost : 0x5f;
        bool MouseControl : 0x60;
        uint32_t MaxScale : 0x64;
        uint32_t MaxRenderScale : 0x68;
        int WindowWidth : 0x6c;
        int WindowHeight : 0x70;
        int WindowPosX : 0x74;
        int WindowPosY : 0x78;
        uint32_t ConsoleFont : 0x7c;
        bool FadedConsoleDisplay : 0x80;
        bool SaveCommandHistory : 0x81;
        bool UseBorderlessFullscreen : 0x82;
        bool BossHPOnBottom : 0x8e;
        int AnnouncerVoiceMode : 0x90;
        int JacobEsauControls : 0x94;
        bool AscentVoiceOver : 0x98;
        int OnlineHUD : 0x9c;
        bool StreamerMode : 0xa0;
        int OnlinePlayerVolume : 0xa4;
        int OnlinePlayerOpacity : 0xa8;
        bool OnlineChatEnabled : 0xac;
        bool OnlineChatFilterEnabled : 0xad;
        int OnlineColorSet : 0xb0;
        int OnlineInputDelay : 0xb4;
    } : 0xbc;

    struct OptionsConfig* L_Options_Get();
    const char* L_Options_GetLanguage();
    void L_Options_SetFullscreen(bool);
    void L_Options_SetVSync(bool);
    void L_Options_SetMusicVolume(float);
    void L_Options_ClearSFXVolumeModifier();
    bool L_Options_GetRepentogonOption(int);
    void L_Options_SetRepentogonOption(int, bool);
]]

local ffi = ffi
local repentogon = ffidll
local ffichecks = ffichecks
local error = error

local options
local function Config()
    if options == nil then
        options = repentogon.L_Options_Get()
    end
    return options
end

local getters = {}
local setters = {}

local function CheckedBool(name, writable)
    getters[name] = function()
        return Config()[name]
    end
    if writable then
        setters[name] = function(value)
            Config()[name] = ffichecks.checkboolean(1, value)
        end
    end
end

local function Number(name, writable)
    getters[name] = function()
        return Config()[name]
    end
    if writable then
        setters[name] = function(value)
            value = ffichecks.checknumber(1, value)
            Config()[name] = value
        end
    end
end

local function Integer(name, writable, min, max)
    getters[name] = function()
        return Config()[name]
    end
    if writable then
        setters[name] = function(value)
            value = ffichecks.checkinteger(1, value)
            if min and value < min then
                value = min
            end
            if max and value > max then
                value = max
            end
            Config()[name] = value
        end
    end
end

local function Clamped(name, min, max, apply)
    getters[name] = function()
        return Config()[name]
    end
    setters[name] = function(value)
        value = ffichecks.checknumber(1, value)
        if value < min then
            value = min
        end
        if value > max then
            value = max
        end
        if apply then
            apply(value)
        else
            Config()[name] = value
        end
    end
end

local function Unsigned(name, min, max)
    Integer(name, true, min, max)
    local set = setters[name]
    setters[name] = function(value)
        set(ffichecks.checkinteger(1, value) % 4294967296)
    end
end

getters.Language = function()
    local result = ffi.string(repentogon.L_Options_GetLanguage()) return result
end
setters.Language = function()
    error("'Language' is read-only", 0)
end

Integer("JacobEsauControls", true, 0, 1)
CheckedBool("DebugConsoleEnabled", true)
CheckedBool("UseBorderlessFullscreen", true)
CheckedBool("SaveCommandHistory", true)
CheckedBool("FadedConsoleDisplay", true)
Unsigned("ConsoleFont", 0, 2)
Unsigned("MaxRenderScale", 1, 99)
Unsigned("MaxScale", 1, 99)
Integer("AnnouncerVoiceMode", true, 0, 2)
CheckedBool("MouseControl", true)
CheckedBool("PauseOnFocusLost", true)
CheckedBool("BulletVisibility", true)
CheckedBool("ChargeBars", true)
CheckedBool("RumbleEnabled", true)
CheckedBool("FoundHUD", true)
Integer("ExtraHUDStyle", true, 0, 2)
Integer("CameraStyle", true, 1, 2)
Integer("DisplayPopups", true, 0, 2)
Clamped("Gamma", 0.5, 1.5)
CheckedBool("Filter", true)

getters.VSync = function()
    return Config().VSync
end
setters.VSync = function(value)
    repentogon.L_Options_SetVSync(not not value)
end

getters.Fullscreen = function()
    return Config().Fullscreen
end
setters.Fullscreen = function(value)
    repentogon.L_Options_SetFullscreen(not not value)
end

Clamped("HUDOffset", 0, 1)
Clamped("MapOpacity", 0, 1)
Clamped("MusicVolume", 0, 1, function(value)
    repentogon.L_Options_SetMusicVolume(value)
end)

getters.SFXVolume = function()
    return Config().SFXVolume
end
setters.SFXVolume = function(value)
    value = ffichecks.checknumber(1, value)
    if value < 0 then
        value = 0
    end
    if value > 1 then
        value = 1
    end

    Config().SFXVolume = math.floor(value * 10 + 0.5) / 10
    repentogon.L_Options_ClearSFXVolumeModifier()
end

Integer("OnlineHUD")
CheckedBool("StreamerMode")
CheckedBool("OnlineChatEnabled")
Integer("OnlinePlayerVolume")
Integer("OnlinePlayerOpacity")
Integer("OnlineColorSet")
Integer("OnlineInputDelay")
Number("Exposure", true)
Number("Brightness", true)
Number("Contrast", true)
CheckedBool("BossHPOnBottom", true)
Integer("TouchMode", true)
CheckedBool("AimLockEnabled", true)
CheckedBool("AscentVoiceOver", true)
CheckedBool("OnlineChatFilterEnabled")
Integer("WindowWidth", true)
Integer("WindowHeight", true)
Integer("WindowPosX", true, 8, 65535)
Integer("WindowPosY", true, 8, 65535)

local function RepentogonOption(name, index, writable)
    getters[name] = function()
        local result = repentogon.L_Options_GetRepentogonOption(index) return result
    end
    if writable then
        setters[name] = function(value)
            repentogon.L_Options_SetRepentogonOption(index, ffichecks.checkboolean(1, value))
        end
    end
end

RepentogonOption("BetterVoidGeneration", 0, true)
RepentogonOption("HushPanicStateFix", 1, true)
RepentogonOption("StatHUDPlanetarium", 2, true)
RepentogonOption("QuickRoomClear", 3, true)
RepentogonOption("PreventModUpdates", 4, false)

--Vanilla Features Toggles
RepentogonOption("AbyssRework", 5, false)
RepentogonOption("MegaBeanRework", 6, false)
RepentogonOption("LilPortalRework", 7, false)
RepentogonOption("TammysHeadQuickUse", 8, false)
RepentogonOption("LemonMishapPuddle", 9, false)
RepentogonOption("MilkRework", 10, false)
RepentogonOption("TaintedLazarusFlipCharge", 11, false)
RepentogonOption("PortableSlotSlotMachineReward", 12, false)
RepentogonOption("VoidCharge", 13, false)
RepentogonOption("EpiphoraSmoothTears", 14, false)
RepentogonOption("GodsFleshRework", 15, false)
RepentogonOption("HushyRadialShots", 16, false)
RepentogonOption("ItHurtsBloodCreep", 17, false)
RepentogonOption("EvilCharmHazardImmunity", 18, false)
RepentogonOption("LingerBeanCloudRework", 19, false)
RepentogonOption("JupiterHeal", 20, false)
RepentogonOption("ButterBeanRecharge", 21, false)
RepentogonOption("TheBeanRecharge", 22, false)
RepentogonOption("KidneyBeanRecharge", 23, false)
RepentogonOption("DeadBirdRoomPersistence", 24, false)
RepentogonOption("DataminerGlitchedReroll", 25, false)
RepentogonOption("MarkPactEvilItems", 26, false)
RepentogonOption("ItemQualityChanges", 27, false)
RepentogonOption("ItemTagChanges", 28, false)
RepentogonOption("DeliriousBossRework", 29, false)
RepentogonOption("MotherVoidPortal", 30, false)
RepentogonOption("CardReadingShopPortal", 31, false)
RepentogonOption("RestockMachineSingleRestock", 32, false)
RepentogonOption("EdensBlessingItemCap", 33, false)
RepentogonOption("BerkanoAbyssLocusts", 34, false)
RepentogonOption("CodWormHiding", 35, false)
RepentogonOption("KinetiOnScreen", 36, false)
RepentogonOption("BloodCultistOnScreen", 37, false)
RepentogonOption("MegaFattyRedPukeHeight", 38, false)
RepentogonOption("SirenCharmHeartIncubus", 39, false)
RepentogonOption("AmnesiaHorsePillUnidentify", 40, false)
RepentogonOption("SharpPlugBleedingHearts", 41, false)
RepentogonOption("WheelOfFortuneCraneGame", 42, false)
RepentogonOption("PunchingBagBlockShots", 43, false)
RepentogonOption("TaintedLostPoolNoHourglassShadows", 44, false)
RepentogonOption("MeatCleaverAngelKeyPiece", 45, false)
RepentogonOption("MarsDashRework", 46, false)
RepentogonOption("JarOfWispsRework", 47, false)
RepentogonOption("GlitchedCrownPauseCycle", 48, false)
RepentogonOption("StarOfBethlehemHallowedGroundBoost", 49, false)
RepentogonOption("BeanWispsExpire", 50, false)
RepentogonOption("EnemySpawnIndicators", 51, false)
RepentogonOption("GoldenKeyBombBeggarPayment", 52, false)
RepentogonOption("BossThematicDrops", 53, false)
RepentogonOption("LudovicoShotSpeed", 54, false)
RepentogonOption("GreedShopD20Rarity", 55, false)
RepentogonOption("ProtectedStartingItems", 56, false)
RepentogonOption("ClickerStartingItems", 57, false)
RepentogonOption("NewSoundEffects", 58, false)

local OptionsT = {
    __propget = getters,
    __propset = setters,
}
OptionsT.__index = function(_, key)
    local getter = OptionsT.__propget[key]
    if getter then
        return getter()
    end
end
OptionsT.__newindex = function(_, key, value)
    local setter = OptionsT.__propset[key]
    if setter then
        setter(value)
        return
    end
    error(string.format("no writable variable '%s'", tostring(key)), 0)
end

Options = setmetatable(OptionsT, OptionsT)
