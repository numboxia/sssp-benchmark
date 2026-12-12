#include <stdlib.h>
#include "../include/graph.h"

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
		new_weight = check_valid_edge(node, (GRAPH_GENERATOR_OPTION == 0) ? rand()%10000 + 1 : rand()%20 - 10);
	}while(!new_weight);
	node->edge_array[node->edge_count - 1].weight = new_weight;
}

void graph_generator(struct graph* graph){
	int remaining_edge_count = 0;
	if(GRAPH_DENSITY){ /* GRAPH_DENSITY = 1 means sparse graph */
		remaining_edge_count = 4*VERTEX_COUNT;
	}
	else{
		remaining_edge_count = (VERTEX_COUNT*VERTEX_COUNT)/4;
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

void add_fixed_edge(struct node* source_node, int next_node, int weight){
	source_node->edge_array = realloc(source_node->edge_array, sizeof(struct edge)*(++source_node->edge_count));
	source_node->edge_array[source_node->edge_count - 1].next_node = next_node;
	source_node->edge_array[source_node->edge_count - 1].weight = weight;
}

void campus_graph_generator(struct graph* graph){
	/* 20 Campus Locations (0..19):
	 *  0: Ana Giris          5: Bilgisayar Muh.      10: Yemekhane           15: Saglik Merkezi
	 *  1: Nizamiye           6: Elektrik-Elektronik  11: Kafeterya           16: Teknopark
	 *  2: Rektorluk          7: Makine Muh.          12: Kultur Merkezi      17: Erkek Yurdu
	 *  3: Ogrenci Isleri     8: Merkezi Derslikler   13: Kapali Spor Salonu  18: Kiz Yurdu
	 *  4: Merkez Kutuphane   9: Laboratuvar Binasi   14: Acik Spor Sahalari  19: Dogu Kapisi
	 */
	static const int road_list[40][3] = {
		{0,  1,  90}, {0,  2, 240},
		{1,  2, 130}, {1,  3, 180},
		{2,  3, 110}, {2,  4, 210},
		{3,  4, 150}, {3,  8, 220},
		{4,  5, 140}, {4, 11, 170},
		{5,  6,  95}, {5,  9, 160},
		{6,  7, 110}, {6,  9, 120},
		{7,  8, 175}, {7, 16, 260},
		{8,  5, 130}, {8, 10, 190},
		{9, 10, 145}, {9, 16, 200},
		{10, 11,  85}, {10, 12, 165},
		{11, 12, 130}, {11, 15, 210},
		{12, 13, 195}, {12, 17, 280},
		{13, 14, 105}, {13, 15, 150},
		{14, 17, 230}, {14, 19, 310},
		{15, 18, 190}, {15,  1, 340},
		{16, 17, 240}, {16, 19, 275},
		{17, 18, 115}, {17, 19, 185},
		{18, 19, 160}, {18, 12, 220},
		{19,  0, 480}, {19, 16, 270}
	};

	graph->node_array = (struct node*)calloc(graph->graph_size, sizeof(struct node));

	const int (*road_end)[3] = road_list + 40;
	for(const int (*road_cursor)[3] = road_list; road_cursor < road_end; road_cursor++){
		add_fixed_edge(&(graph->node_array[(*road_cursor)[0]]), (*road_cursor)[1], (*road_cursor)[2]);
	}
}

