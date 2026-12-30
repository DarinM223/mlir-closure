#include "Closure/ClosureDialect.h"
#include "Closure/ClosurePasses.h"
#include "mlir/Dialect/Arith/IR/ArithDialect.h"
#include "mlir/Dialect/Func/IR/FuncDialect.h"
#include "mlir/IR/DialectRegistry.h"
#include "mlir/Tools/mlir-opt/MlirOptMain.h"
#include "mlir/Transforms/Passes.h"

int main(int argc, char **argv) {
  mlir::DialectRegistry registry;
  registry.insert<mlir::arith::ArithDialect>();
  registry.insert<mlir::func::FuncDialect>();
  registry.insert<closure::ClosureDialect>();

  mlir::registerTransformsPasses();
  closure::registerClosurePasses();

  return mlir::asMainReturnCode(mlir::MlirOptMain(
      argc, argv, "mlir-closure optimizer driver\n", registry));
}
