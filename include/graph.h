#ifndef GRAPH_H
#define GRAPH_H

struct edge{
	int weight;
	int next_node;
};

struct node{
	int edge_count;
	struct edge* edge_array;
};

struct graph{
	struct node* node_array;
	int graph_size;
};

struct min_heap_node{
	int distance_count;
	int graph_node_index;
};

void graph_generator(struct graph* graph);

void campus_graph_generator(struct graph* graph);

#endif

