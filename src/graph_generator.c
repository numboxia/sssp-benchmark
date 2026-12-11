#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

int check_valid_edge(struct node* node, int weight_in_question){
	for(int i = 0;i < node->edge_count-1;i++){
		if(node->edge_array[i].weight == weight_in_question){
			weight_in_question = 0;
		}
	}

	return weight_in_question;
}

void create_edge(struct node* node, int next_node){
	int new_weight = 0;

	node->edge_array = realloc(node->edge_array, sizeof(struct edge)*(++node->edge_count));
	node->edge_array[node->edge_count - 1].next_node = next_node;

	do{
		new_weight = check_valid_edge(node, rand()%10000 + 1);
	}while(!new_weight);
	node->edge_array[node->edge_count - 1].weight = new_weight;
}

void graph_generator(struct graph* graph){
	int remaining_edge_count = 0;
	if(GRAPH_DENSITY){ /* GRAPH_DENSITY = 1 means sparse graph */
		remaining_edge_count = 4*VERTEX_COUNT;
	}
	else{
		remaining_edge_count = (VERTEX_COUNT**2)/4;
	}
	graph->node_array = (struct node*)calloc(graph->graph_size, sizeof(struct node));
	
	/*Creating a backbone, meaning linking every node for the first time.*/
	for(int i = 0;i < graph->graph_size - 1;i++){
		create_edge(&(graph->node_array[i]), i+1);
		remaining_edge_count--;
	}
	
	for(struct node* current_node = &(graph->node_array[0]);remaining_edge_count > 0;remaining_edge_count--){
		create_edge(current_node, rand()%(graph->graph_size));
		current_node = &(graph->node_array[current_node->edge_array[current_node->edge_count-1].next_node]);
	}
}

