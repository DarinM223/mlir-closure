add_mlir_dialect_library(MLIRClosureDialect
  ClosureDialect.cpp
  ClosureOps.cpp
  ClosureTypes.cpp

  ADDITIONAL_HEADER_DIRS
  ${PROJECT_SOURCE_DIR}/include/Closure

  DEPENDS
  MLIRClosureOpsIncGen
  MLIRClosureTypesIncGen

  LINK_LIBS PUBLIC
  MLIRIR
  MLIRSideEffectInterfaces
)
