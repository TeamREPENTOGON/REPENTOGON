cmake_minimum_required(VERSION 3.13.0)

project(RepExtender)

include ("cmake/functions.cmake")
include ("cmake/versions.cmake")
include ("cmake/cross-compile.cmake")
include ("cmake/zhlgen.cmake")

set ("CMAKE_CXX_STANDARD" 17)
set (ISAAC_DIRECTORY "" CACHE PATH "Path to the root directory of the game")
# set (CMAKE_BUILD_TYPE "Debug")
set (ZHL_LOG_FILE "" CACHE PATH "Path to the file in which logs will be written")

add_executable (super_asm_generator "${CMAKE_SOURCE_DIR}/scripts/naked_asm_generator.cpp")

# add_compile_options("$<$<CONFIG:Release>:/Zi>")
# add_link_options("$<$<CONFIG:Release>:/DEBUG>")
add_compile_definitions(_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR)

find_package(OpenGL REQUIRED)

include_directories(${CMAKE_SOURCE_DIR}/include
    "${CMAKE_SOURCE_DIR}/libs/LuaJIT/src"
    "${CMAKE_SOURCE_DIR}/libs/rgon_lua51_extras"
    "${CMAKE_SOURCE_DIR}/libs/lua-compat-5.3/c-api"
    "${CMAKE_SOURCE_DIR}/libs/rapidxml"
    "${CMAKE_SOURCE_DIR}/libs/rapidjson/include/rapidjson"
    "${CMAKE_SOURCE_DIR}/libzhl"
    "${CMAKE_SOURCE_DIR}/libs/imgui"
    "${CMAKE_SOURCE_DIR}/libs/imgui/misc/freetype"
    "${CMAKE_SOURCE_DIR}/libs/imgui/backends"
    "${CMAKE_SOURCE_DIR}/libs/NaturalSort"
    "${CMAKE_SOURCE_DIR}/libs/glad/include"
    "${CMAKE_SOURCE_DIR}/libs/mINI/src/mini"
    "${CMAKE_SOURCE_DIR}/libs/zydis/include"
    "${CMAKE_SOURCE_DIR}/libs/zydis/dependencies/zycore/include"
)

add_compile_definitions("NOMINMAX")

# Old versions of rapidjson do not define this for MSVC, which results in
# build errors.
if (CLANG_CL_XCC EQUAL 1)
    add_compile_definitions("RAPIDJSON_HAS_CXX11_RVALUE_REFS")
endif ()
# Zydis
option(ZYDIS_BUILD_TOOLS "" OFF)
option(ZYDIS_BUILD_EXAMPLES "" OFF)
option(ZYDIS_BUILD_DOXYGEN "" OFF)
add_subdirectory("libs/zydis")
target_compile_options("Zydis" PUBLIC "/MD")

# ANTLR
option(WITH_STATIC_CRT "" OFF)
option(ANTLR_BUILD_CPP_TESTS "" OFF)
option(ANTLR_BUILD_STATIC "" OFF)
add_subdirectory("libs/antlr4/runtime/Cpp")
include_directories ("libs/antlr4/runtime/Cpp/runtime/src")

# General logger
add_library(logger STATIC ${CMAKE_SOURCE_DIR}/logger/logger.cpp)

# Parser
FILE(GLOB PARSER_SRC ${CMAKE_SOURCE_DIR}/libzhlgen/*.cpp)
add_executable(zhlparser ${PARSER_SRC})
target_link_libraries(zhlparser antlr4_shared logger)
target_compile_options(zhlparser PUBLIC "/wd4251" "/wd4275")
# wd4251 ignore warning C4251: 'type' : class 'type1' needs to have dll-interface to be used by clients of class 'type2'
# wd4275 ignore warning C4275: non - DLL-interface class 'class_1' used as base for DLL-interface class 'class_2'
target_compile_options(antlr4_shared PUBLIC "/wd4100" "/wd4244" "/wd4251" "/wd4275" "/wd4996")
# ignore all warnings from that lib. We are not the author, so we dont care about them

add_custom_command(TARGET zhlparser POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE_DIR:antlr4_shared>/antlr4-runtime.dll" "$<TARGET_FILE_DIR:zhlparser>")

# LuaJIT
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS OFF)
set(LUAJIT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/libs/LuaJIT")
set(LUAJIT_SOURCE_DIR "${LUAJIT_DIR}/src")
set(DASM_DIR "${LUAJIT_DIR}/dynasm")

set(LJ_FLAGS /nologo /c /W3 /D_CRT_SECURE_NO_DEPRECATE "/D_CRT_STDIO_INLINE=__declspec(dllexport) __inline")

add_executable(minilua "${LUAJIT_SOURCE_DIR}/host/minilua.c")
target_compile_options(minilua PUBLIC ${LJ_FLAGS})

set(DASM_FLAGS -D WIN -D JIT -D FFI -D ENDIAN_LE -D FPU)
set (LUAJIT_BUILDVM_ARCH_HEADER "${LUAJIT_SOURCE_DIR}/host/buildvm_arch.h")
translate_path ("${DASM_DIR}/dynasm.lua" LUAJIT_DYNASM_LUA_PATH)
translate_path ("${LUAJIT_BUILDVM_ARCH_HEADER}" LUAJIT_BUILDVM_ARCH_HEADER_PATH)
translate_path ("${LUAJIT_SOURCE_DIR}/vm_x86.dasc" LUAJIT_VM_x86_DASC_PATH)

add_custom_command(
  OUTPUT ${LUAJIT_BUILDVM_ARCH_HEADER}
  COMMAND
    ${WINE_RUNNER} $<TARGET_FILE_DIR:minilua>/minilua.exe "${LUAJIT_DYNASM_LUA_PATH}" ${DASM_FLAGS}
      -o "${LUAJIT_BUILDVM_ARCH_HEADER_PATH}" "${LUAJIT_VM_x86_DASC_PATH}"
  WORKING_DIRECTORY "${LUAJIT_SOURCE_DIR}"
  DEPENDS minilua
)

if (CLANG_CL_XCC EQUAL 0)
  add_custom_command(
    OUTPUT "${LUAJIT_SOURCE_DIR}/luajit_relver.txt"
    COMMAND
      powershell "git show -s --format=%%ct | Out-File -encoding ASCII luajit_relver.txt"
    WORKING_DIRECTORY "${LUAJIT_SOURCE_DIR}"
)
else ()
  add_custom_command(
    OUTPUT "${LUAJIT_SOURCE_DIR}/luajit_relver.txt"
    COMMAND
      git show -s --format=%%ct |& tee luajit_relver.txt
    WORKING_DIRECTORY "${LUAJIT_SOURCE_DIR}"
  )
endif ()

translate_path ("${LUAJIT_SOURCE_DIR}/host/genversion.lua" LUAJIT_GENVERSION_LUA_PATH)
add_custom_command(
  OUTPUT
    "${LUAJIT_SOURCE_DIR}/luajit.h"
  COMMAND
    ${WINE_RUNNER} $<TARGET_FILE_DIR:minilua>/minilua.exe "${LUAJIT_GENVERSION_LUA_PATH}"
  WORKING_DIRECTORY "${LUAJIT_SOURCE_DIR}"
  DEPENDS minilua "${LUAJIT_SOURCE_DIR}/luajit_relver.txt"
)

FILE(GLOB BUILDVM_SRC "${LUAJIT_SOURCE_DIR}/host/buildvm*.c")
LIST(APPEND BUILDVM_SRC "${LUAJIT_SOURCE_DIR}/host/buildvm_arch.h"
  "${LUAJIT_SOURCE_DIR}/luajit.h" "${LUAJIT_SOURCE_DIR}/luajit_relver.txt"
)
add_executable(buildvm ${BUILDVM_SRC})
target_include_directories(buildvm PUBLIC ${LUAJIT_SOURCE_DIR})
target_compile_definitions(buildvm PRIVATE LUAJIT_ENABLE_LUA52COMPAT)
target_compile_options(minilua PUBLIC ${LJ_FLAGS})

FILE(GLOB ALL_LIB "${LUAJIT_SOURCE_DIR}/lib_*.c")
list(REMOVE_ITEM LUA_SRC "${LUAJIT_SOURCE_DIR}/lib_aux.c" "${LUAJIT_SOURCE_DIR}/lib_init.c")

set (LJ_GEN lj_vm.obj lj_bcdef.h lj_ffdef.h lj_libdef.h lj_recdef.h lj_vmdef.h lj_folddef.h)
list (TRANSFORM LJ_GEN PREPEND "${LUAJIT_SOURCE_DIR}/")
set_source_files_properties(${LJ_GEN} PROPERTIES GENERATED TRUE)
FILE(GLOB LUAJIT_SRC "${LUAJIT_SOURCE_DIR}/lj_*.c" "${LUAJIT_SOURCE_DIR}/lib_*.c" "${CMAKE_SOURCE_DIR}/libs/lua-compat-5.3/c-api/*.c" "${CMAKE_SOURCE_DIR}/libs/lua-compat-5.3/*.c" "${CMAKE_SOURCE_DIR}/libs/rgon_lua51_extras/*.c")
LIST(REMOVE_ITEM LUAJIT_SRC "${CMAKE_SOURCE_DIR}/libs/lua-compat-5.3/lstrlib.c")
LIST(APPEND LUAJIT_SRC ${LJ_GEN})
add_library(Lua5.3.3r SHARED ${LUAJIT_SRC})
target_include_directories(Lua5.3.3r PRIVATE "${CMAKE_SOURCE_DIR}/libs")
target_compile_options(Lua5.3.3r PUBLIC "/MD")
target_compile_definitions(Lua5.3.3r PRIVATE LUA_BUILD_AS_DLL LUA_CORE LUAJIT_ENABLE_LUA52COMPAT)

include ("cmake/buildvm-files.cmake")

# IsaacRepentance.h/.cpp
FILE(GLOB ZHL_FILES ${CMAKE_SOURCE_DIR}/libzhl/functions/*.zhl)
LIST(APPEND ZHL_FILES ${CMAKE_SOURCE_DIR}/libzhl/functions/ExtraTypes)

add_custom_command(
  OUTPUT
    "${ZHLGEN_ISAAC_REPENTANCE_IMPL}"
    "${ZHLGEN_ISAAC_REPENTANCE_ASM}"
    "${ZHLGEN_ISAAC_REPENTANCE_ASM_OBJ}"
  COMMAND
    ${WINE_RUNNER} "$<TARGET_FILE_DIR:zhlparser>/zhlparser.exe"
      --output-header="${ZHLGEN_ISAAC_REPENTANCE_ITF_FILE_PATH}"
      --output-header-base="IsaacRepentance.h"
      --output-impl="${ZHLGEN_ISAAC_REPENTANCE_IMPL_FILE_PATH}"
      --output-hooks="${ZHLGEN_HOOKS_JSON_PATH}"
      --output-asm="${ZHLGEN_ISAAC_REPENTANCE_ASM_FILE_PATH}"
      --output-gen-lib="${ZHLGEN_STUB_FILE_PATH}"
      --gen-lib-cmd="/LD /std:c++${CMAKE_CXX_STANDARD} /I${ZHLGEN_TOP_LEVEL_INCLUDE_PATH} /I${ZHLGEN_LIBZHL_INCLUDE_PATH} /I${ZHLGEN_RAPIDXML_INCLUDE_PATH} /I${ZHLGEN_LUA_INCLUDE_PATH} /I${ZHLGEN_LUACOMPAT_C_API_INCLUDE_PATH} /Fo:${ZHLGEN_STUB_OBJ_PATH} /c ${ZHLGEN_STUB_FILE_PATH}"
      --gen-lib-tc="${ZHLGEN_TC_PATH}"
      --stub-obj="${ZHLGEN_STUB_OBJ_PATH}"
      --folder="${ZHLGEN_FUNCTIONS_PATH}"
      --file="${ZHLGEN_EXTRA_TYPES_PATH}"
  COMMAND
    # No need to perform path conversions here, because nasm can run in its native
    # environment, unlike the parser, minilua or buildvm which are all cross-compiled.
    ${NASM_RUNNER} -f win32 -o "${ZHLGEN_ISAAC_REPENTANCE_ASM_OBJ}" "${ZHLGEN_ISAAC_REPENTANCE_ASM}"
  WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/libzhlgen"
  DEPENDS
    ${ZHL_FILES}
    zhlparser
)
set_source_files_properties(${ZHLGEN_ISAAC_REPENTANCE_IMPL} PROPERTIES SYMBOLIC TRUE)

# ZHL
file(GLOB ZHL_SRC ${CMAKE_SOURCE_DIR}/libzhl/*.cpp ${CMAKE_SOURCE_DIR}/libzhl/*.h)
list(REMOVE_ITEM ZHL_SRC "${ZHLGEN_LIB_FILE}")
list(APPEND ZHL_SRC "${ZHLGEN_ISAAC_REPENTANCE_IMPL}" ${CMAKE_SOURCE_DIR}/libs/glad/src/glad.c "${ZHLGEN_ISAAC_REPENTANCE_ASM_OBJ}")
add_compile_definitions(GLAD_GLAPI_EXPORT GLAD_GLAPI_EXPORT_BUILD)
hook_library(libzhl SHARED libzhl_EXPORTS ${ZHL_SRC})
target_sources(libzhl PRIVATE "${ZHLGEN_ISAAC_REPENTANCE_ASM_OBJ}")
target_compile_options(libzhl_config INTERFACE "/MD" "/wd4251" "/wd4996" "/FI${CMAKE_SOURCE_DIR}/libs/rgon_lua51_extras/extras.h")
target_compile_options(libzhl_config INTERFACE "/EHs")
target_compile_definitions(libzhl_config INTERFACE CMAKE_ZHL_VERSION="${CMAKE_ZHL_VERSION}")

add_custom_command(TARGET libzhl POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_SOURCE_DIR}/libzhl/hooks.json" "$<TARGET_FILE_DIR:zhlparser>")
# wd4251 ignore warning C4251: 'type' : class 'type1' needs to have dll-interface to be used by clients of class 'type2'
# wd4996 ignores warning C4996: using a depricated function

# ZHL Loader
FILE(GLOB ZHL_LOADER_SRC ${CMAKE_SOURCE_DIR}/loader/*.cpp)
add_library (zhlLoader SHARED ${ZHL_LOADER_SRC})

target_link_libraries(zhlLoader "${IMAGEHLP_NAME}" libzhl)
target_compile_options(zhlLoader PUBLIC "/MD" "/wd4996")
target_compile_definitions(zhlLoader PRIVATE CMAKE_ZHL_VERSION="${CMAKE_ZHL_VERSION}")

# ImGUI
enable_language(RC)
set(FREETYPE_SRC
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/autofit/autofit.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftbase.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftbbox.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftbdf.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftbitmap.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftcid.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftfstype.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftgasp.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftglyph.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftgxval.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftinit.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftmm.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftotval.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftpatent.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftpfr.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftstroke.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftsynth.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/fttype1.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftwinfnt.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/bdf/bdf.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/bzip2/ftbzip2.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/cache/ftcache.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/cff/cff.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/cid/type1cid.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/gzip/ftgzip.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/lzw/ftlzw.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/pcf/pcf.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/pfr/pfr.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/psaux/psaux.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/pshinter/pshinter.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/psnames/psnames.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/raster/raster.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/sdf/sdf.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/sfnt/sfnt.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/smooth/smooth.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/svg/svg.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/truetype/truetype.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/type1/type1.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/type42/type42.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/winfonts/winfnt.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/builds/windows/ftsystem.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/builds/windows/ftdebug.c
  ${CMAKE_SOURCE_DIR}/libs/freetype/src/base/ftver.rc
)
add_library(freetype SHARED ${FREETYPE_SRC} ${WinSDK})
target_include_directories(freetype PUBLIC "${CMAKE_SOURCE_DIR}/libs/freetype/include")
target_compile_options(freetype PUBLIC "/MD")
set_target_properties(freetype PROPERTIES C_VISIBILITY_PRESET hidden)
target_compile_definitions(freetype PRIVATE FT2_BUILD_LIBRARY PRIVATE DLL_EXPORT _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)

FILE(GLOB IMGUI_SRC ${CMAKE_SOURCE_DIR}/libs/imgui/*.cpp)
FILE(GLOB IMGUI_BACKENDS_DIR ${CMAKE_SOURCE_DIR}/libs/imgui/backends/)
set(IMGUI_BACKENDS_DIR ${CMAKE_SOURCE_DIR}/libs/imgui/backends/)
add_library(imgui ${IMGUI_SRC} ${CMAKE_SOURCE_DIR}/libs/imgui/misc/freetype/imgui_freetype.h ${CMAKE_SOURCE_DIR}/libs/imgui/misc/freetype/imgui_freetype.cpp ${IMGUI_BACKENDS_DIR}/imgui_impl_opengl2.cpp ${IMGUI_BACKENDS_DIR}/imgui_impl_opengl2.h ${IMGUI_BACKENDS_DIR}/imgui_impl_opengl3.cpp ${IMGUI_BACKENDS_DIR}/imgui_impl_opengl3.h ${IMGUI_BACKENDS_DIR}/imgui_impl_opengl3_loader.h ${IMGUI_BACKENDS_DIR}/imgui_impl_win32.h ${IMGUI_BACKENDS_DIR}/imgui_impl_win32.cpp)
target_include_directories(imgui PUBLIC "${CMAKE_SOURCE_DIR}/libs/freetype/include")
target_compile_options(imgui PUBLIC "/MD")
target_compile_definitions(imgui PUBLIC IMGUI_ENABLE_FREETYPE IMGUI_USE_WCHAR32)

# Repentogon
file(GLOB_RECURSE REPENTOGON_SRC ${CMAKE_SOURCE_DIR}/repentogon/*.*)
# Display folder structure inside of VS solution - https://stackoverflow.com/a/54531576
foreach(_source IN ITEMS ${REPENTOGON_SRC})
    get_filename_component(_source_path "${_source}" PATH)
    string(REPLACE "${CMAKE_SOURCE_DIR}" "" _group_path "${_source_path}")
    string(REPLACE "/" "\\" _group_path "${_group_path}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()
# add_library(zhlREPENTOGON SHARED ${REPENTOGON_SRC} )
hook_library(zhlREPENTOGON SHARED zhlREPENTOGON_EXPORTS ${REPENTOGON_SRC})
target_compile_definitions(zhlREPENTOGON_config INTERFACE IMGUI_USE_WCHAR32)
target_compile_options(zhlREPENTOGON_config INTERFACE "/MD" "/MP" "/wd4251" "/wd4996")
target_compile_options(zhlREPENTOGON_config INTERFACE "/EHs")
target_compile_definitions(zhlREPENTOGON_config INTERFACE NOMINMAX CMAKE_REPENTOGON_VERSION="${CMAKE_REPENTOGON_VERSION}")

# Delirium
FILE(GLOB_RECURSE DELIRIUM_SRC ${CMAKE_SOURCE_DIR}/delirium/*.*)
foreach(_source IN ITEMS ${DELIRIUM_SRC})
    get_filename_component(_source_path "${_source}" PATH)
    string(REPLACE "${CMAKE_SOURCE_DIR}" "" _group_path "${_source_path}")
    string(REPLACE "/" "\\" _group_path "${_group_path}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()
add_library(zhlDelirium SHARED ${DELIRIUM_SRC})
target_link_libraries(zhlDelirium libzhl)
target_compile_options(zhlDelirium PUBLIC "/MD")
target_compile_options(zhlDelirium PRIVATE "/EHs")

add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/repentogon/resources" "$<TARGET_FILE_DIR:zhlREPENTOGON>/resources")
add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/repentogon/resources-repentogon" "$<TARGET_FILE_DIR:zhlREPENTOGON>/resources-repentogon")
add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/libs/lua-compat-5.3/compat53" "$<TARGET_FILE_DIR:zhlREPENTOGON>/resources/scripts/compat53")
# add_custom_command(TARGET zhlDelirium POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/delirium/resources-delirium" "$<TARGET_FILE_DIR:zhlDelirium>/resources-delirium")

add_subdirectory("libs/injector")
add_executable(offline_scanner "${CMAKE_SOURCE_DIR}/offline_scanner/offline_scanner.cpp")
target_include_directories(offline_scanner PRIVATE "${CMAKE_SOURCE_DIR}/libzhl" "${CMAKE_SOURCE_DIR}/libs/injector/include")
target_link_libraries(offline_scanner injector)


if(NOT ISAAC_DIRECTORY STREQUAL "")
    message (STATUS "Files will be installed to " ${ISAAC_DIRECTORY})
    add_custom_command(TARGET Lua5.3.3r POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE_DIR:Lua5.3.3r>/Lua5.3.3r.dll" "${ISAAC_DIRECTORY}")
    add_custom_command(TARGET zhlLoader POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE_DIR:zhlLoader>/zhlLoader.dll" "${ISAAC_DIRECTORY}")
    add_custom_command(TARGET libzhl POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE_DIR:libzhl>/libzhl.dll" "${ISAAC_DIRECTORY}")
	add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE_DIR:freetype>/freetype.dll" "${ISAAC_DIRECTORY}")
    add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE_DIR:zhlREPENTOGON>/zhlREPENTOGON.dll" "${ISAAC_DIRECTORY}")
	add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/repentogon/resources" "${ISAAC_DIRECTORY}/resources")
    add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/repentogon/resources-repentogon" "${ISAAC_DIRECTORY}/resources-repentogon")
    add_custom_command(TARGET zhlREPENTOGON POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/libs/lua-compat-5.3/compat53" "${ISAAC_DIRECTORY}/resources/scripts/compat53")
    # add_custom_command(TARGET zhlDelirium POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE_DIR:zhlDelirium>/zhlDelirium.dll" "${ISAAC_DIRECTORY}")
    # add_custom_command(TARGET zhlDelirium POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${PROJECT_SOURCE_DIR}/delirium/resources-delirium" "${ISAAC_DIRECTORY}/resources-delirium")
endif()

if (NOT ZHL_LOG_FILE STREQUAL "")
    add_compile_definitions(ZHL_LOG_FILE="${ZHL_LOG_FILE}")
endif()

add_dependencies(zhlREPENTOGON libzhl)

# STB parser
add_library(stb SHARED stbParser/stbParser.cpp)
add_executable(stbc stbParser/stbParserc.cpp)
target_link_libraries(stbc stb)
target_link_libraries(zhlREPENTOGON PRIVATE Lua5.3.3r libzhl freetype "Zydis" imgui ${OPENGL_LIBRARIES})
target_link_libraries(zhlREPENTOGON_base PRIVATE "Zydis")
target_link_libraries(libzhl PRIVATE Lua5.3.3r "Zydis" dbghelp ${IMAGEHLP_NAME})
target_link_libraries(libzhl_base PRIVATE "Zydis")


# Put libraries into folders
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_target_properties(freetype antlr4_shared imgui Lua5.3.3r stb stbc Zydis Zycore PROPERTIES FOLDER "External Libs")
set_target_properties(zhlLoader libzhl zhlparser PROPERTIES FOLDER "libzhl")
set_target_properties(zhlDelirium zhlREPENTOGON PROPERTIES FOLDER "Repentogon")

generate_hook_unique_namespaces(libzhl_base)
generate_hook_unique_namespaces(zhlREPENTOGON_base)