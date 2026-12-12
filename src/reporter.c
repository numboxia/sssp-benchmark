#include <stdio.h>
#include "../include/reporter.h"

void report_results(struct results** results, int result_array_size){
	double n_dijkstra_ttc = 0, mh_dijkstra_ttc = 0, bf_ttc = 0;

	printf("%-8s| %-32s | %-32s | %-32s\n",
	       "Graph", "Normal Dijkstra", "Min-Heap Dijkstra", "Bellman-Ford");
	printf("--------+----------------------------------+----------------------------------+----------------------------------\n");

	for(int i = 0; i < result_array_size; i++){
		n_dijkstra_ttc += results[i][0].time_cost_n;
		mh_dijkstra_ttc += results[i][1].time_cost_n;
		bf_ttc += results[i][2].time_cost_n;

		long long g_n_ms = (long long)results[i][0].time_cost_n / 1000000;
		long long g_n_ns = (long long)results[i][0].time_cost_n % 1000000;

		long long g_mh_ms = (long long)results[i][1].time_cost_n / 1000000;
		long long g_mh_ns = (long long)results[i][1].time_cost_n % 1000000;

		long long g_bf_ms = (long long)results[i][2].time_cost_n / 1000000;
		long long g_bf_ns = (long long)results[i][2].time_cost_n % 1000000;

		printf("Graph %2d| %4lld ms %6lld ns (dist: %6d) | %4lld ms %6lld ns (dist: %6d) | %4lld ms %6lld ns (dist: %6d)\n",
		       i + 1,
		       g_n_ms, g_n_ns, results[i][0].shortest_distance,
		       g_mh_ms, g_mh_ns, results[i][1].shortest_distance,
		       g_bf_ms, g_bf_ns, results[i][2].shortest_distance);
	}

	n_dijkstra_ttc /= result_array_size;
	mh_dijkstra_ttc /= result_array_size;
	bf_ttc /= result_array_size;

	long long n_dijkstra_ms = (long long)n_dijkstra_ttc / 1000000;
	long long n_dijkstra_ns = (long long)n_dijkstra_ttc % 1000000;

	long long mh_dijkstra_ms = (long long)mh_dijkstra_ttc / 1000000;
	long long mh_dijkstra_ns = (long long)mh_dijkstra_ttc % 1000000;

	long long bf_ms = (long long)bf_ttc / 1000000;
	long long bf_ns = (long long)bf_ttc % 1000000;

	printf("\nAlgorithm          | Avg Time\n");
	printf("-------------------+----------------------\n");
	printf("Normal Dijkstra    | %4lld ms %6lld ns\n", n_dijkstra_ms, n_dijkstra_ns);
	printf("Min-Heap Dijkstra  | %4lld ms %6lld ns\n", mh_dijkstra_ms, mh_dijkstra_ns);
	printf("Bellman-Ford       | %4lld ms %6lld ns\n", bf_ms, bf_ns);
}
