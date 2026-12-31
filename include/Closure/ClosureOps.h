//===- ClosureOps.h - Closure dialect operations -----------------*- C++-*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_OPS_H
#define CLOSURE_CLOSURE_OPS_H

#include "Closure/ClosureDialect.h"
#include "Closure/ClosureTypes.h"
#include "mlir/IR/BuiltinTypes.h"
#include "mlir/IR/OpDefinition.h"
#include "mlir/Interfaces/SideEffectInterfaces.h"

#define GET_OP_CLASSES
#include "Closure/ClosureOps.h.inc"

#endif // CLOSURE_CLOSURE_OPS_H
