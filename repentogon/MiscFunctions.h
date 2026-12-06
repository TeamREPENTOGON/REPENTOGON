#pragma once
#include "Version.h"
#include <Log.h>
#include <IsaacRepentance.h>
#include <Windows.h>

#include <iterator>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <optional>
#include "document.h" // rapidjson
#include "Patches/LoadingScreen.h"
#include <type_traits>
#include <array>
#include <string_view>
#include <charconv>
#include <utility>
#include "Utils/StringUtils.h"

extern std::string GetUserPath();

namespace REPENTOGON {
	static auto gameStartTime = std::chrono::high_resolution_clock::now();
	static std::string optionsPath(GetUserPath() + "/Documents/My Games/Binding of Isaac Repentance+/Repentogon/");
	extern char stocktitle[256];
	extern char moddedtitle[256];

	static void ChangeWindowTitle(const char* text) {
		snprintf(stocktitle, sizeof(stocktitle), "The Binding of Isaac: REPENTOGON (%s-%s)%s", &g_GameVersionString, CMAKE_REPENTOGON_VERSION, text);
		if (_GLFWwindow* window = g_KAGE_Graphics_Manager._window) {
			SetWindowTextA((HWND)window->HWND, stocktitle);
		}
	}

	static void SetStockWindowTitle() {
		if (_GLFWwindow* window = g_KAGE_Graphics_Manager._window) {
			SetWindowTextA((HWND)window->HWND, stocktitle);
		}
	};

	template <typename T>
	static void AssertStructSizeFromVector(std::vector<T>& vector)
	{
#ifndef NDEBUG
		uintptr_t* data = reinterpret_cast<uintptr_t*>(&vector);
		uintptr_t begin = data[0];
		uintptr_t end = data[1];
		uintptr_t capacity = data[2];

		assert((end - begin) % sizeof(T) == 0);
		assert((capacity - begin) % sizeof(T) == 0);
#endif // !NDEBUG
	}

	inline std::string FloatToStringPrecision(float number, int precision) {
		std::stringstream ss;
		ss << std::fixed << std::setprecision(precision) << number;
		return ss.str();
	}

	template <typename NewType, typename OldType>
	static inline NewType DynamicNumberCast(OldType value, std::optional<std::string>& error)
	{
		static_assert(std::is_arithmetic<NewType>::value, "NewType must be a number type");
		static_assert(std::is_arithmetic<OldType>::value, "OldType must be a number type");

		constexpr auto min = std::numeric_limits<NewType>::lowest();
		constexpr auto max = std::numeric_limits<NewType>::max();

		constexpr bool differentArithmeticType = std::is_integral<NewType>::value != std::is_integral<OldType>::value;

		error.reset();

		if constexpr (!std::is_signed<NewType>::value && std::is_signed<OldType>::value)
		{
			if (value < 0)
			{
				error = StringFormat("value \"%s\" is not unsigned", std::to_string(value).c_str());
				return 0;
			}
		}

		if constexpr (differentArithmeticType || (sizeof(NewType) < sizeof(OldType)))
		{
			if (value < static_cast<OldType>(min) || value > static_cast<OldType>(max))
			{
				error = StringFormat("value \"%s\" is not within numeric limits (%s, %s)", std::to_string(value).c_str(), std::to_string(min).c_str(), std::to_string(max).c_str());
				return 0;
			}
		}

		return static_cast<NewType>(value);
	}

	template<typename K, typename V, typename Key, std::enable_if_t<std::is_convertible_v<Key, K>, int> = 0>
	static inline V* FindInMap(std::unordered_map<K, V>& map, const Key& key)
	{
		auto it = map.find(key);
		if (it == map.end()) { return nullptr; }
		return &it->second;
	}

	template<typename K, typename V, typename Key, std::enable_if_t<std::is_convertible_v<Key, K>, int> = 0>
	static inline const V* FindInMap(const std::unordered_map<K, V>& map, const Key& key)
	{
		auto it = map.find(key);
		if (it == map.end()) { return nullptr; }
		return &it->second;
	}

	static void FinishProgressDisplay() {
		auto finish = std::chrono::high_resolution_clock::now();
		auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(finish - gameStartTime).count() / 1000.0f;
		ZHL::Log("STARTUP PROGRESS FINISHED: %s\n", std::to_string(diff).c_str());

		ChangeWindowTitle("");
	}

	static void UpdateProgressDisplay(const char* text) {
		auto finish = std::chrono::high_resolution_clock::now();
		auto diffTotal = std::chrono::duration_cast<std::chrono::milliseconds>(finish - gameStartTime).count() / 1000.0f;
		std::string formattedDiff(FloatToStringPrecision(diffTotal, 3));
		ZHL::Log("STARTUP PROGRESS: %s\t%s\n", text, formattedDiff.c_str());

		char newText[128];
		snprintf(newText, sizeof(newText), " - %s (cur startup time: %s s)", text, formattedDiff.c_str());
		ChangeWindowTitle(newText);
		LoadingScreen::SetStatus(text);
	}

    template <typename It, typename Rng>
    static void RandomShuffle(Rng& rng, It first, It last)
    {
        using Diff = typename std::iterator_traits<It>::difference_type;
        Diff length = last - first;

        for (Diff idx = length - 1; idx >= 1; --idx)
        {
            Diff shuffleIdx = rng.Next() % (idx + 1);
            std::swap(first[idx], first[shuffleIdx]);
        }
    }

	static std::string GetRGONGfxAbsolutePath(const char* relpath) {
		DWORD len = GetCurrentDirectoryW(0, nullptr);
		if (len == 0)
			return {};

		std::wstring wbase(len, L'\0');
		GetCurrentDirectoryW(len, wbase.data());
		wbase.pop_back();
		std::filesystem::path p = wbase;
		return p.string() + "/resources-repentogon/" + std::string(relpath);
	}

	static const char* GetRepentogonDataPath() {
		std::error_code err;
		bool existed = std::filesystem::is_directory(optionsPath.c_str());
		std::filesystem::create_directories(optionsPath.c_str(), err);
		if (err) {
			ZHL::Log("Error %s creating Repentogon Save directory: %s\n", err.message().c_str(), optionsPath.c_str());
			return "";
		}
		if (!existed) {
			ZHL::Log("Newly created REPENTOGON savedata folder @ %s\n", optionsPath.c_str());

			// The following code is only relevant for users where the game cannot access their user profile folder for some reason.
			// The vanilla game doesn't handle this too gracefully - it will fall back to creating its expected `Documents/My Games` path IN THE GAME'S INSTALLATION.
			// So you end up with something like: `D:\SteamLibrary\steamapps\common\The Binding of Isaac Rebirth\Documents\My Games\Binding of Isaac Repentance+\`
			// Previously REPENTOGON didn't follow this behaviour accurately, and also just crashed if the path contained unicode characters. We are more aligned now.
			// There's a good chance that these backwards-compatibility checks never actually come up in a way anyone would notice, but I'm playing it safe.
			try {
				// Case 1: Someone somehow had their save folder end up at `...\The Binding of Isaac Rebirth\Repentogon\Documents\...`
				// Would require GetUserProfile failing despite not containing unsupported unicode characters (which used to lead to a crash instead).
				// This would make it impossible to sync vanilla options and local saves, and re-installing REPENTOGON would delete everything.
				// We try to push this up one level now to use the same folder that the game uses. If someone seems to have had this case, copy back any missing files.
				const std::filesystem::path stupidOptionsPath("./Documents/My Games/Binding of Isaac Repentance+/Repentogon/");
				if (std::filesystem::exists(stupidOptionsPath) && !std::filesystem::equivalent(optionsPath, stupidOptionsPath)) {
					ZHL::Log("Copying from stupid save folder @ %s\n", stupidOptionsPath.string().c_str());
					std::filesystem::copy(stupidOptionsPath, optionsPath, std::filesystem::copy_options::recursive | std::filesystem::copy_options::skip_existing);
				}
			} catch (const std::filesystem::filesystem_error& e) {
				ZHL::Log("Caught exception while trying to migrate stupid save folder: %s\n", e.what());
			}
			try {
				// Case 2: Previously, if REPENTOGON failed to get the user's profile directory, it would put saves at the drive root, lol.
				// So `C:/Documents/My Games/Binding of Isaac Repentance+/Repentogon/`
				// This was also pretty silly in its own way (not that the vanilla way we now try to align with is much better).
				// Still, if it seems like this was the situation, copy the options over from the old location.
				const std::filesystem::path dumbOptionsPath("/Documents/My Games/Binding of Isaac Repentance+/Repentogon/");
				if (std::filesystem::exists(dumbOptionsPath) && !std::filesystem::equivalent(optionsPath, dumbOptionsPath)) {
					ZHL::Log("Copying from dumb save folder @ %s\n", dumbOptionsPath.string().c_str());
					std::filesystem::copy(dumbOptionsPath, optionsPath, std::filesystem::copy_options::recursive | std::filesystem::copy_options::skip_existing);
				}
			} catch (const std::filesystem::filesystem_error& e) {
				ZHL::Log("Caught exception while trying to migrate dumb save folder: %s\n", e.what());
			}

			// Imports REPENTOGON savedata (options, marks, etc) from the legacy Repentance- version.
			try {
				std::string optionsPathMinus = optionsPath;
				optionsPathMinus.erase(optionsPathMinus.find_last_of('+'), 1);  // REP- savedata path is the same, just without the '+'
				ZHL::Log("Checking for legacy REPENTOGON savedata @ %s\n", optionsPathMinus.c_str());
				if (std::filesystem::is_directory(optionsPathMinus)) {
					ZHL::Log("Legacy REPENTOGON savedata directory found. Copying contents to new savedata folder...\n");
					std::filesystem::copy(optionsPathMinus, optionsPath, std::filesystem::copy_options::recursive | std::filesystem::copy_options::skip_existing);
					ZHL::Log("...Done!\n");
				} else {
					ZHL::Log("No legacy REPENTOGON savedata directory found.\n");
				}
			} catch (const std::filesystem::filesystem_error& e) {
				ZHL::Log("Caught exception while trying to migrate legacy save folder: %s\n", e.what());
			}
		}

		return optionsPath.c_str();
	}

	static bool EnsureParentPathExists(const std::filesystem::path& filePath)
	{
		const auto directory = filePath.parent_path();
		if (directory.empty())
		{
			return true;
		}

		std::error_code ec;
		std::filesystem::create_directories(directory, ec);
		return !ec;
	}

	/// @brief returns the modded redirect for this file.
	/// Unlike TryRedirectPath, this does not return the original path if no redirection occurred.
	static std::optional<std::string> GetResourcesRedirect(std::string_view filePath)
	{
		const std::array<std::string_view, 3> resourceFolders = {{ "/resources-repentogon/", "/resources-dlc3/", "/resources/" }};
		const std::vector<ModEntry*>& mods = g_Manager->GetModManager()->_mods;
		std::string_view modDirectory = std::string_view(&g_ModsDirectory);

		for (size_t i = 0; i < mods.size(); i++)
		{
			const ModEntry* mod = mods[i];
			if (!mod->_loaded)
			{
				continue;
			}

			std::string baseDir = REPENTOGON::StringConcat(modDirectory, mod->_directory);
			for (auto& resourceFolder : resourceFolders)
			{
				std::string redirect = REPENTOGON::StringConcat(baseDir, resourceFolder, filePath);
				std::error_code err;
				if (std::filesystem::exists(redirect, err))
				{
					return redirect;
				}
			}
		}

		return std::nullopt;
	}

	static std::vector<std::pair<ModEntry*, std::string>> GetAllModContentPaths(const std::string& filePath)
	{
		std::vector<std::pair<ModEntry*, std::string>> paths;

		for (ModEntry* mod : g_Manager->GetModManager()->_mods)
		{
			if (!mod->_loaded) continue;

			std::string contentPath;
			mod->GetContentPath(&contentPath, &filePath);

			if (std::optional<std::string> expandedPath = g_ContentManager.GetMountedFilePath(contentPath.c_str()))
			{
				paths.push_back(std::make_pair(mod, *expandedPath));
			}
		}

		return paths;
	}

	// Given the path to any file under a mod's folder, returns the name of the mod folder.
	// Returns an empty string if the path does not refer to a mod file.
	static std::string GetModRootDirectory(const std::string& pathstr) {
		if (pathstr.empty()) {
			return "";
		}

		const std::filesystem::path modsRoot(__ptr_g_ModsDirectory);
		std::filesystem::path current(pathstr);

		std::error_code err;
		if (std::filesystem::equivalent(current, modsRoot, err) || err) {
			return "";
		}

		while (true) {
			const std::filesystem::path parent = current.parent_path();
			if (parent == current || parent.empty()) {
				break;
			}

			if (std::filesystem::equivalent(parent, modsRoot, err)) {
				if (std::filesystem::is_directory(current, err)) {
					return current.filename().string();
				}
				break;
			} else if (err) {
				break;
			}

			current = parent;
		}

		return "";
	}

	// Returns the ModEntry corresponding to a filepath to any of its files.
	// Returns nullptr if the path could not be mapped to any mod, or if the mod is disabled.
	static ModEntry* GetModByPath(const std::string& pathstr) {
		const std::string moddir = StringToLower(GetModRootDirectory(pathstr));

		if (moddir.empty()) {
			return nullptr;
		}

		for (ModEntry* mod : g_Manager->GetModManager()->_mods) {
			if (StringToLower(mod->_directory) == moddir) {
				return mod->_enabled ? mod : nullptr;
			}
		}

		return nullptr;
	}

	static ModEntry* GetModByPath(const char* pathstr) {
		if (pathstr == nullptr) {
			return nullptr;
		}
		return GetModByPath(std::string(pathstr));
	}

	namespace Lua
	{
		static std::string GetFunctionName(lua_State* L, lua_Debug* ar)
		{
			if (*ar->namewhat != '\0')
			{
				return StringFormat("function '%s'", ar->name);
			}
			if (*ar->what == 'm')
			{
				return "main chunk";
			}

			return StringFormat("function at line %d", ar->linedefined);
		}

		static std::string CleanTraceback(lua_State* L, int level)
		{
			lua_Debug ar;
			std::string stackTraceback = "Stack Traceback:";

			while (lua_getstack(L, level++, &ar))
			{
				lua_getinfo(L, "Sln", &ar);
				if (*ar.what == 'C')
				{
					if (std::strcmp(ar.name, "xpcall") == 0)
					{
						break;
					}

					stackTraceback += StringFormat("\n in method '%s'", ar.name);
				}
				else
				{
					if (ar.currentline <= 0)
					{
						stackTraceback += StringFormat("\n  %s: in ", ar.short_src);
					}
					else
					{
						stackTraceback += StringFormat("\n  %s:%d: in ", ar.short_src, ar.currentline);
					}

					stackTraceback += GetFunctionName(L, &ar);
				}
			}

			return stackTraceback + "\n";
		}

		static std::string GenerateInvalidTypeMessage(lua_State* L, int idx, const char* expectedType)
		{
			return StringFormat("%s expected, got %s", expectedType, lua_typename(L, lua_type(L, idx)));
		}

		static inline std::optional<bool> ReadBool(lua_State* L, int index, std::optional<std::string>& error, bool optional = true)
		{
			error.reset();

			if (!lua_isboolean(L, index))
			{
				if (!optional || !lua_isnil(L, index))
				{
					error = GenerateInvalidTypeMessage(L, index, "boolean");
				}
				return std::nullopt;
			}

			return lua_toboolean(L, index);
		}

		template<typename T>
		static std::optional<T> ReadInteger(lua_State* L, int index, std::optional<std::string>& error, bool optional = true)
		{
			static_assert(std::is_integral<T>::value, "T must be an integer type");

			error.reset();

			if (!lua_isinteger(L, index))
			{
				if (!optional || !lua_isnil(L, index))
				{
					error = GenerateInvalidTypeMessage(L, index, "integer");
				}
				return std::nullopt;
			}

			if constexpr (!std::is_signed<T>::value)
			{
				if (lua_tonumber(L, index) < 0)
				{
					error = GenerateInvalidTypeMessage(L, index, "unsigned integer");
					return false;
				}

				lua_Unsigned luaInteger = (lua_Unsigned)lua_tointeger(L, index);
				T value = DynamicNumberCast<T>(luaInteger, error);
				if (error)
				{
					std::nullopt;
				}

				return value;
			}
			else
			{
				lua_Integer luaInteger = lua_tointeger(L, index);
				T value = DynamicNumberCast<T>(luaInteger, error);
				if (error)
				{
					std::nullopt;
				}

				return value;
			}
		}

		template<typename T>
		static std::optional<T> ReadNumber(lua_State* L, int index, std::optional<std::string>& error, bool optional = true)
		{
			static_assert(std::is_floating_point<T>::value, "T must be a floating point type");

			error.reset();

			if (!lua_isnumber(L, index))
			{
				if (!optional || !lua_isnil(L, index))
				{
					error = GenerateInvalidTypeMessage(L, index, "number");
				}
				return std::nullopt;
			}

			lua_Number luaNumber = lua_tonumber(L, index);
			T value = DynamicNumberCast<T>(luaNumber, error);
			if (error)
			{
				std::nullopt;
			}

			return value;
		}

		static inline std::optional<std::string> ReadString(lua_State* L, int index, std::optional<std::string>& error, bool optional = true)
		{
			error.reset();

			if (!lua_isstring(L, index))
			{
				if (!optional || !lua_isnil(L, index))
				{
					error = GenerateInvalidTypeMessage(L, index, "string");
				}
				return std::nullopt;
			}

			return lua_tostring(L, index);
		}

		static inline std::optional<bool> ReadBoolField(lua_State* L, int index, const char* fieldName, std::optional<std::string>& error, bool optional = true)
		{
			assert(lua_istable(L, index));
			assert(fieldName);

			lua_getfield(L, index, fieldName);
			auto result = ReadBool(L, -1, error, optional);
			lua_pop(L, 1);

			return result;
		}

		template<typename T>
		static inline std::optional<T> ReadIntegerField(lua_State* L, int index, const char* fieldName, std::optional<std::string>& error, bool optional = true)
		{
			static_assert(std::is_integral<T>::value, "T must be an integer type");
			assert(lua_istable(L, index));
			assert(fieldName);

			lua_getfield(L, index, fieldName);
			auto result = ReadInteger<T>(L, -1, error, optional);
			lua_pop(L, 1);

			return result;
		}

		template<typename T>
		static inline std::optional<T> ReadNumberField(lua_State* L, int index, const char* fieldName, std::optional<std::string>& error, bool optional = true)
		{
			static_assert(std::is_floating_point<T>::value, "T must be a floating point type");
			assert(lua_istable(L, index));
			assert(fieldName);

			lua_getfield(L, index, fieldName);
			auto result = ReadNumber<T>(L, -1, error, optional);
			lua_pop(L, 1);

			return result;
		}

		static inline std::optional<std::string> ReadStringField(lua_State* L, int index, const char* fieldName, std::optional<std::string>& error, bool optional = true)
		{
			assert(lua_istable(L, index));
			assert(fieldName);

			lua_getfield(L, index, fieldName);
			auto result = ReadString(L, -1, error, optional);
			lua_pop(L, 1);

			return result;
		}
	}

	namespace Json
	{
		static const char* kTypeNames[] = { "Null", "False", "True", "Object", "Array", "String", "Number" };

		static std::string GenerateInvalidTypeMessage(const rapidjson::Value& jsonValue, const char* expectedType)
		{
			return StringFormat("%s expected, got %s", expectedType, kTypeNames[jsonValue.GetType()]);
		}

		static inline std::optional<bool> ReadBool(const rapidjson::Value& jsonValue, std::optional<std::string>& error)
		{
			error.reset();

			if (!jsonValue.IsBool())
			{
				error = GenerateInvalidTypeMessage(jsonValue, "Bool");
				return std::nullopt;
			}

			return jsonValue.GetBool();
		}

		template<typename T>
		static std::optional<T> ReadInteger(const rapidjson::Value& jsonValue, std::optional<std::string>& error)
		{
			static_assert(std::is_integral<T>::value, "T must be an integer type");

			constexpr const char* type = std::is_unsigned<T>::value ? "Unsigned Integer" : "Integer";
			constexpr auto Validator = std::is_unsigned<T>::value ? &rapidjson::Value::IsUint64 : &rapidjson::Value::IsInt64;

			error.reset();

			if (!(jsonValue.*Validator)())
			{
				error = GenerateInvalidTypeMessage(jsonValue, type);
				return std::nullopt;
			}

			if constexpr (!std::is_signed<T>::value)
			{
				T value = DynamicNumberCast<T>(jsonValue.GetUint64(), error);
				if (error)
				{
					std::nullopt;
				}

				return value;
			}
			else
			{
				T value = DynamicNumberCast<T>(jsonValue.GetInt64(), error);
				if (error)
				{
					std::nullopt;
				}

				return value;
			}
		}

		template<typename T>
		static std::optional<T> ReadNumber(const rapidjson::Value& jsonValue, std::optional<std::string>& error)
		{
			static_assert(std::is_floating_point<T>::value, "T must be a floating point type");

			error.reset();

			if (!jsonValue.IsDouble())
			{
				error = GenerateInvalidTypeMessage(jsonValue, "Number");
				return std::nullopt;
			}

			T value = DynamicNumberCast<T>(jsonValue.GetDouble(), error);
			if (error)
			{
				std::nullopt;
			}

			return value;
		}

		static inline std::optional<std::string> ReadString(const rapidjson::Value& jsonValue, std::optional<std::string>& error)
		{
			error.reset();

			if (!jsonValue.IsString())
			{
				error = GenerateInvalidTypeMessage(jsonValue, "String");
				return std::nullopt;
			}

			return jsonValue.GetString();
		}

		static inline std::optional<bool> ReadBoolMember(const rapidjson::Value& jsonValue, const char* memberName, std::optional<std::string>& error, bool optional = true)
		{
			assert(jsonValue.IsObject());
			assert(memberName);

			error.reset();

			auto it = jsonValue.FindMember(memberName);
			if (it == jsonValue.MemberEnd())
			{
				if (!optional)
				{
					error = "member does not exist";
				}
				return std::nullopt;
			}

			return ReadBool(it->value, error);
		}

		template<typename T>
		static inline std::optional<T> ReadIntegerMember(const rapidjson::Value& jsonValue, const char* memberName, std::optional<std::string>& error, bool optional = true)
		{
			static_assert(std::is_integral<T>::value, "T must be an integer type");
			assert(jsonValue.IsObject());
			assert(memberName);

			error.reset();

			auto it = jsonValue.FindMember(memberName);
			if (it == jsonValue.MemberEnd())
			{
				if (!optional)
				{
					error = "member does not exist";
				}
				return std::nullopt;
			}

			return ReadInteger<T>(it->value, error);
		}

		template<typename T>
		static inline std::optional<T> ReadNumberMember(const rapidjson::Value& jsonValue, const char* memberName, std::optional<std::string>& error, bool optional = true)
		{
			static_assert(std::is_floating_point<T>::value, "T must be a floating point type");
			assert(jsonValue.IsObject());
			assert(memberName);

			error.reset();

			auto it = jsonValue.FindMember(memberName);
			if (it == jsonValue.MemberEnd())
			{
				if (!optional)
				{
					error = "member does not exist";
				}
				return std::nullopt;
			}

			return ReadNumber<T>(it->value, error);
		}

		static inline std::optional<std::string> ReadStringMember(const rapidjson::Value& jsonValue, const char* memberName, std::optional<std::string>& error, bool optional = true)
		{
			assert(jsonValue.IsObject());
			assert(memberName);

			error.reset();

			auto it = jsonValue.FindMember(memberName);
			if (it == jsonValue.MemberEnd())
			{
				if (!optional)
				{
					error = "member does not exist";
				}
				return std::nullopt;
			}

			return ReadString(it->value, error);
		}
	}
}

