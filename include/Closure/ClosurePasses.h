//===- ClosurePasses.h - Closure pass entrypoints ----------------*- C++-*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#ifndef CLOSURE_CLOSURE_PASSES_H
#define CLOSURE_CLOSURE_PASSES_H

#include "mlir/Pass/Pass.h"

#define GEN_PASS_DECL_CLOSURECONVERTPASS
#include "Closure/ClosurePasses.h.inc"

#define GEN_PASS_REGISTRATION
#include "Closure/ClosurePasses.h.inc"

#endif // CLOSURE_CLOSURE_PASSES_H
