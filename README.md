mlir-closure
============

A closure dialect for MLIR.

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
