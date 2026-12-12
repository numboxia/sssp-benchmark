#ifndef REPORTER_H
#define REPORTER_H

struct results{
	double time_cost_n;
	int** shortest_path;
	int shortest_distance;
};

void report_results(struct results** results, int result_array_size);

#endif
