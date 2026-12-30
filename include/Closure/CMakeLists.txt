add_mlir_dialect(ClosureOps closure)

set(LLVM_TARGET_DEFINITIONS ClosureTypes.td)
mlir_tablegen(ClosureTypes.h.inc -gen-typedef-decls -typedefs-dialect=closure)
mlir_tablegen(ClosureTypes.cpp.inc -gen-typedef-defs -typedefs-dialect=closure)
add_mlir_dialect_tablegen_target(MLIRClosureTypesIncGen)

set(LLVM_TARGET_DEFINITIONS ClosurePasses.td)
mlir_tablegen(ClosurePasses.h.inc -gen-pass-decls -name Closure)
add_public_tablegen_target(MLIRClosurePassIncGen)
