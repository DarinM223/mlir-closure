//===- ClosurePasses.td - Closure pass definitions ----------*- tablegen -*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_PASSES_TD
#define CLOSURE_CLOSURE_PASSES_TD

include "mlir/Pass/PassBase.td"

def ClosureConvertPass : Pass<"closure-convert", "::mlir::ModuleOp"> {
  let summary = "Converts closure.make, closure.return, and closure.call";
  let description = [{
    A pass that converts closure.make, closure.return, and closure.call
    to pass in the environment of free variables as an opaque pointer.
  }];
  let cppNamespace = "::closure";
}

#endif // CLOSURE_CLOSURE_PASSES_TD
