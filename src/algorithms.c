#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include "algorithms.h"
#include "graph.h"

void update_array_based_memory(struct array_based_memory* array_based_memory, struct node* node, int current_distance, int current_node_index){
	for(int i = 0;i < node->edge_count;i++){
		if(node->edge_array[i].weight + current_distance < array_based_memory[node->edge_array[i].next_node].distance_count){
			array_based_memory[node->edge_array[i].next_node].distance_count = node->edge_array[i].weight + current_distance;
			array_based_memory[node->edge_array[i].next_node].previous_node = current_node_index;
		}
	} 
}

int find_shortest_distance(struct node* node, struct array_based_memory* array_based_memory, int current_distance){
	int current_shortest_distance = INT_MAX;
	for(int i = 0;i < node->edge_count;i++){
		current_shortest_distance = (node->edge_array[i].weight + current_distance < current_shortest_distance)? 
			(node->edge_array[i].weight + current_distance) : current_distance ;
	}
}

void array_based_dijkstra(struct graph* graph, int destination_node_index){
	struct node* current_node = &(graph->node_array[0]);
	struct array_based_memory* array_based_memory = 
		(struct array_based_memory*)malloc(sizeof(struct array_based_memory)*(graph->graph_size));

	for(int i = 0;i < graph->graph_size;i++){
		array_based_memory[i].previous_node = -1;
		array_based_memory[i].distance_count = INT_MAX;
		int status = 0;
	}
	
	int current_distance = 0;
	while(/*end condition?*/){
		update_array_based_memory();
		current_distance = find_shortest_distance(current_node, array_based_memory, current_distance);
	}
}
