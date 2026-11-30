#ifndef P1_PROJECT_SIMULATION_H
#define P1_PROJECT_SIMULATION_H
#include "network.h"

typedef struct {
    int susceptible_nodes;
    int infected_nodes;
    int recovered_nodes;
    int dead_nodes;
} iteration_status_s;

void calculate_rates (int amount_of_nodes, node_s nodes[amount_of_nodes], current_period);
void count_SIR(int amount_of_nodes, node_s nodes[amount_of_nodes], iteration_status_s* iteration_periods);
#endif //P1_PROJECT_SIMULATION_H

