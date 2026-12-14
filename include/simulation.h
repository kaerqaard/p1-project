#ifndef P1_PROJECT_SIMULATION_H
#define P1_PROJECT_SIMULATION_H

#include <stdbool.h>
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

void calculate_rates(int amount_of_nodes, node_s N[amount_of_nodes], double rzero, population_amount_s *amount_s);
void count_SIR(int amount_of_nodes, node_s nodes[amount_of_nodes], iteration_status_s* iteration_periods, int current_period);

int run_simulation(
    int periods,
    int amount_of_nodes,
    int start_infected_nodes,
    double rzero,
    int seed,
    bool Young_Vaccinated,
    bool Adults_Vaccinated,
    bool Elder_Vaccinated,

    bool Young_isolation,
    bool Adults_isolation,
    bool Elder_isolation,
    iteration_status_s iteration_periods[],
    population_amount_s *amount_s);

#endif //P1_PROJECT_SIMULATION_H

