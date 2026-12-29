find_program(MLIR_CLOSURE_FILECHECK
  NAMES FileCheck
  HINTS "${LLVM_TOOLS_BINARY_DIR}"
)

find_program(MLIR_CLOSURE_LIT
  NAMES lit llvm-lit
  HINTS "${LLVM_TOOLS_BINARY_DIR}"
)

if(NOT MLIR_CLOSURE_FILECHECK OR NOT MLIR_CLOSURE_LIT)
  # Fall back to any system LLVM installation that provides these tools.
  file(GLOB _closure_llvm_dirs "/usr/lib/llvm-*")
  list(SORT _closure_llvm_dirs ORDER DESCENDING)
  foreach(_dir IN LISTS _closure_llvm_dirs)
    if(NOT MLIR_CLOSURE_FILECHECK AND EXISTS "${_dir}/bin/FileCheck")
      set(MLIR_CLOSURE_FILECHECK "${_dir}/bin/FileCheck")
    endif()
    if(NOT MLIR_CLOSURE_LIT AND EXISTS "${_dir}/build/utils/lit/lit.py")
      set(MLIR_CLOSURE_LIT "${_dir}/build/utils/lit/lit.py")
    elseif(NOT MLIR_CLOSURE_LIT AND EXISTS "${_dir}/bin/llvm-lit")
      set(MLIR_CLOSURE_LIT "${_dir}/bin/llvm-lit")
    endif()
  endforeach()
endif()

if(NOT MLIR_CLOSURE_FILECHECK)
  message(FATAL_ERROR "FileCheck not found; set MLIR_CLOSURE_FILECHECK")
endif()
if(NOT MLIR_CLOSURE_LIT)
  message(FATAL_ERROR "lit not found; set MLIR_CLOSURE_LIT")
endif()

set(MLIR_CLOSURE_BINARY_DIR "${CMAKE_BINARY_DIR}")
set(MLIR_CLOSURE_SOURCE_DIR "${CMAKE_SOURCE_DIR}")

configure_lit_site_cfg(
  ${CMAKE_CURRENT_SOURCE_DIR}/lit.site.cfg.py.in
  ${CMAKE_CURRENT_BINARY_DIR}/lit.site.cfg.py
  MAIN_CONFIG
  ${CMAKE_CURRENT_SOURCE_DIR}/lit.cfg.py
  PATHS
  MLIR_CLOSURE_BINARY_DIR
  MLIR_CLOSURE_FILECHECK
)

add_custom_target(check-mlir-closure
  COMMAND ${Python3_EXECUTABLE} ${MLIR_CLOSURE_LIT} -v
          ${CMAKE_CURRENT_BINARY_DIR}
  DEPENDS mlir-closure-opt
  COMMENT "Running mlir-closure regression tests"
  USES_TERMINAL
)

enable_testing()
add_test(NAME mlir-closure-lit
  COMMAND ${Python3_EXECUTABLE} ${MLIR_CLOSURE_LIT} -v
          ${CMAKE_CURRENT_BINARY_DIR}
)
