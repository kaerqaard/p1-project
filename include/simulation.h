#ifndef P1_PROJECT_SIMULATION_H
#define P1_PROJECT_SIMULATION_H
#include "network.h"

#define infectious_period 9
#define recovery_period 0.14
#define days_before_infectious 5
#define time_until_node_can_recover 10

typedef struct {
    int susceptible_nodes;
    int infected_nodes;
    int recovered_nodes;
    int dead_nodes;
    int peak_infection;
} iteration_status_s;

void calculate_rates(int amount_of_nodes, node_s N[amount_of_nodes], double rzero);
void count_SIR(int amount_of_nodes, node_s nodes[amount_of_nodes], iteration_status_s* iteration_periods, int current_period);

#endif //P1_PROJECT_SIMULATION_H

