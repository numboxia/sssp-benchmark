#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "graph.h"
#include "reporter.h"

struct array_based_memory{
	int previous_node;
	int distance_count;
	int status; /*0 = unvisited, 1 = visited*/
};

struct min_heap_memory{
	int size;
	struct min_heap_node* min_heap_array;
};

struct results algorithms(struct graph* graph, int destination_node_index, int opt);

#endif
