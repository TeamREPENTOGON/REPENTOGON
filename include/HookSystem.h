#pragma once

#pragma warning (disable: 4530)

#include "libzhl.h"
#if LIBZHL_COMPILER == LIBZHL_CLANG_CL
#  ifndef ZHL_HOOK_NS_ID
#    error ZHL_HOOK_NS_ID should be defined, otherwise you are probably doing something you should not be doing. Only include __FILE__ if you need to define a hook.
#  endif
#endif

#include <cstdlib>
#include <typeinfo>

#include <string>

//=================================================================================================

namespace ZHL
{
	LIBZHL_API void Init();
	LIBZHL_API void AddFilesystemPath(const char *path);
}

class LIBZHL_API FunctionHook
{
private:
	static void Add(const char *name, const type_info &type, void *hook, void **outInternalSuper, int priority);

public:
	template <class T> FunctionHook(const char *name, const type_info &type, T hook, void **outInternalSuper, int priority)
	{
		Add(name, type, *(void**)&hook, outInternalSuper, priority);
	}
};

class LIBZHL_API FunctionHookCustom {
private:
	static void Add(const char* name, const type_info& type, void* hook, void** outInternalSuper, int priority);

public:
	template <class T> FunctionHookCustom(const char* name, const type_info& type, T hook, void** outInternalSuper, int priority)
	{
		Add(name, type, *(void**)&hook, outInternalSuper, priority);
	}
};

//=================================================================================================

#if LIBZHL_COMPILER == LIBZHL_MSVC
#  define HOOK_SYSTEM_DECLARE_SUPER static void* internalSuper = 0;
#  define HOOK_SYSTEM_BEGIN_NAMESPACE(_id) namespace { namespace Hook_##_id
#  define HOOK_SYSTEM_END_NAMESPACE }
#  define HOOK_SYSTEM_NAMESPACE(_id) Hook_##_id
#  define HOOK_SYSTEM_SUPER_DEF_CONV(_id, _type, _conv) auto __declspec(naked) _conv HOOK_SYSTEM_NAMESPACE(_id) :: wrapper::super _type {__asm jmp internalSuper}
#  define HOOK_SYSTEM_SUPER_DEF(_id, _type) auto __declspec(naked) HOOK_SYSTEM_NAMESPACE(_id) :: wrapper::super _type {__asm jmp internalSuper}
#else
/* Do not expand anything for super. We insert the symbol as UNDEF in the object
 * file and subsequently parse the symbol table to generate assembly for it.
 */
#  define HOOK_SYSTEM_SUPER_DEF(_id, _type)
#  define HOOK_SYSTEM_SUPER_DEF_CONV(_id, _type, _conv)
/* Do not make the symbol static, otherwise we won't be able to retrieve it in
 * the symbol table.
 */
#  define HOOK_SYSTEM_DECLARE_SUPER extern void* internalSuper;
#  define HOOK_SYSTEM_NS_CAT_(base, unique, id) base##_##unique##_##id
#  define HOOK_SYSTEM_NS_CAT(base, unique, id) HOOK_SYSTEM_NS_CAT_(base, unique, id)
#  define HOOK_SYSTEM_BEGIN_NAMESPACE(_id) namespace HOOK_SYSTEM_NS_CAT(Hook, ZHL_HOOK_NS_ID, _id)
#  define HOOK_SYSTEM_END_NAMESPACE
#  define HOOK_SYSTEM_NAMESPACE(_id) HOOK_SYSTEM_NS_CAT(Hook, ZHL_HOOK_NS_ID, _id)
#endif

#define _DEFINE_METHOD_HOOK1(_id, _classname, _name, _priority, _type, _conv) \
	HOOK_SYSTEM_BEGIN_NAMESPACE(_id) { \
		static_assert(std::is_class_v<_classname>, "Cannot HOOK_METHOD on something that is not a class"); \
		static_assert(std::is_member_function_pointer_v<decltype(&_classname::_name)>, "Cannot HOOK_METHOD on something that is not a method (use HOOK_STATIC for static methods)"); \
		HOOK_SYSTEM_DECLARE_SUPER \
		struct wrapper : public _classname { \
			auto hook _type ; \
			auto super _type ; \
		}; \
		static FunctionHook hookObj(#_classname "::" #_name, typeid(auto (_classname::*_conv) _type), &wrapper::hook, &internalSuper, _priority); \
	} HOOK_SYSTEM_END_NAMESPACE \
	HOOK_SYSTEM_SUPER_DEF(_id, _type) \
	auto HOOK_SYSTEM_NAMESPACE(_id) ::wrapper::hook _type

#define _DEFINE_OVERLOADED_METHOD_HOOK1(_id, _classname, _name, _ret, _args, _priority, _type, _conv) \
	HOOK_SYSTEM_BEGIN_NAMESPACE(_id) { \
		static_assert(std::is_class_v<_classname>, "Cannot HOOK_METHOD on something that is not a class"); \
		static_assert(std::is_member_function_pointer_v<decltype(static_cast<_ret (_classname::*)_args>(&_classname::_name))>, "Cannot HOOK_METHOD on something that is not a method (use HOOK_STATIC for static methods)"); \
		HOOK_SYSTEM_DECLARE_SUPER \
		struct wrapper : public _classname { \
			auto hook _type ; \
			auto super _type ; \
		}; \
		static FunctionHook hookObj(#_classname "::" #_name, typeid(auto (_classname::*_conv) _type), &wrapper::hook, &internalSuper, _priority); \
	} HOOK_SYSTEM_END_NAMESPACE \
	HOOK_SYSTEM_SUPER_DEF(_id, _type) \
	auto HOOK_SYSTEM_NAMESPACE(_id) ::wrapper::hook _type

#define _DEFINE_METHOD_HOOK0(_id, _classname, _name, _priority, _type) _DEFINE_METHOD_HOOK1(_id, _classname, _name, _priority, _type, __thiscall)
#define _DEFINE_METHOD_HOOK_CONV0(_id, _classname, _name, _priority, _type, _conv) _DEFINE_METHOD_HOOK1(_id, _classname, _name, _priority, _type, _conv)

#define _DEFINE_OVERLOADED_METHOD_HOOK0(_id, _classname, _name, _ret, _args, _priority, _type) _DEFINE_OVERLOADED_METHOD_HOOK1(_id, _classname, _name, _ret, _args, _priority, _type, __thiscall)
#define _DEFINE_OVERLOADED_METHOD_HOOK_CONV0(_id, _classname, _name, _ret, _args, _priority, _type) _DEFINE_OVERLOADED_METHOD_HOOK1(_id, _classname, _name, _ret, _args, _priority, _type, _conv)


#define HOOK_METHOD(_classname, _name, _type) _DEFINE_METHOD_HOOK0(__LINE__, _classname, _name, 0, _type)
#define HOOK_METHOD_CONV(_classname, _name, _type, _conv) _DEFINE_METHOD_HOOK_CONV0(__LINE__, _classname, _name, 0, _type, _conv)

#define HOOK_OVERLOADED_METHOD(_classname, _name, _ret, _args, _type) _DEFINE_OVERLOADED_METHOD_HOOK0(__LINE__, _classname, _name, _ret, _args, 0, _type)
#define HOOK_OVERLOADED_METHOD_CONV(_classname, _name, _ret, _args, _type, _conv) _DEFINE_OVERLOADED_METHOD_HOOK_CONV0(__LINE__, _classname, _name, _ret, _args, 0, _type, _conv)

#define HOOK_METHOD_PRIORITY(_classname, _name, _priority, _type) _DEFINE_METHOD_HOOK0(__LINE__, _classname, _name, _priority, _type)
#define HOOK_METHOD_PRIORITY_CONV(_classname, _name, _priority, _type, _conv) _DEFINE_METHOD_HOOK_CONV0(__LINE__, _classname, _name, _priority, _type, _conv)

#define HOOK_OVERLOADED_METHOD_PRIORITY(_classname, _name, _priority, _ret, _args, _type) _DEFINE_OVERLOADED_METHOD_HOOK0(__LINE__, _classname, _name, _ret, _ars, _priority, _type)
#define HOOK_OVERLOADED_METHOD_PRIORITY_CONV(_classname, _name, _priority, _ret, _args, _type, _conv) _DEFINE_OVERLOADED_METHOD_HOOK_CONV0(__LINE__, _classname, _name, _ret, _ars, _priority, _type, _conv)

//=================================================================================================

#define _DEFINE_STATIC_HOOK1(_id, _classname, _name, _priority, _type, _conv, _hookKind) \
	static_assert(std::is_class_v<_classname>, "Cannot HOOK_STATIC on something that is not a class"); \
	static_assert(!std::is_member_function_pointer_v<decltype(&_classname::_name)>, "Cannot HOOK_STATIC on something that is not a static method (use HOOK_METHOD for a non static method)"); \
	static_assert(IsCallerCleanup<decltype(&_classname::_name)>::value == IsCallerCleanup<void (_conv*)(void)>::value, "Inconsistent calling convention"); \
	HOOK_SYSTEM_BEGIN_NAMESPACE(_id) { \
		HOOK_SYSTEM_DECLARE_SUPER \
		struct wrapper : public _classname { \
			static auto _conv hook _type ; \
			static auto _conv super _type ; \
		}; \
		static _hookKind hookObj(#_classname "::" #_name, typeid(auto (_classname::*_conv) _type), &wrapper::hook, &internalSuper, _priority); \
	} HOOK_SYSTEM_END_NAMESPACE \
	HOOK_SYSTEM_SUPER_DEF_CONV(_id, _type, _conv) \
	auto _conv HOOK_SYSTEM_NAMESPACE(_id) ::wrapper::hook _type

#define _DEFINE_STATIC_HOOK0(_id, _classname, _name, _priority, _type, _conv) _DEFINE_STATIC_HOOK1(_id, _classname, _name, _priority, _type, _conv, FunctionHook)

#define HOOK_STATIC(_classname, _name, _type, _conv) _DEFINE_STATIC_HOOK0(__LINE__, _classname, _name, 0, _type, _conv)
#define HOOK_STATIC_PRIORITY(_classname, _name, _priority, _type, _conv) _DEFINE_STATIC_HOOK0(__LINE__, _classname, _name, _priority, _type, _conv)

#define _DEFINE_STATIC_CUSTOM_HOOK0(_id, _classname, _name, _priority, _type, _conv) _DEFINE_STATIC_HOOK1(_id, _classname, _name, _priority, _type, _conv, FunctionHookCustom)

#define HOOK_STATIC_CUSTOM(_classname, _name, _type, _conv) _DEFINE_STATIC_CUSTOM_HOOK0(__LINE__, _classname, _name, 0, _type, _conv)
#define HOOK_STATIC_PRIORITY_CUSTOM(_classname, _name, _priority, _type, _conv) _DEFINE_STATIC_CUSTOM_HOOK0(__LINE__, _classname, _name, _priority, _type, _conv)

//=================================================================================================

#define _DEFINE_GLOBAL_HOOK1(_id, _name, _priority, _type, _conv, _hookKind) \
	HOOK_SYSTEM_BEGIN_NAMESPACE(_id) { \
		static_assert(IsCallerCleanup<decltype(&_name)>::value == IsCallerCleanup<void (_conv*)(void)>::value, "Inconsistent calling convention"); \
		HOOK_SYSTEM_DECLARE_SUPER \
		auto _conv hook _type ; \
		auto _conv super _type ; \
		\
		static _hookKind hookObj(#_name, typeid(auto (_conv*) _type), &hook, &internalSuper, _priority); \
	} HOOK_SYSTEM_END_NAMESPACE \
	HOOK_SYSTEM_SUPER_DEF_CONV(_id, _type, _conv) \
	auto _conv HOOK_SYSTEM_NAMESPACE(_id) ::hook _type

#define _DEFINE_GLOBAL_HOOK0(_id, _name, _priority, _type, _conv) _DEFINE_GLOBAL_HOOK1(_id, _name, _priority, _type, _conv, FunctionHook)

#define HOOK_GLOBAL(_name, _type, _conv) _DEFINE_GLOBAL_HOOK0(__LINE__, _name, 0, _type, _conv)
#define HOOK_GLOBAL_PRIORITY(_name, _priority, _type, _conv) _DEFINE_GLOBAL_HOOK0(__LINE__, _name, _priority, _type, _conv)


#define _DEFINE_GLOBAL_CUSTOM_HOOK0(_id, _name, _priority, _type, _conv) _DEFINE_GLOBAL_HOOK1(_id, _name, _priority, _type, _conv, FunctionHookCustom)

#define HOOK_GLOBAL_CUSTOM(_name, _type, _conv) _DEFINE_GLOBAL_CUSTOM_HOOK0(__LINE__, _name, 0, _type, _conv)
#define HOOK_GLOBAL_PRIORITY_CUSTOM(_name, _priority, _type, _conv) _DEFINE_GLOBAL_CUSTOM_HOOK0(__LINE__, _name, _priority, _type, _conv)
