cmake_minimum_required(VERSION 3.28)
project(mlir-closure)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_MODULE_STD OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

find_package(LLVM 24 CONFIG REQUIRED)
find_package(MLIR CONFIG REQUIRED)

list(APPEND CMAKE_MODULE_PATH "${MLIR_CMAKE_DIR}")
list(APPEND CMAKE_MODULE_PATH "${LLVM_CMAKE_DIR}")

include(TableGen)
include(AddLLVM)
include(AddMLIR)
include(HandleLLVMOptions)

find_package(Python3 COMPONENTS Interpreter REQUIRED)

include_directories(${LLVM_INCLUDE_DIRS})
include_directories(${MLIR_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

include_directories(include/)
include_directories(${CMAKE_CURRENT_BINARY_DIR}/include)

add_compile_options(
    "-Wall"
    "-Wextra"
    "-Wpedantic"
    "-g"
    "-fsanitize=address,leak,undefined"
    "-fno-sanitize=vptr"
)
add_link_options("-fsanitize=address,leak,undefined")

add_subdirectory(include/Closure)
add_subdirectory(lib)

add_executable(mlir-closure-opt src/main.cpp)
target_link_libraries(mlir-closure-opt PRIVATE
    MLIRClosureDialect
    MLIRClosureTransforms
    MLIRIR
    MLIRParser
    MLIRPass
    MLIRTransforms
    MLIRMlirOptMain
    LLVM
)

enable_testing()
add_subdirectory(test)
