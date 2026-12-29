//===- ClosurePasses.td - Closure pass definitions ----------*- tablegen -*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_PASSES_TD
#define CLOSURE_CLOSURE_PASSES_TD

include "mlir/Pass/PassBase.td"

def ClosureNoOpPass : Pass<"closure-noop", "::mlir::ModuleOp"> {
  let summary = "Placeholder no-op pass for the closure dialect";
  let description = [{
    A placeholder pass that leaves the module unchanged. It exists to exercise
    the pass registration and TableGen plumbing.
  }];
  let cppNamespace = "::closure";
}

#endif // CLOSURE_CLOSURE_PASSES_TD
