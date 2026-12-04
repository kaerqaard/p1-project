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

    // Initialize the variables the user needs to enter from the start.
    int periods, amount_of_nodes, start_infected_nodes;
    double rzero;

    // Calls the user input function, that allows for user input.
    user_input_start_variables(&periods, &amount_of_nodes, &start_infected_nodes, &rzero);

    // Node array for the different nodes in the network.
    node_s nodes[amount_of_nodes];

    // Connection array between the nodes.
    int connections[amount_of_nodes][amount_of_nodes];

    // Current period.
    int current_period = 0;

    // Struct array, that keeps track of the SIR in the given period.
    iteration_status_s iteration_periods[periods + 1];
    iteration_periods[0].peak_infection = 0;

    // Creates the first network and prints everything to the terminal (base case)
    create_network(amount_of_nodes, start_infected_nodes, nodes, connections);
    printf("Base case:\n");
    count_SIR(amount_of_nodes, nodes, iteration_periods, current_period);
    print_period(&iteration_periods[current_period]);
    // connections_matrix_print(amount_of_nodes, connections);
    node_status_array_print(amount_of_nodes, nodes);

    // The user's optional parameter inputs (vaccination and isolation).
    user_parameter_input(amount_of_nodes, connections, nodes);
    // connections_matrix_print(amount_of_nodes, connections);

    for (current_period = 1; current_period <= periods; current_period++) {
        // Check whether the previous period had any infected nodes.
        if (iteration_periods[current_period - 1].infected_nodes == 0) break;

        // First calculates the rates for the given period.
        calculate_rates(amount_of_nodes, nodes, rzero);

        // Then updates the network's connections.
        update_infected_connections(amount_of_nodes, nodes, connections);

        // Rest of the functions are for printing the numbers, and counting the amount of people's status.
        printf("Period %d:\n", current_period);
        count_SIR(amount_of_nodes, nodes, iteration_periods, current_period);
        print_period(&iteration_periods[current_period]);
    }

    //raylib_graph_sir(periods, amount_of_nodes, iteration_periods);

    return 0;
}