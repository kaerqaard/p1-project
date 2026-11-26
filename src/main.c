#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "interface.h"
#include "sir_test.h"
#include "network.h"
#include "simulation.h"
#include "utils.h"
#include "sir_graph.h"

int main(void) {
    // Seed for the random generated numbers.
    srand(time(NULL));

    // Node array for the different nodes in the network.
    node_s nodes[amount_of_nodes];

    // 2D connections array, with the different connections to each node.
    int connections[amount_of_nodes][amount_of_nodes];

    // Struct array, that keeps track of the SIR in the given period.
    iteration_status_s iteration_periods[period + 1];

    // Node status array at given period.
    int node_status[amount_of_nodes];

    create_network(nodes, connections);
    printf("Base case:\n");
    count_SIR(nodes, &iteration_periods[0]);
    print_period(&iteration_periods[0]);
    // connections_matrix_print(connections);
    // node_status_array_print(node_status, nodes);

    for (int i = 1; i <= period; i++) {
        // Check whether the previous period had any infected nodes.
        if (iteration_periods[i - 1].infected_nodes == 0) {
            break;
        }

        calculate_rates(nodes);
        update_infected_connections(nodes, connections);
        printf("Periode %d:\n", i);
        count_SIR(nodes, &iteration_periods[i]);
        print_period(&iteration_periods[i]);
        // node_status_array_print(node_status, nodes);
    }
    // raylib_graph_sir(iteration_periods);
    return 0;
}