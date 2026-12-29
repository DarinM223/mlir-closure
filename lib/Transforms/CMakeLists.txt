add_mlir_library(MLIRClosureTransforms
  ClosurePasses.cpp

  ADDITIONAL_HEADER_DIRS
  ${PROJECT_SOURCE_DIR}/include/Closure

  DEPENDS
  MLIRClosurePassIncGen

  LINK_LIBS PUBLIC
  MLIRClosureDialect
  MLIRIR
  MLIRPass
)
