#include "simulation.h"
#include "stdlib.h"
#include "network.h"
#include <time.h>
#include <stdio.h>
/*
struct N {
    int id;
    enum status {S, I, R} status;
    int infected_connections;
};
*/

void count_SIR(node_s nodes[amount_of_nodes]);

void calculate_rates (node_s N[amount_of_nodes]) {
    double beta = 0.3;
    double gamma = 0.1;

    // srand(time(NULL)); //makes seed
    beta = beta * 100; //sets parameters to a number between 1 and 100
    gamma = gamma * 100;

    for (int i = 0; i < amount_of_nodes; i++) {
        //for (int j = i + 1; j < amount_of_nodes; j++) { // for loop to go through every element in 2d array
            if (N[i].status == S && N[i].infected_connections > 0) {
                for (int t = 0; t < N[i].infected_connections; t++) { //generates random number and compares
                    int chance = rand() % 101;                           //that to beta and changes S to I if true
                    if (chance <= beta) {
                        N[i].status = I;
                    }
                }
            } else if (N[i].status == I) { //generates random number and changes I to R if necessary
                int chance = rand() % 101;
                if (chance <= gamma) {
                    N[i].status = R;
                }
            }
        //}
    }

    count_SIR(N);
}

void count_SIR(node_s nodes[amount_of_nodes]) {
    iteration_status_s iteration_periods[period];

    iteration_periods->susceptible_nodes = 0;
    iteration_periods->infected_nodes = 0;
    iteration_periods->recovered_nodes = 0;

    for (int i = 0; i < amount_of_nodes; i++) {
            if (nodes[i].status == S) {
                iteration_periods->susceptible_nodes++;
            }
            else if (nodes[i].status == I) {
                iteration_periods->infected_nodes++;
            }
            else if (nodes[i].status == R) {
                iteration_periods->recovered_nodes++;
            }
    }

    printf("Susceptible nodes er: %d\n", iteration_periods->susceptible_nodes);
    printf("Infected nodes er: %d\n", iteration_periods->infected_nodes);
    printf("Recovered nodes er: %d\n", iteration_periods->recovered_nodes);
    printf("\n");
}