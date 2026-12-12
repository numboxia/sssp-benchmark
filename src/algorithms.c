#define _POSIX_C_SOURCE 199309L
#include <time.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include "../include/algorithms.h"
#include "../include/graph.h"
#include "../include/min-heap.h"

void reconstruct_shortest_path(struct array_based_memory* array_based_memory, int destination_node_index, int** shortest_path){
	int count = 1;
	(*shortest_path)[0] = destination_node_index;
	for(int i = destination_node_index;  i != 0;  i = array_based_memory[i].previous_node){
		*shortest_path = realloc(*shortest_path, ++count*4);
		(*shortest_path)[count - 1] = array_based_memory[i].previous_node;
	}
}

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
							   struct node* node, int current_distance, int current_node_index, int opt, int* memory_changed){
	for(int i = 0;i < node->edge_count;i++){
		if(node->edge_array[i].weight + current_distance < array_based_memory[node->edge_array[i].next_node].distance_count){
			array_based_memory[node->edge_array[i].next_node].distance_count = node->edge_array[i].weight + current_distance;
			array_based_memory[node->edge_array[i].next_node].previous_node = current_node_index;
			if(opt == 1){
				min_heap_memory_push(min_heap_memory, node->edge_array[i].next_node, node->edge_array[i].weight + current_distance);
			}
			if(opt == 2){
				*memory_changed = 1;
			}
		}
	} 
}

int find_shortest_path(struct graph* graph, struct node** node, struct array_based_memory* array_based_memory,
					   struct min_heap_memory* min_heap_memory, int* current_node_index, int opt){
	int current_shortest_distance = INT_MAX/2;
	int current_shortest_distance_index = -1;
	if(opt == 0){
		for(int i = 0;i < graph->graph_size;i++){
			if(current_shortest_distance > array_based_memory[i].distance_count && !array_based_memory[i].status){
				current_shortest_distance = array_based_memory[i].distance_count;
				current_shortest_distance_index = i;
			}
		}
	}
	else if(opt == 1){
		while(min_heap_memory->size > 0){
			if(!(array_based_memory[min_heap_memory->min_heap_array[0].graph_node_index].status)){
				current_shortest_distance_index = min_heap_memory->min_heap_array[0].graph_node_index;
				current_shortest_distance = min_heap_memory_pop(min_heap_memory);
				break;
			}
			else{
				/* discarding extra value for a node that is already have the optimal distance from the root */
				min_heap_memory_pop(min_heap_memory);
			}
		}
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

void bellman_ford(struct graph* graph, struct array_based_memory* array_based_memory, int* memory_changed, int opt){
	for(int i = 0;i < graph->graph_size && memory_changed;i++){
		/* a simple optimization, array_based_memory[i].distance_count is INT_MAX/2 (it is used in place infinity)
		 * update_array_based_memory() will change nothing since (INT_MAX/2 + something > INT_MAX/2) 
		 * so we are skipping the node to stop unnecessary calculations */
		if(array_based_memory[i].distance_count != INT_MAX/2){
			update_array_based_memory(array_based_memory, NULL, &(graph->node_array[i]), array_based_memory[i].distance_count, i, opt, memory_changed);
		}
	}
}

/* opt = 0 for normal dijkstra */
/* opt = 1 for min_heap assisted dijkstra */
/* opt = 2 for bellman ford */
struct results algorithms(struct graph* graph, int destination_node_index, int opt){
	struct results results = {0};
	struct timespec *start, *end;
	start = calloc(1, sizeof(struct timespec));
	end = calloc(1, sizeof(struct timespec));
	struct node* current_node = &(graph->node_array[0]);
	struct array_based_memory* array_based_memory = 
		(struct array_based_memory*)malloc(sizeof(struct array_based_memory)*(graph->graph_size));
	struct min_heap_memory* min_heap_memory = calloc(1, sizeof(struct min_heap_memory)); /* opt = 1, min_heap supported dijkstra */
	int* memory_changed = calloc(1, sizeof(int)); /* opt = 2, bellman_ford */
	*memory_changed = 1;

	for(int i = 0;i < graph->graph_size;i++){
		array_based_memory[i].previous_node = -1;
		array_based_memory[i].distance_count = INT_MAX/2;
		array_based_memory[i].status = 0;
	}
    /* a fix for an edge case */
	array_based_memory[0].distance_count = 0; 
	array_based_memory[0].status = 1;
	
	int current_distance = 0;
	int ret = 0;
	int* current_node_index = (int*)malloc(sizeof(int));
	*current_node_index = 0;

	/* entry point for both normal dijkstra and min-heap supported dijkstra */
	if(opt == 0 || opt == 1){
		clock_gettime(CLOCK_MONOTONIC, start);
		while(!(ret = check_dijkstra_end_condition(destination_node_index, *current_node_index))){
			update_array_based_memory(array_based_memory, min_heap_memory, current_node, current_distance, *current_node_index, opt, NULL);
			current_distance = find_shortest_path(graph, &current_node, array_based_memory, min_heap_memory, current_node_index, opt);
		}
		clock_gettime(CLOCK_MONOTONIC, end);
	}

	/* entry point for bellman_ford */
	if(opt == 2){
		int iteration = 0;
		clock_gettime(CLOCK_MONOTONIC, start);
		do{
			*memory_changed = 0;
			bellman_ford(graph, array_based_memory, memory_changed, opt);
			iteration++;
		}while(*memory_changed && iteration < graph->graph_size-1);

		if(*memory_changed){
			*memory_changed = 0;
			bellman_ford(graph, array_based_memory, memory_changed, opt);
			if(*memory_changed){
				ret = 3; /* Negative cycle has found */
			}
		}
		clock_gettime(CLOCK_MONOTONIC, end);
	}

	int** shortest_path = calloc(1, sizeof(int*)); 
	*shortest_path = calloc(1, sizeof(int));
	reconstruct_shortest_path(array_based_memory, destination_node_index, shortest_path);
	results.shortest_path = shortest_path;
	results.shortest_distance = array_based_memory[destination_node_index].distance_count;
	results.time_cost_n = (end->tv_sec - start->tv_sec)*1000000000LL + (end->tv_nsec - start->tv_nsec);

	free(array_based_memory);
	free(min_heap_memory->min_heap_array);
	free(min_heap_memory);
	free(memory_changed);
	free(current_node_index);

	return results;
}
