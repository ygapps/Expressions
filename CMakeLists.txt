cmake_minimum_required(VERSION 3.30)
project(Expression)

set(CMAKE_CXX_STANDARD 17)
set(LLVM_DIR "/opt/local/libexec/llvm-14/lib/cmake/llvm")

find_package(LLVM REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

include_directories(${LLVM_INCLUDE_DIRS})
link_directories(${LLVM_LIBRARY_DIRS})
add_definitions(${LLVM_DEFINITIONS})

add_executable(Expression main.cpp
        context.cpp
        codegen.cpp
        ast.h
)

llvm_map_components_to_libnames(llvm_libs
        orcjit
        native
        nativecodegen
        support
        core
        passes
        executionengine
        irreader
        interpreter
        mcjit
        asmparser
        asmprinter
        target
)
target_link_libraries(Expression ${llvm_libs})