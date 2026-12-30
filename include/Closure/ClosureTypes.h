//===- ClosureTypes.h - Closure dialect types -------------------*- C++-*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_TYPES_H
#define CLOSURE_CLOSURE_TYPES_H

#include "Closure/ClosureDialect.h"
#include "mlir/IR/BuiltinTypes.h"
#include "mlir/IR/Types.h"

#define GET_TYPEDEF_CLASSES
#include "Closure/ClosureTypes.h.inc"

#endif // CLOSURE_CLOSURE_TYPES_H
