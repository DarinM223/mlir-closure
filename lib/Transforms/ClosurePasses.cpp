//===- ClosurePasses.cpp - Closure dialect passes ----------------*- C++-*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#include "Closure/ClosurePasses.h"

#include "mlir/IR/BuiltinOps.h"

#define GEN_PASS_DEF_CLOSURENOOPPASS
#include "Closure/ClosurePasses.h.inc"

namespace closure {

namespace {

struct ClosureNoOpPass
    : public impl::ClosureNoOpPassBase<ClosureNoOpPass> {
  using Base::Base;

  void runOnOperation() override {}
};

} // namespace

} // namespace closure
