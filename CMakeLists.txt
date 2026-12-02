cmake_minimum_required(VERSION 3.16)
project(sssp_benchmark C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra)

add_executable(sssp_benchmark
    src/main.c
    src/graph_generator.c
)

target_compile_definitions(sssp_benchmark PRIVATE
    VERTEX_COUNT=1000
    DENSITY=0.25
)
