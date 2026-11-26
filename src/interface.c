#include "interface.h"
#include "simulation.h"
#include "network.h"
#include <stdio.h>
#include <stdlib.h>

void print_period(iteration_status_s* iteration_periods) {
    printf("Susceptible nodes er: %d\n", iteration_periods->susceptible_nodes);
    printf("Infected nodes er: %d\n", iteration_periods->infected_nodes);
    printf("Recovered nodes er: %d\n", iteration_periods->recovered_nodes);
    printf("Doede nodes er: %d\n", iteration_periods->dead_nodes);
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

void node_status_array_print(int node_status[amount_of_nodes], node_s nodes[amount_of_nodes]) {
    for (int i = 0; i < amount_of_nodes; i++) {
        node_status[i] = nodes[i].status;
        printf("Node: %d", i + 1);
        switch (nodes[i].status) {
            case S:
                printf(" har status susceptible - ");
                break;
            case I:
                printf(" har status infected - ");
                break;
            case R:
                printf(" har status recovered - ");
                break;
            case D:
                printf(" har status doed - ");
                break;
            default:
                printf("Fejl i node_status_array_print function");
                exit(EXIT_FAILURE);
        }
        switch (nodes[i].age_group) {
            case elder:
                printf("noden er gammel\n");
                break;
            case young:
                printf("noden er ung\n");
                break;
            default:
                printf("Fejl i node_status_array_print function");
                exit(EXIT_FAILURE);
        }
    }

    printf("\n");
}