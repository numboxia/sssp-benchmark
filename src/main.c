#include <time.h>
#include <stdlib.h>
#include "../include/algorithms.h"
#include "../include/graph.h"
#include "../include/reporter.h"

int main(){
	srand((unsigned int)time(NULL));
	int opt = 0;
	int result_array_size = (GRAPH_GENERATOR_OPTION == 2) ? 5 : 250;
	struct results **results = calloc(result_array_size, sizeof(struct results*));

	for(int i = 0;i < result_array_size && GRAPH_GENERATOR_OPTION != 2;i++){
		results[i] = calloc(3, sizeof(struct results));
		struct graph* graph = calloc(1, sizeof(struct graph));
		graph->graph_size = VERTEX_COUNT;
		graph_generator(graph);
		while(opt < 3){
			results[i][opt] = algorithms(graph, DESTINATION_NODE, opt);
			opt++;
		}
		opt = 0;

		for(int j = 0;j < graph->graph_size;j++){
			free(graph->node_array[j].edge_array);
		}
		free(graph->node_array);
		free(graph);
	}

	for(int j = 0;j < result_array_size && GRAPH_GENERATOR_OPTION == 2;j++){
		results[j] = calloc(3, sizeof(struct results));
		struct graph* graph = calloc(1, sizeof(struct graph));
		graph->graph_size = 20;
		campus_graph_generator(graph);
		while(opt < 3){
			results[j][opt] = algorithms(graph, DESTINATION_NODE, opt);
			opt++;
		}
		opt = 0;

		for(int k = 0;k < graph->graph_size;k++){
			free(graph->node_array[k].edge_array);
		}
		free(graph->node_array);
		free(graph);
	}

	report_results(results, result_array_size);
	free(results);

	return 0;
}
