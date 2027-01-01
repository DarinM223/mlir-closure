// RUN: %closure-opt --closure-noop %s | %FileCheck %s

// CHECK: module @closure_test {
// CHECK-NEXT:   func.func @make_adder(%arg0: i32) -> !closure.closure<(i32) -> i32> {
// CHECK-NEXT:     %0 = closure.make {
// CHECK-NEXT:     ^bb0(%arg1: i32):
// CHECK-NEXT:       %1 = arith.addi %arg0, %arg1 : i32
// CHECK-NEXT:       closure.return %1 : i32
// CHECK-NEXT:     } : !closure.closure<(i32) -> i32>
// CHECK-NEXT:     return %0 : !closure.closure<(i32) -> i32>
// CHECK-NEXT:   }
// CHECK-NEXT:   func.func @use_adder(%arg0: !closure.closure<(i32) -> i32>, %arg1: i32) -> i32 {
// CHECK-NEXT:     %0 = closure.call %arg0(%arg1) : !closure.closure<(i32) -> i32>
// CHECK-NEXT:     return %0 : i32
// CHECK-NEXT:   }
// CHECK-NEXT: }
module @closure_test {
  func.func @make_adder(%x: i32) -> !closure.closure<(i32) -> i32> {
    // %x is defined in the enclosing scope and implicitly captured.
    %c = closure.make {
    ^bb0(%y: i32):
      %sum = arith.addi %x, %y : i32
      closure.return %sum : i32
    } : !closure.closure<(i32) -> i32>
    return %c : !closure.closure<(i32) -> i32>
  }

  func.func @use_adder(%c: !closure.closure<(i32) -> i32>, %v: i32) -> i32 {
    %res = closure.call %c(%v) : !closure.closure<(i32) -> i32>
    return %res : i32
  }
}
