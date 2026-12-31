//===- ClosureDialect.td - Closure dialect definition -----*- tablegen -*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_DIALECT_TD
#define CLOSURE_CLOSURE_DIALECT_TD

include "mlir/IR/OpBase.td"

def Closure_Dialect : Dialect {
  let name = "closure";
  let summary = "Dialect for the mlir-closure project";
  let description = [{
    The `closure` dialect contains ops for describing closures.
    It is intended to have a closure conversion pass.
  }];
  let cppNamespace = "::closure";
  let hasTypes = 1;
  let useDefaultOperationRegistration = 1;
}

#endif // CLOSURE_CLOSURE_DIALECT_TD
