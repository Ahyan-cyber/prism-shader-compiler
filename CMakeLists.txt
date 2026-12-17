cmake_minimum_required(VERSION 3.16)
project(ShaderCompiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(shader_engine
    src/main.cpp
    src/image.cpp
    src/ast.cpp
    src/lexer.cpp
    src/parser.cpp
    src/compiler.cpp
    src/vm.cpp
    src/benchmark.cpp
    src/window.cpp
)
target_include_directories(shader_engine PRIVATE include)
target_link_libraries(shader_engine PRIVATE OpenGL::GL glfw)