cmake_minimum_required(VERSION 3.16)
project(ShaderCompiler LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include_directories(include)
add_executable(shader_engine
    src/main.cpp
    src/image.cpp
    src/ast.cpp
    src/lexer.cpp
    src/parser.cpp
    src/compiler.cpp
    src/vm.cpp
    src/benchmark.cpp
)
target_compile_options(shader_engine PRIVATE -Wall -Wextra)