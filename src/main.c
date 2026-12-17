#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#include "parameters.h"
#include "interface.h"
#include "sir_test.h"
#include "network.h"
#include "simulation.h"
#include "sir_graph.h"

population_amount_s amount_s;

int main(void) {

    double avg_peak_infected;
    double avg_total_infected;
    double avg_mortality;

    int amount_of_simulations_to_run = 100;

    for (int i = 0; i < 9; i++) {
        avg_peak_infected = 0.0;
        avg_total_infected = 0.0;
        avg_mortality = 0.0;

        int amount_of_nodes = 1000;
        int periods = 365;
        int start_infected_nodes = 5;
        double rzero = 3.9;


        // Generate a starting seed.
        unsigned int base_seed = (unsigned int)time(NULL);

        node_s nodes[amount_of_nodes];

        int connections[amount_of_nodes][amount_of_nodes];

        user_parameter_input(amount_of_nodes, connections, nodes);

        iteration_status_s iteration_periods[periods + 1];

        // Run the simulation multiple times.
        for (int j = 0; j < amount_of_simulations_to_run; j++) {

            // Generate a unique seed for each simulation.
            unsigned int seed = base_seed + j;
            srand(seed);

            // Reset the population statistics.
            amount_s = (population_amount_s){0};

            // Reset the statistics for all periods.
            memset(iteration_periods, 0, sizeof(iteration_periods));

            // Create a new network.
            create_network(amount_of_nodes, start_infected_nodes,
                           nodes, connections);

            // Count the initial population status.
            count_SIR(amount_of_nodes, nodes, iteration_periods, 0);

            // Calculate initial infected connections.
            update_infected_connections(amount_of_nodes, nodes, connections);

            int current_period;

            for (current_period = 1; current_period <= periods; current_period++) {

                if (iteration_periods[current_period - 1].infected_nodes == 0) {
                    break;
                }

                calculate_rates(amount_of_nodes, nodes, rzero, &amount_s);

                update_infected_connections(amount_of_nodes, nodes, connections);

                count_SIR(amount_of_nodes, nodes, iteration_periods, current_period);
            }

            avg_peak_infected += iteration_periods[current_period - 1].peak_infection;
            avg_total_infected += amount_of_nodes - iteration_periods[current_period - 1].susceptible_nodes;
            avg_mortality += iteration_periods[current_period - 1].dead_nodes;

            // printf("Simulation: %d / %d\n", j + 1, amount_of_simulations_to_run);
            // printf("Seed: %u\n", seed);
            // printf("Final period: %d\n", current_period - 1);
            // printf("Peak infected: %d\n", iteration_periods[current_period - 1].peak_infection);

            // print_period(&iteration_periods[current_period - 1]);
        }
        printf("FINAL AVERAGE:\n");
        printf("Average peak infected: %lf\n", avg_peak_infected / (amount_of_simulations_to_run));
        printf("Average total infected: %lf\n", avg_total_infected / (amount_of_simulations_to_run));
        printf("Average mortality: %lf\n", avg_mortality / (amount_of_simulations_to_run));
    }

    return 0;
}