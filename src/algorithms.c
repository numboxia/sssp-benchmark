#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include "algorithms.h"
#include "graph.h"

int check_dijkstra_end_condition(struct node* node, struct array_based_memory* array_based_memory, int destination_node_index, int current_node_index){
	int ret = 1; /* return state which there is no way to go destination node */
	
	if(destination_node_index == current_node_index) {
		ret = 2; /* return state which code reached to destination node */
	}
	else{
		for(int i = 0;i < node->edge_count;i++){  /* checking if there is an unvisited node. if yes, immediatly break loop */
			if(array_based_memory[node->edge_array[i].next_node].status == 0){
				ret = 0; /* return state which is continue loop */
				break;
			}
		}
	}
	return ret;
}

void update_array_based_memory(struct array_based_memory* array_based_memory, struct node* node, int current_distance, int current_node_index){
	for(int i = 0;i < node->edge_count;i++){
		if(node->edge_array[i].weight + current_distance < array_based_memory[node->edge_array[i].next_node].distance_count){
			array_based_memory[node->edge_array[i].next_node].distance_count = node->edge_array[i].weight + current_distance;
			array_based_memory[node->edge_array[i].next_node].previous_node = current_node_index;
		}
	} 
}

int find_closest_unvisited_node(struct graph* graph, struct node* node, struct array_based_memory* array_based_memory, int current_distance, int* current_node_index){
	int current_shortest_distance = INT_MAX;
	int current_shortest_distance_index = -1;
	for(int i = 0;i < node->edge_count;i++){ /* logic error in here, will check later */
		if(node->edge_array[i].weight + current_distance < current_shortest_distance && !array_based_memory[node->edge_array[i].next_node].status){
			current_shortest_distance = node->edge_array[i].weight + current_distance;
			current_shortest_distance_index = i;
		}
	}
	if(!(current_shortest_distance_index == -1)){
		array_based_memory[*current_node_index].status = 1;
		*current_node_index = node->edge_array[current_shortest_distance_index].next_node;
		*node = graph->node_array[*current_node_index];
	}
	return current_shortest_distance;
}

void array_based_dijkstra(struct graph* graph, int destination_node_index){
	struct node* current_node = &(graph->node_array[0]);
	struct array_based_memory* array_based_memory = 
		(struct array_based_memory*)malloc(sizeof(struct array_based_memory)*(graph->graph_size));

	for(int i = 0;i < graph->graph_size;i++){
		array_based_memory[i].previous_node = -1;
		array_based_memory[i].distance_count = INT_MAX;
		array_based_memory[i].status = 0;
	}
	
	int current_distance = 0;
	int ret = 0;
	int* current_node_index = (int*)malloc(sizeof(int));
	*current_node_index = 0;
	while(!(ret = check_dijkstra_end_condition(current_node, array_based_memory, destination_node_index, *current_node_index))){
		update_array_based_memory(array_based_memory, current_node, current_distance, *current_node_index);
		current_distance = find_closest_unvisited_node(graph, current_node, array_based_memory, current_distance, current_node_index);
	}
}
