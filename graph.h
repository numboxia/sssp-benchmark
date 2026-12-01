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
};

#endif
