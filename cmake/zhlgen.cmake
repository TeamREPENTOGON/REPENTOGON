# Defines paths (both Unix and Windows) that are used to generate assembly and
# other intermediate files.
#
# Variables ending in _PATH are translated paths. Other variables are native
# paths. Use native paths in the CMake logic and for external programs that
# run in the native environment. Use translated paths when running Windows
# programs (with or without wine), for instance when they take a path as
# parameter.

set (ZHLGEN_ISAAC_REPENTANCE_ITF "${CMAKE_SOURCE_DIR}/libzhl/IsaacRepentance.h")
set (ZHLGEN_ISAAC_REPENTANCE_IMPL "${CMAKE_SOURCE_DIR}/libzhl/IsaacRepentance.cpp")
set (ZHLGEN_ISAAC_REPENTANCE_ASM "${CMAKE_BINARY_DIR}/IsaacRepentance.asm")
set (ZHLGEN_ISAAC_REPENTANCE_ASM_OBJ "${CMAKE_BINARY_DIR}/IsaacRepentance.asm.obj")

translate_path ("${ZHLGEN_ISAAC_REPENTANCE_ASM}" ZHLGEN_ISAAC_REPENTANCE_ASM_FILE_PATH)
translate_path ("${ZHLGEN_ISAAC_REPENTANCE_ASM_OBJ}" ZHLGEN_ISAAC_REPENTANCE_ASM_OBJ_FILE_PATH)
translate_path ("${CMAKE_BINARY_DIR}/IsaacRepentance_stub.cpp" ZHLGEN_STUB_FILE_PATH)
translate_path ("${CMAKE_BINARY_DIR}/IsaacRepentance_stub.obj" ZHLGEN_STUB_OBJ_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/include" ZHLGEN_TOP_LEVEL_INCLUDE_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/libzhl" ZHLGEN_LIBZHL_INCLUDE_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/libs/rapidxml" ZHLGEN_RAPIDXML_INCLUDE_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/libs/lua" ZHLGEN_LUA_INCLUDE_PATH)
translate_path ("${ZHLGEN_ISAAC_REPENTANCE_ITF}" ZHLGEN_ISAAC_REPENTANCE_ITF_FILE_PATH)
translate_path ("${ZHLGEN_ISAAC_REPENTANCE_IMPL}" ZHLGEN_ISAAC_REPENTANCE_IMPL_FILE_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/libzhl/functions" ZHLGEN_FUNCTIONS_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/libzhl/functions/ExtraTypes" ZHLGEN_EXTRA_TYPES_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/libzhl/hooks.json" ZHLGEN_HOOKS_JSON_PATH)

if (NOT DEFINED ZHLGEN_TC)
  message (FATAL_ERROR "ZHLGEN_TC needs to be defined and needs to point to the toolchain to use to compile the binaries")
 endif ()
translate_path ("${ZHLGEN_TC}" ZHLGEN_TC_PATH)
translate_path ("${CMAKE_SOURCE_DIR}/libs/lua-compat-5.3/c-api" ZHLGEN_LUACOMPAT_C_API_INCLUDE_PATH)
