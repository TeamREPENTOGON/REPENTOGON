function (buildvm_file mode obj)
  translate_path ("${LUAJIT_SOURCE_DIR}/${obj}" OUT_PATH)
  add_custom_command (
    OUTPUT
      "${LUAJIT_SOURCE_DIR}/${obj}"
    COMMAND
      ${WINE_RUNNER} "$<TARGET_FILE_DIR:buildvm>/buildvm.exe" -m ${mode}
        -o ${OUT_PATH} ${ALL_LIB}
    WORKING_DIRECTORY "${LUAJIT_SOURCE_DIR}"
    DEPENDS buildvm
  )
endfunction ()

buildvm_file (peobj lj_vm.obj)
buildvm_file (bcdef lj_bcdef.h)
buildvm_file (ffdef lj_ffdef.h)
buildvm_file (libdef lj_libdef.h)
buildvm_file (recdef lj_recdef.h)
buildvm_file (vmdef lj_vmdef.h)

translate_path ("${LUAJIT_SOURCE_DIR}/lj_folddef.h" LUAJIT_FOLDDEF_PATH)
translate_path ("${LUAJIT_SOURCE_DIR}/lj_opt_fold.c" LUAJIT_FOLD_OPT_PATH)
add_custom_command(
  OUTPUT
    "${LUAJIT_SOURCE_DIR}/lj_folddef.h"
  COMMAND
    ${WINE_RUNNER} "$<TARGET_FILE_DIR:buildvm>/buildvm.exe" -m folddef -o
      ${LUAJIT_FOLDDEF_PATH} ${LUAJIT_FOLD_OPT_PATH}
  WORKING_DIRECTORY "${LUAJIT_SOURCE_DIR}"
  DEPENDS buildvm
)

