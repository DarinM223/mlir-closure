mlir-closure
============

A standalone MLIR project containing a sample `closure` dialect. The dialect is
currently a no-op scaffold: it registers itself with MLIR and provides a
placeholder `closure-noop` pass, but defines no operations, attributes, or
types yet.

Layout
------

- `include/Closure/` — TableGen definitions (`.td`) and C++ headers for the
  dialect, operations, and passes.
- `lib/Dialect/Closure/` — dialect and operation implementations.
- `lib/Transforms/` — pass implementations.
- `src/main.cpp` — `mlir-closure-opt` driver.

Building
--------

```
cmake -DCMAKE_PREFIX_PATH=~/local/llvm -G Ninja .
ninja
```

Where `~/local/llvm` is the path to the locally installed LLVM repo (currently at the unreleased version LLVM 24).

Running
-------

```
echo 'module {}' | ./mlir-closure-opt --closure-noop
./mlir-closure-opt --list-passes | grep closure
```

Testing
-------

```
ninja check-mlir-closure
# or
ctest --output-on-failure
```
