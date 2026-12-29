//===- ClosureOps.td - Closure dialect operations ----------*- tablegen -*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_OPS_TD
#define CLOSURE_CLOSURE_OPS_TD

include "Closure/ClosureDialect.td"
include "mlir/Interfaces/SideEffectInterfaces.td"

/// Base class for all operations in the closure dialect.
class Closure_Op<string mnemonic, list<Trait> traits = []>
    : Op<Closure_Dialect, mnemonic, traits>;

// Operations will be added here.

#endif // CLOSURE_CLOSURE_OPS_TD
