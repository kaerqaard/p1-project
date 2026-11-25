#include "interface.h"
#include "simulation.h"
#include "network.h"
#include <stdio.h>

void print_period(iteration_status_s* iteration_periods) {
    printf("Susceptible nodes er: %d\n", iteration_periods->susceptible_nodes);
    printf("Infected nodes er: %d\n", iteration_periods->infected_nodes);
    printf("Recovered nodes er: %d\n", iteration_periods->recovered_nodes);
    printf("\n");
}

void connections_matrix_print(int connections[amount_of_nodes][amount_of_nodes]) {
    printf("Connection matrix:\n");
    for (int i = 0; i < amount_of_nodes; i++) {
        printf("[");
        printf(" ");
        for (int j = 0; j < amount_of_nodes; j++) {
            printf("%d ", connections[i][j]);
        }

        printf("]");
        printf("\n");
    }
    printf("\n");
}