add_mlir_dialect(ClosureOps closure)

set(LLVM_TARGET_DEFINITIONS ClosurePasses.td)
mlir_tablegen(ClosurePasses.h.inc -gen-pass-decls -name Closure)
add_public_tablegen_target(MLIRClosurePassIncGen)
