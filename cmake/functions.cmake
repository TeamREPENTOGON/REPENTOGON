# Translate a path to the Windows format. If not cross-compiling this function
# is a no-op. If cross-compiling (from Linux to Windows), the function uses
# winepath to perform the conversion.
#
# CLANG_CL_XCC needs to be defined for this function to behave properly. Make
# sure your include order is correct.
function (translate_path src dst)
  if (CLANG_CL_XCC EQUAL 0)
    set ("${dst}" "${src}" PARENT_SCOPE)
  else ()
    execute_process(COMMAND winepath -w "${src}" OUTPUT_VARIABLE TRANSLATED_PATH)
    string(STRIP "${TRANSLATED_PATH}" TRANSLATED_PATH_STRIPPED)
    string(REPLACE \\ \\\\ TRANSLATED_PATH_ESCAPED "${TRANSLATED_PATH_STRIPPED}")
    message (STATUS "translate_path (Unix to Wine): original path = ${src}, converted path = ${TRANSLATED_PATH_ESCAPED}")
    set ("${dst}" "${TRANSLATED_PATH_ESCAPED}" PARENT_SCOPE)
  endif ()
endfunction ()

# Generate the library ${libname}, which is of type ${kind}, with an internal
# define ${export} that can be used to switch between __declspec(dllexport) and
# __declspec(dllimport). Additional parameters are the names of the files that
# are part of the library.
#
# The generated library will contain an additional assembly file that contains
# the implementation of super() for every hook exported by the files in the
# varidic arguments of the function.
function (clang_cl_library libname kind export)
  # message(STATUS "Adding clang-cl library with objects: ${ARGN}")
  add_library("${libname}_config" INTERFACE)
  if (CLANG_CL_XCC EQUAL 1)
    add_library("${libname}_base" OBJECT ${ARGN})
    target_compile_definitions("${libname}_base" PUBLIC "${export}")
    target_link_libraries("${libname}_base" PUBLIC "${libname}_config")

    set (ASM_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${libname}.asm")
    set (ASM_OUTPUT_OBJ "${ASM_OUTPUT}.obj")
    translate_path ("${ASM_OUTPUT}" ASM_OUTPUT_PATH)
    translate_path ("${ASM_OUTPUT_OBJ}" ASM_OUTPUT_OBJ_PATH)

    set (OBJ_FILE_LIST "${CMAKE_CURRENT_BINARY_DIR}/obj_list_${libname}_$<CONFIG>.txt")
    translate_path ("${OBJ_FILE_LIST}" OBJ_FILE_LIST_PATH)
    file (GENERATE OUTPUT "${OBJ_FILE_LIST}" CONTENT "$<JOIN:$<TARGET_OBJECTS:${libname}_base>,\n>")
    add_custom_command(
      OUTPUT
	"${ASM_OUTPUT}"
	"${ASM_OUTPUT_OBJ}"
      COMMAND
	"$<TARGET_FILE_DIR:super_asm_generator>/super_asm_generator.exe"
	  --output="${ASM_OUTPUT_PATH}"
	  --toolchain="${ZHLGEN_TC_PATH}"
	  --file-list="${OBJ_FILE_LIST_PATH}"
      COMMAND
        ${NASM_RUNNER} -fwin32 -o "${ASM_OUTPUT_OBJ}" "${ASM_OUTPUT}"
      DEPENDS
	$<TARGET_OBJECTS:${libname}_base>
	${OBJ_FILE_LIST}
	super_asm_generator
    )
    add_library ("${libname}" "${kind}" "${ASM_OUTPUT_OBJ}")
    target_link_libraries ("${libname}" PRIVATE "${libname}_base")
  else ()
    add_library ("${libname}" "${kind}" ${ARGN})
    target_link_libraries("${libname}" PUBLIC "${libname}_config")
  endif ()
endfunction ()

# For every source of ${target}, add an additional define unique to that file
# that can be used to generate a unique namespace name for all hooks defined
# in that file. This is used to replace the legacy anonymous namespaces of ZHL,
# as those are incompatible with a clang-cl build that requires external symbols
# inside anonymous namespaces.
#
# This function should only be invoked once all the sources of the target have
# been added to it, otherwise some files may end up with missing defines.
function (generate_hook_unique_namespaces target)
  get_target_property (srcs ${target} SOURCES)
  message (STATUS "generate_hook_unique_namespaces: ${target} -> ${srcs}")
  foreach (src IN LISTS srcs)
    if (src MATCHES "\\.(cpp|cxx|cc)$")
      file (RELATIVE_PATH rel "${CMAKE_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/${src}")
      string (MD5 hash "${target}/${rel}")
      set_property (SOURCE "${src}" APPEND PROPERTY COMPILE_DEFINITIONS ZHL_HOOK_NS_ID=T${hash})
    endif ()
  endforeach ()
endfunction ()


