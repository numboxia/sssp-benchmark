cmake_minimum_required(VERSION 3.16)
project(sssp_benchmark C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra)

add_executable(sssp_benchmark
    src/main.c
    src/graph_generator.c
	src/algorithms.c
	src/min-heap.c
	src/reporter.c
)

add_compile_definitions(
	VERTEX_COUNT=${VERTEX_COUNT}
	GRAPH_DENSITY=${GRAPH_DENSITY} # 0 = dense, 1 = sparse
	DESTINATION_NODE=${DESTINATION_NODE}
	GRAPH_GENERATOR_OPTION=${GRAPH_GENERATOR_OPTION} # 0 = random generator, 1 = real life street example, 2 = graph with negative weights
)

