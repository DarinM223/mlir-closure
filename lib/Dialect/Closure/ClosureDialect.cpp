//===- ClosureDialect.cpp - Closure dialect implementation ------*- C++-*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#include "Closure/ClosureDialect.h"

using namespace closure;

void ClosureDialect::initialize() {}

#include "Closure/ClosureOpsDialect.cpp.inc"
