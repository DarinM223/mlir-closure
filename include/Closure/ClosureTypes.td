//===- ClosureTypes.td - Closure dialect types -----------*- tablegen -*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_TYPES_TD
#define CLOSURE_CLOSURE_TYPES_TD

include "Closure/ClosureDialect.td"
include "mlir/IR/AttrTypeBase.td"

class Closure_Type<string name, string typeMnemonic> : TypeDef<Closure_Dialect, name> {
    let mnemonic = typeMnemonic;
}

def Closure : Closure_Type<"Closure", "closure"> {
    let summary = "A closure of a function type";
    let description = [{
        A closure that is a function with an environment of free variables
    }];
    let parameters = (ins FunctionType:$functionType);
    let assemblyFormat = "`<` $functionType `>`";
}

#endif // CLOSURE_CLOSURE_TYPES_TD
