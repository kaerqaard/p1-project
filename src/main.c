#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#include "parameters.h"
#include "interface.h"
#include "sir_test.h"
#include "network.h"
#include "simulation.h"
#include "sir_graph.h"

population_amount_s amount_s;

int main(void) {
    for (int i = 0; i < 9; i++) {
        srand(time(NULL));

        // Initialize the variables the user needs to enter from the start.
        int periods, amount_of_nodes, start_infected_nodes;
        double rzero;
        int amount_of_simulations_to_run = 5;

        amount_of_nodes = 1000;
        periods = 365;
        start_infected_nodes = 5;
        rzero = 3.9;

        user_input_start_variables(&periods, &amount_of_nodes, &start_infected_nodes, &rzero);

        // Node array for the different nodes in the network.
        node_s nodes[amount_of_nodes];

        // Connection array between the nodes.
        int connections[amount_of_nodes][amount_of_nodes];

        // Current period.
        int current_period;

        user_parameter_input(amount_of_nodes, connections, nodes);

        iteration_status_s iteration_periods[periods + 1] = {0};

        for (int j = 0; j < amount_of_simulations_to_run; j++) {
            create_network(amount_of_nodes, start_infected_nodes, nodes, connections);
            amount_s = (population_amount_s){0};

            for (current_period = 1; current_period <= periods; current_period++) {
                // Check whether the previous period had any infected nodes.
                if (iteration_periods[current_period - 1].infected_nodes == 0) break;

                // First calculates the rates for the given period.
                calculate_rates(amount_of_nodes, nodes, rzero, &amount_s);

                // Then updates the network's connections.
                update_infected_connections(amount_of_nodes, nodes, connections);

                // Rest of the functions are for printing the numbers, and counting the amount of people's status.
                count_SIR(amount_of_nodes, nodes, iteration_periods, current_period);
            }
            printf("Antal simulationer kørt: %d\n", j + 1);
            print_period(&iteration_periods[current_period]);
        }
    }

    return 0;
}