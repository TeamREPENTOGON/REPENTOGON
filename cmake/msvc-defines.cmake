message (STATUS "Building natively on Windows")

set (WINE_RUNNER "")
if (NOT DEFINED NASM_RUNNER)
  message (FATAL_ERROR "Please define NASM_RUNNER to point to the nasm executable used to translate assembly to object files")
elseif (NOT EXISTS "${NASM_RUNNER}")
  message (FATAL_ERROR "Provided nasm binary '${NASM_RUNNER}' does not exist")
endif ()

set (IMAGEHLP_NAME "Imagehlp")

if (NOT DEFINED ZHLGEN_TC)
  get_filename_component (ZHLGEN_TC "${CMAKE_CXX_COMPILER}" DIRECTORY)
endif ()