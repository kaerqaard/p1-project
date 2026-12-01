#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "parameters.h"
#include "interface.h"
#include "sir_test.h"
#include "network.h"
#include "simulation.h"
#include "utils.h"
#include "sir_graph.h"

int main(void) {
    // Seed for the random generated numbers.
    srand(time(NULL));

    // *Iteration periods (days)
    // Amount of nodes
    // The amount of infected nodes from the start
    // 2D connections array, with the different connections to each node
    // Node status array at given period.
    int periods = 365, amount_of_nodes = 100, start_infected_nodes = 1, connections[amount_of_nodes][amount_of_nodes], node_status[amount_of_nodes], current_period;
    double rzero;
    // Node array for the different nodes in the network.
    node_s nodes[amount_of_nodes];

    // Struct array, that keeps track of the SIR in the given period.
    iteration_status_s iteration_periods[periods + 1];

    // User inputs.
    char user_decision_parameter = 'n', user_isolation_decision, user_vaccination_decision;

    create_network(amount_of_nodes, start_infected_nodes, nodes, connections);
    // printf("Base case:\n");
    // count_SIR(amount_of_nodes, nodes, &iteration_periods[0]);
    // print_period(&iteration_periods[0]);
    // connections_matrix_print(amount_of_nodes, connections);
    // node_status_array_print(amount_of_nodes, node_status, nodes);

    if (user_decision_parameter == 'i') {
        social_isolation(amount_of_nodes, connections, nodes, user_isolation_decision);
    }
    else if (user_decision_parameter == 'v') {
        vaccination(amount_of_nodes, nodes, user_vaccination_decision);
    }

    for (current_period = 1; current_period <= periods; current_period++) {
        // Check whether the previous period had any infected nodes.
        if (iteration_periods[current_period - 1].infected_nodes == 0) break;
        calculate_rates(amount_of_nodes, nodes);
        update_infected_connections(amount_of_nodes, nodes, connections);
        //printf("Period %d:\n", current_period);
        count_SIR(amount_of_nodes, nodes, &iteration_periods[current_period]);
        // print_period(&iteration_periods[current_period]);
        // node_status_array_print(amount_of_nodes, node_status, nodes);
    }

    // raylib_graph_sir(periods, amount_of_nodes, iteration_periods);

    return 0;
}