#include "interface.h"
#include "simulation.h"
#include "network.h"
#include <stdio.h>
#include <stdlib.h>

#include "parameters.h"



void print_period(iteration_status_s* iteration_periods) {
    printf("Susceptible nodes are: %d\n", iteration_periods->susceptible_nodes);
    printf("Infected nodes are: %d\n", iteration_periods->infected_nodes);
    printf("Recovered nodes are: %d\n", iteration_periods->recovered_nodes);
    printf("Dead nodes are: %d\n", iteration_periods->dead_nodes);
    printf("\n");
}

void connections_matrix_print(int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes]) {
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

void node_status_array_print(int amount_of_nodes, node_s nodes[amount_of_nodes]) {
    // Array that keeps track of each node's status.
    int node_status[amount_of_nodes];

    for (int i = 0; i < amount_of_nodes; i++) {
        node_status[i] = nodes[i].status;
        printf("Node: %d", i + 1);
        switch (nodes[i].status) {
            case S:
                printf(" is susceptible - ");
                break;
            case I:
                printf(" is infected - ");
                break;
            case R:
                printf(" is recovered - ");
                break;
            case D:
                printf(" is dead - ");
                break;
            default:
                printf("Fejl i node_status_array_print function");
                exit(EXIT_FAILURE);
        }
        switch (nodes[i].age_group) {
            case elder:
                printf("the node is elderly\n");
                break;
            case young:
                printf("the node is young\n");
                break;
            case adult:
                printf("the node is adult\n");
                break;
            default:
                printf("Fejl i node_status_array_print function");
                exit(EXIT_FAILURE);
        }
    }

    printf("\n");
}

void user_parameter_input(int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes], node_s nodes[amount_of_nodes]) {
    char user_decision_parameter = '0', user_isolation_decision = '0', user_vaccination_decision = '0';
    int amount_to_be_isolated = amount_of_groups + 1;
    int amount_to_be_vaccinated = amount_of_groups + 1;







    //__________________________________________________________________________

    /*
void user_input_start_variables(int* periods, int* amount_of_nodes, int* start_infected_nodes, double* rzero) {

    // er fjernet midlertidtig

    printf("Enter amount of periods> ");
    scanf("%d", periods);
    printf("Enter the amount of nodes to be simulated> ");
    scanf("%d", amount_of_nodes);
    printf("Enter the amount of nodes to be infected from the start> ");
    scanf("%d", start_infected_nodes);
    printf("Enter the R_0 value for the disease to be simulated> ");
    scanf("%lf", rzero);
*/











    /*
    while (amount_to_be_isolated > amount_of_groups) {
        printf("Enter the amount of groups to be isolated (0 for no one)> ");
        scanf("%d", &amount_to_be_isolated);
        if (amount_to_be_isolated > amount_of_groups) {
            printf("Cannot be over the amount of total groups.\n");
        }
    }


    if (amount_to_be_isolated > 0) {
        for (int i = 0; i < amount_to_be_isolated; i++) {
            printf("Type the people to be isolated (a = adult, y = young, e = elder)> ");
            scanf(" %c", &user_isolation_decision);
            social_isolation(amount_of_nodes, connections, nodes, user_isolation_decision);
        }
    }
    while (amount_to_be_vaccinated > amount_of_groups) {
        printf("Enter the amount of groups to be vaccinated (0 for no one)> ");
        scanf("%d", &amount_to_be_vaccinated);
        if (amount_to_be_vaccinated > amount_of_groups) {
            printf("Cannot be over the amount of total groups.\n");
        }
    }

    if (amount_to_be_vaccinated > 0) {
        for (int i = 0; i < amount_to_be_vaccinated; i++) {
            printf("Type the people to be isolated (a = adult, y = young, e = elder)> ");
            scanf(" %c", &user_vaccination_decision);
            vaccination(amount_of_nodes, nodes, user_vaccination_decision);
        }
    }
    */
}
