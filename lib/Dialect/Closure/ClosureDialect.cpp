//===- ClosureDialect.cpp - Closure dialect implementation ------*- C++-*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#include "Closure/ClosureDialect.h"

using namespace closure;

void ClosureDialect::initialize() {
  // No operations, attributes, or types are registered yet.
}

#include "Closure/ClosureOpsDialect.cpp.inc"
