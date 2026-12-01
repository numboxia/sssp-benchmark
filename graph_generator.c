#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

struct edge* create_edge(struct edge* edge_array, int next_node, int edge_count){
	edge_array = realloc(edge_array, sizeof(struct edge)*(++edge_count));
	edge_array[edge_count - 1].next_node = next_node;
	edge_array[edge_count - 1].weight = rand()%100 + 1;

	return edge_array;
}

struct graph graph_generator(struct graph graph, int graph_size){
	graph.node_array = (struct node*)calloc(graph_size, sizeof(struct node));
	
	/*Creating a backbone, meaning linking every node for the first time.*/
	for(int i = 0;i < graph_size - 1;i++){
		graph.node_array[i].edge_array = create_edge(graph.node_array[i].edge_array, i+1, graph.node_array[i].edge_count);
	}

	for(;;){

	}
	
	return graph;
}
