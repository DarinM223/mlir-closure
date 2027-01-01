//===- ClosurePasses.cpp - Closure dialect passes ----------------*- C++-*-===//
//
// Part of the mlir-closure project.
//
//===----------------------------------------------------------------------===//

#include "Closure/ClosurePasses.h"
#include "Closure/ClosureOps.h"

#include "mlir/Dialect/Arith/IR/Arith.h"
#include "mlir/Dialect/Func/IR/FuncOps.h"
#include "mlir/Dialect/LLVMIR/LLVMTypes.h"
#include "mlir/IR/Builders.h"
#include "mlir/IR/BuiltinAttributes.h"
#include "mlir/IR/BuiltinOps.h"
#include "mlir/IR/IRMapping.h"
#include "mlir/Transforms/RegionUtils.h"

#define GEN_PASS_DEF_CLOSURECONVERTPASS
#include "Closure/ClosurePasses.h.inc"

namespace closure {

namespace {

struct ClosureConvertPass
    : public impl::ClosureConvertPassBase<ClosureConvertPass> {
  using Base::Base;

private:
  int32_t counter_ = 0;

  mlir::StringRef fresh(mlir::OpBuilder &builder) {
    std::string f = "closure_" + std::to_string(counter_++);
    auto attr = builder.getStringAttr(f);
    return attr.getValue();
  }

  // Opaque LLVM pointer type.
  mlir::Type getPtrTy(mlir::OpBuilder &builder) {
    return mlir::LLVM::LLVMPointerType::get(builder.getContext());
  }

  mlir::func::FuncOp getOrCreateMalloc(mlir::OpBuilder &builder,
                                       mlir::ModuleOp &module) {
    if (auto mallocOp = module.lookupSymbol<mlir::func::FuncOp>("malloc")) {
      return mallocOp;
    }
    // Reset insertion point back to original one after scope ends.
    mlir::OpBuilder::InsertionGuard guard(builder);
    builder.setInsertionPointToStart(module.getBody());

    auto i64Ty = builder.getI64Type();
    auto fnTy = builder.getFunctionType({i64Ty}, {getPtrTy(builder)});
    auto mallocOp =
        mlir::func::FuncOp::create(builder, module->getLoc(), "malloc", fnTy);
    mallocOp.setPrivate();
    return mallocOp;
  }

  mlir::func::FuncOp hoistClosureFunction(mlir::OpBuilder &builder,
                                          mlir::ModuleOp &module,
                                          mlir::FunctionType type) {
    auto funcName = fresh(builder);
    mlir::OpBuilder::InsertionGuard guard(builder);
    builder.setInsertionPointToStart(module.getBody());
    auto funcOp =
        mlir::func::FuncOp::create(builder, module.getLoc(), funcName, type);
    return funcOp;
  }

public:
  void runOnOperation() override {
    mlir::ModuleOp module = getOperation();
    mlir::OpBuilder builder(module.getBodyRegion());
    mlir::Type ptrTy = getPtrTy(builder);

    module.walk([&](mlir::Operation *mop) {
      if (auto op = mlir::dyn_cast<MakeOp>(mop)) {
        builder.setInsertionPoint(op);

        llvm::SetVector<mlir::Value> captures;
        mlir::getUsedValuesDefinedAbove(op.getBody(), captures);
        llvm::SmallVector<mlir::Type> envTypes;
        envTypes.push_back(ptrTy);
        for (auto value : captures) {
          envTypes.push_back(value.getType());
        }
        auto envType = mlir::LLVM::LLVMStructType::getLiteral(
            builder.getContext(), envTypes);
        auto layout = mlir::DataLayout::closest(op);
        uint64_t envSize = layout.getTypeSize(envType).getFixedValue();
        mlir::Value envSizeValue = mlir::arith::ConstantIntOp::create(
            builder, module.getLoc(), envSize, 64);

        auto mallocOp = getOrCreateMalloc(builder, module);
        auto callMallocOp = mlir::func::CallOp::create(
            builder, module.getLoc(), mallocOp, mlir::ValueRange{envSizeValue});
        mlir::Value envPtr = callMallocOp.getResult(0);

        llvm::SmallVector<mlir::Type> argTypes(
            op->getRegion(0).getArgumentTypes());
        argTypes.insert(0, envType);
        auto funcType = builder.getFunctionType(argTypes, op->getResultTypes());
        auto funcOp = hoistClosureFunction(builder, module, funcType);
        // TODO: insert function to unpack the values from the closure into
        // new values
        // TODO: insert mapping from the original function arguments to the
        // unpacked values in mapping.
        mlir::IRMapping mapping;
        op->getRegion(0).cloneInto(&funcOp.getBody(), mapping);
        // TODO: tuple the function ptr with the allocated environment
      } else if (auto op = mlir::dyn_cast<ReturnOp>(mop)) {
        builder.setInsertionPoint(op);
        auto returnOp = mlir::func::ReturnOp::create(builder, module.getLoc());
        op->replaceAllUsesWith(returnOp);
        op->erase();
      } else if (auto op = mlir::dyn_cast<CallOp>(mop)) {
        // TODO: unpack (fn_ptr, env_ptr)
        // rewrite to func.call_indirect fn_ptr(env_ptr, args)
      }
    });
  }
};

} // namespace

} // namespace closure
