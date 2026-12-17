#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "network.h"
#include "parameters.h"
#include "simulation.h"

enum { EXPERIMENTS = 64, SIMULATIONS = 100, NODES = 1000,
       PERIODS = 365, START_INFECTED = 5};

// Read the groups once per experiment. Reject duplicate choices.
static int read_groups(const char *action, char groups[amount_of_groups]) {
    int count;
    for (;;) {
        printf("Number of groups to %s (0-3): ", action);
        fflush(stdout);
        char input;
        if (scanf(" %c", &input) != 1) return -1;
        if (input >= '0' && input <= '3') {
            count = input - '0';
            break;
        }
    }

    for (int i = 0; i < count; ) {
        printf("Group to %s (y = young, a = adult, e = elder): ", action);
        fflush(stdout);
        char group;
        if (scanf(" %c", &group) != 1) return -1;
        if (group != 'y' && group != 'a' && group != 'e') continue;

        int j = 0;
        while (j < i && groups[j] != group) j++;
        if (j == i) groups[i++] = group;
        else puts("Group already selected.");
    }
    return count;
}

int main(void) {
    const double rzero = 3.9;
    const unsigned int base_seed = (unsigned int)time(NULL);
    // Keep the large matrix off the stack. create_network resets it each run.
    static int connections[NODES][NODES];
    node_s nodes[NODES];

    for (int i = 0; i < EXPERIMENTS; i++) {
        printf("\nExperiment %d / %d\n", i + 1, EXPERIMENTS);
        char isolated[amount_of_groups], vaccinated[amount_of_groups];
        int isolation_count = read_groups("isolate", isolated);
        if (isolation_count < 0) break;
        int vaccination_count = read_groups("vaccinate", vaccinated);
        if (vaccination_count < 0) break;

        double sum_peak = 0.0, sum_infected = 0.0, sum_deaths = 0.0;

        for (int j = 0; j < SIMULATIONS; j++) {
            unsigned int seed = base_seed + i * SIMULATIONS + j;
            srand(seed);
            population_amount_s amount_s = {0};
            iteration_status_s iteration_periods[PERIODS + 1] = {0};

            create_network(NODES, START_INFECTED, nodes, connections);

            // Apply the saved choices to every newly generated network.
            for (int k = 0; k < vaccination_count; k++) {
                vaccination(NODES, nodes, vaccinated[k]);
            }
            for (int k = 0; k < isolation_count; k++) {
                social_isolation(NODES, connections, nodes, isolated[k]);
            }

            int period = 0;
            count_SIR(NODES, nodes, iteration_periods, period);
            update_infected_connections(NODES, nodes, connections);

            while (period < PERIODS && iteration_periods[period].infected_nodes > 0) {
                calculate_rates(NODES, nodes, rzero, &amount_s);
                update_infected_connections(NODES, nodes, connections);
                period++;
                count_SIR(NODES, nodes, iteration_periods, period);
            }

            const iteration_status_s result = iteration_periods[period];
            int total_infected = NODES - result.susceptible_nodes;
            sum_peak += result.peak_infection;
            sum_infected += total_infected;
            sum_deaths += result.dead_nodes;
/*
            printf("Simulation %d/%d | Seed %u | Period %d | "
                   "S %d I %d R %d D %d | Peak %d | Total infected %d\n",
                   j + 1, SIMULATIONS, seed, period,
                   result.susceptible_nodes, result.infected_nodes,
                   result.recovered_nodes, result.dead_nodes,
                   result.peak_infection, total_infected);
                   */
        }

        printf("\nExperiment %d - averages over %d simulations\n", i + 1, SIMULATIONS);
        printf("Average peak infected: %.2f\n", sum_peak / SIMULATIONS);
        printf("Average total infected: %.2f\n", sum_infected / SIMULATIONS);
        printf("Average deaths: %.2f\n", sum_deaths / SIMULATIONS);
    }
    return 0;
}