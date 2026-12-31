//===- ClosureOps.td - Closure dialect operations ----------*- tablegen -*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_OPS_TD
#define CLOSURE_CLOSURE_OPS_TD

include "Closure/ClosureDialect.td"
include "Closure/ClosureTypes.td"
include "mlir/Interfaces/SideEffectInterfaces.td"

/// Base class for all operations in the closure dialect.
class Closure_Op<string mnemonic, list<Trait> traits = []>
    : Op<Closure_Dialect, mnemonic, traits>;

// Operations will be added here.
def CallOp : Closure_Op<"call", [
  TypesMatchWith<
    "callee input types match argument types",
    "callee", "args",
    "::llvm::cast<::closure::ClosureType>($_self).getFunctionType().getInputs()">,
  TypesMatchWith<
    "callee result types match op result types",
    "callee", "results",
    "::llvm::cast<::closure::ClosureType>($_self).getFunctionType().getResults()">
]> {
    let arguments = (ins
        Closure:$callee,
        Variadic<AnyType>:$args
    );
    let results = (outs Variadic<AnyType>:$results);
    let assemblyFormat = [{
        $callee `(` $args `)` attr-dict `:` qualified(type($callee))
    }];
}

#endif // CLOSURE_CLOSURE_OPS_TD
