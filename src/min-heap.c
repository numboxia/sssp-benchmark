#include <stdlib.h>
#include "../include/min-heap.h"
#include "../include/algorithms.h"

void reheap_up(struct min_heap_memory* min_heap_memory){
	struct min_heap_node temp_node;
	for(int i = min_heap_memory->size-1, j = (i%2 == 0) ? (i-2)/2 : (i-1)/2;
		i > 0;
		j = (i%2 == 0) ? (i-1)/2 : i/2)
	{ /* i = child index, j = parent index */
		if(min_heap_memory->min_heap_array[i].distance_count < min_heap_memory->min_heap_array[j].distance_count){
			temp_node = min_heap_memory->min_heap_array[i];
			min_heap_memory->min_heap_array[i] = min_heap_memory->min_heap_array[j];
			min_heap_memory->min_heap_array[j] = temp_node;
		}
		else {
			break;
		}
		i = j;
	}
}

void reheap_down(struct min_heap_memory* min_heap_memory){
	min_heap_memory->min_heap_array[0] = min_heap_memory->min_heap_array[min_heap_memory->size-1];
	min_heap_memory->min_heap_array = realloc(min_heap_memory->min_heap_array, sizeof(struct min_heap_node)*(--min_heap_memory->size));
	if(min_heap_memory->size == 0){
		return;
	}
	struct min_heap_node temp_node;
	for(int i = 0, target_node_index = 0; 2*i+1 < min_heap_memory->size;i = target_node_index){ /* i = parent index, target_node_index = child index */
		if(2*i+2 == min_heap_memory->size){
			target_node_index = 2*i+1;
		}
		else {
			target_node_index = 
				(min_heap_memory->min_heap_array[2*i+1].distance_count < min_heap_memory->min_heap_array[2*i+2].distance_count) ? 
				2*i+1 : 2*i+2;
		}
		if(min_heap_memory->min_heap_array[i].distance_count > min_heap_memory->min_heap_array[target_node_index].distance_count)
		{
			temp_node = min_heap_memory->min_heap_array[target_node_index];
			min_heap_memory->min_heap_array[target_node_index] = min_heap_memory->min_heap_array[i];
			min_heap_memory->min_heap_array[i] = temp_node;
		}
		else {
			break;
		}
	}
}

int min_heap_memory_pop(struct min_heap_memory* min_heap_memory){
	int ret = min_heap_memory->min_heap_array[0].distance_count;

	reheap_down(min_heap_memory);

	return ret;
}

void min_heap_memory_push(struct min_heap_memory* min_heap_memory, int node_index, int distance_count){
	min_heap_memory->min_heap_array = realloc(min_heap_memory->min_heap_array, sizeof(struct min_heap_node)*(++min_heap_memory->size));
	min_heap_memory->min_heap_array[min_heap_memory->size-1].graph_node_index = node_index;
	min_heap_memory->min_heap_array[min_heap_memory->size-1].distance_count = distance_count;

	reheap_up(min_heap_memory);
}
