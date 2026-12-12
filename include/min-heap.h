#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include "algorithms.h"

int min_heap_memory_pop(struct min_heap_memory* min_heap_memory);

void min_heap_memory_push(struct min_heap_memory* min_heap_memory, int node_index, int distance_count);

#endif /* MIN_HEAP_H */
