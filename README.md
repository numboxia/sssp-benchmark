# Single-Source Shortest Path (SSSP) Algorithms Performance Analysis

This project is developed in the C11 standard to measure the execution times of **Array-Based Dijkstra**, **Min-Heap-Based Dijkstra**, and **Bellman-Ford** algorithms on directed and weighted graphs with nanosecond ($\text{ns}$) precision, cross-check their correctness, and compare them against their theoretical complexities.

---

## Quick Start and Build Commands

The project uses **CMake ($\ge 3.16$)** and receives test parameters via compile-time preprocessor macros (`-D...`). All parameters must be defined during compilation.

### 1. Sparse Graph Test Example
Generates 250 random sparse ($E \approx 4V$), positively weighted graphs with $V = 1000$ vertices and measures the shortest path from node `0` to node `999`:

```bash
cmake -B build \
  -DVERTEX_COUNT=1000 \
  -DGRAPH_DENSITY=1 \
  -DDESTINATION_NODE=999 \
  -DGRAPH_GENERATOR_OPTION=0
cmake --build build
./build/sssp_benchmark
```

### 2. Dense Graph Test Example
Compares the algorithms across 250 random dense ($E \approx V^2 / 4$), positively weighted graphs with $V = 2000$ vertices:

```bash
cmake -B build \
  -DVERTEX_COUNT=2000 \
  -DGRAPH_DENSITY=0 \
  -DDESTINATION_NODE=1999 \
  -DGRAPH_GENERATOR_OPTION=0
cmake --build build
./build/sssp_benchmark
```

### 3. Fixed 20-Node Campus Road Network Example
Runs a 5-iteration test on a fixed campus map consisting of 20 vertices and 40 directed edges (`0` Main Entrance $\to$ `19` East Gate):

```bash
cmake -B build \
  -DVERTEX_COUNT=20 \
  -DGRAPH_DENSITY=1 \
  -DDESTINATION_NODE=19 \
  -DGRAPH_GENERATOR_OPTION=2
cmake --build build
./build/sssp_benchmark
```

### 4. Negative-Weight Edge Test Example
Generates random graphs that may also contain negative weights in the $[-10, 9]$ range:

```bash
cmake -B build \
  -DVERTEX_COUNT=500 \
  -DGRAPH_DENSITY=1 \
  -DDESTINATION_NODE=499 \
  -DGRAPH_GENERATOR_OPTION=1
cmake --build build
./build/sssp_benchmark
```

> **Note:** When rebuilding with different parameters, it is recommended to run `cmake -B build ...` directly with the new `-D` flags or clean the build directory using `rm -rf build` to avoid conflicts with cached variables.

---

## CMake Parameters and Flag Descriptions

Below are the 4 core configuration variables defined in `CMakeLists.txt` that must be provided during compilation:

| CMake Flag | Type | Description and Valid Values |
| :--- | :--- | :--- |
| `-DVERTEX_COUNT` | Integer | Specifies the total number of vertices ($V$) in the graph. Automatically set to `20` in campus mode (`GRAPH_GENERATOR_OPTION=2`). |
| `-DGRAPH_DENSITY` | `0` or `1` | Determines graph edge density:<br>• `1`: **Sparse graph** ($E \approx 4V$)<br>• `0`: **Dense graph** ($E \approx V^2 / 4$) |
| `-DDESTINATION_NODE` | Integer | Target vertex index for the shortest path search ($0 \le \text{target} < V$). The source vertex is always `0`. |
| `-DGRAPH_GENERATOR_OPTION` | `0`, `1`, or `2` | Selects the graph generation mode:<br>• `0`: Generates **250 random graphs** with positive weights ($[1, 10000]$).<br>• `1`: Generates **250 random graphs** with negative and positive weights ($[-10, 9]$).<br>• `2`: Runs the fixed 20-vertex, 40-edge **campus road network** 5 times. |

---

## Implemented Algorithms (`opt` Options)

Each generated graph instance is sequentially passed as input to three different shortest path algorithms:

1. **Array-Based Dijkstra (`opt = 0`):** Selects the nearest unvisited vertex using a linear scan. Time complexity is $O(V^2)$.
2. **Min-Heap-Based Dijkstra (`opt = 1`):** Extracts the minimum-distance vertex in $O(\log V)$ time using a binary min-heap data structure and a *lazy-deletion* approach. Time complexity is $O((V+E)\log V)$.
3. **Bellman-Ford (`opt = 2`):** Relaxes all edges for at most $V - 1$ passes (*relaxation*), terminates early if convergence is reached (`memory_changed == 0`), and detects negative-weight cycles via a $V$-th pass check. Time complexity is $O(VE)$.

---

## Project Directory Structure

```text
.
├── CMakeLists.txt          # C11 build settings and preprocessor definitions
├── include/ (or root)
│   ├── algorithms.h        # Memory structures and main algorithm interface
│   ├── graph.h             # Graph, node, edge, and min-heap node structures
│   ├── min-heap.h          # Min-heap push/pop function declarations
│   └── reporter.h          # Benchmark result structure and reporting interface
└── src/
    ├── main.c              # Test loop (250 random or 5 campus runs)
    ├── graph_generator.c   # Sparse/dense random graph and campus network generator
    ├── algorithms.c        # Dijkstra (array & min-heap) and Bellman-Ford implementations
    ├── min-heap.c          # Binary min-heap reheap-up/reheap-down operations
    └── reporter.c          # Console table output for each graph and average execution times
```

---

## Output Format and Measurement Methodology

* **Time Precision:** Execution times are measured with nanosecond ($\text{ns}$) resolution using `CLOCK_MONOTONIC`. Dynamic memory allocation (`malloc`/`calloc`) and path reconstruction (`reconstruct_shortest_path`) steps are excluded from timing measurements.
* **Console Output:** Upon completion, the program lists the computed shortest distance (`dist`) and execution times in milliseconds/nanoseconds for each graph run, followed by a summary table of **average execution times** across all runs at the bottom.
