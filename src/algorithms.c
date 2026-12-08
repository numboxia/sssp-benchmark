#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include "algorithms.h"
#include "min-heap.h"

int check_dijkstra_end_condition(int destination_node_index, int current_node_index){
	int ret = 0; /* continue loop */
	if(current_node_index == -1){
		ret = 1; /* return state which there is no way to go destination node */
	}
	
	if(destination_node_index == current_node_index) {
		ret = 2; /* return state which code reached to destination node */
	}
	return ret;
}

void update_array_based_memory(struct array_based_memory* array_based_memory, struct min_heap_memory* min_heap_memory,
							   struct node* node, int current_distance, int current_node_index, int opt){
	for(int i = 0;i < node->edge_count;i++){
		if(node->edge_array[i].weight + current_distance < array_based_memory[node->edge_array[i].next_node].distance_count){
			array_based_memory[node->edge_array[i].next_node].distance_count = node->edge_array[i].weight + current_distance;
			array_based_memory[node->edge_array[i].next_node].previous_node = current_node_index;
			if(opt){
				min_heap_memory_push(min_heap_memory, current_node_index, node->edge_array[i].weight + current_distance);
			}
		}
	} 
}

int find_shortest_path(struct graph* graph, struct node** node, struct array_based_memory* array_based_memory,
					   struct min_heap_memory* min_heap_memory, int* current_node_index, int opt){
	int current_shortest_distance = INT_MAX;
	int current_shortest_distance_index = -1;
	if(opt){ /* if normal dijkstra selected */
		for(int i = 0;i < graph->graph_size;i++){
			if(current_shortest_distance > array_based_memory[i].distance_count && !array_based_memory[i].status){
				current_shortest_distance = array_based_memory[i].distance_count;
				current_shortest_distance_index = i;
			}
		}
	}
	else if(opt){ /* if min-heap dijkstra selected */
		current_shortest_distance_index = min_heap_memory->min_heap_array[0].graph_node_index;
		current_shortest_distance = min_heap_memory_pop(min_heap_memory);
	}

	if(!(current_shortest_distance_index == -1)){
		*current_node_index = current_shortest_distance_index;
		array_based_memory[*current_node_index].status = 1;
		*node = &(graph->node_array[*current_node_index]);
	}
	else{
		*current_node_index = current_shortest_distance_index;
	}
	return current_shortest_distance;
}

void array_based_dijkstra(struct graph* graph, int destination_node_index, int opt){
	struct node* current_node = &(graph->node_array[0]);
	struct array_based_memory* array_based_memory = 
		(struct array_based_memory*)malloc(sizeof(struct array_based_memory)*(graph->graph_size));
	struct min_heap_memory* min_heap_memory = calloc(1, sizeof(struct min_heap_memory));

	for(int i = 0;i < graph->graph_size;i++){
		array_based_memory[i].previous_node = -1;
		array_based_memory[i].distance_count = INT_MAX;
		array_based_memory[i].status = 0;
	}
    /* a fix for an edge case */
	array_based_memory[0].distance_count = 0; 
	array_based_memory[0].status = 1;
	
	int current_distance = 0;
	int ret = 0;
	int* current_node_index = (int*)malloc(sizeof(int));
	*current_node_index = 0;
	while(!(ret = check_dijkstra_end_condition(destination_node_index, *current_node_index))){
		update_array_based_memory(array_based_memory, min_heap_memory, current_node, current_distance, *current_node_index, opt);
		current_distance = find_shortest_path(graph, &current_node, array_based_memory, min_heap_memory, current_node_index, opt);
	}
}
