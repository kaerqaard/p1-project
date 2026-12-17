#include <stdio.h>
#include <stdlib.h>
#include "network.h"

void social_isolation (int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes], node_s nodes[amount_of_nodes], char user_isolation_decision) {
    double percent_of_nodes_to_be_isolated;
    int amount_of_young_connections = 0;
    int amount_of_adult_connections = 0;
    int amount_of_elder_connections = 0;

    switch (user_isolation_decision) {
        case 'y':
            for (int i = 0; i < amount_of_nodes; i++) {
                for (int j = i + 1; j < amount_of_nodes; j++) {
                    percent_of_nodes_to_be_isolated = (rand() % 100) < 60;
                    if ((nodes[i].age_group == young && nodes[j].age_group == young) && connections[i][j] == 1) {
                        if (percent_of_nodes_to_be_isolated == 1) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                            amount_of_young_connections += 2;
                        }
                    }
                    else if ((nodes[i].age_group == young || nodes[j].age_group == young) && connections[i][j] == 1) {
                        if (percent_of_nodes_to_be_isolated == 1) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                            amount_of_young_connections++;
                        }
                    }
                }
            }
            break;
        case 'a':
            for (int i = 0; i < amount_of_nodes; i++) {
                for (int j = i + 1; j < amount_of_nodes; j++) {
                    percent_of_nodes_to_be_isolated = (rand() % 100) < 60;
                    if ((nodes[i].age_group == adult && nodes[j].age_group == adult) && connections[i][j] == 1) {
                        if (percent_of_nodes_to_be_isolated == 1) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                            amount_of_adult_connections += 2;
                        }
                    }
                    else if ((nodes[i].age_group == adult || nodes[j].age_group == adult) && connections[i][j] == 1) {
                        if (percent_of_nodes_to_be_isolated == 1) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                            amount_of_adult_connections++;
                        }
                    }
                }
            }
            break;
        case 'e':
            for (int i = 0; i < amount_of_nodes; i++) {
                for (int j = i + 1; j < amount_of_nodes; j++) {
                    percent_of_nodes_to_be_isolated = (rand() % 100) < 60;
                    if ((nodes[i].age_group == elder && nodes[j].age_group == elder) && connections[i][j] == 1) {
                        if (percent_of_nodes_to_be_isolated == 1) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                            amount_of_elder_connections += 2;
                        }
                    }
                    else if ((nodes[i].age_group == elder || nodes[j].age_group == elder) && connections[i][j] == 1) {
                        if (percent_of_nodes_to_be_isolated == 1) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                            amount_of_elder_connections++;
                        }
                    }
                }
            }
            break;
        default:
            printf("Error in social_isolation switch.");
            exit(EXIT_FAILURE);
    }

    //printf("Amount of young connections removed after isolation: %d\n", amount_of_young_connections);
    //printf("Amount of adult connections removed after isolation: %d\n", amount_of_adult_connections);
    //printf("Amount of elder connections removed after isolation: %d\n\n", amount_of_elder_connections);

}

void vaccination (int amount_of_nodes, node_s nodes[amount_of_nodes], char user_vaccination_decision) {
    switch (user_vaccination_decision) {
        case 'y':
            for (int i = 0; i < amount_of_nodes; i++) {
                if (nodes[i].age_group == young) {
                    nodes[i].vaccinated = is_vaccinated;
                }
            }
            break;
        case 'a':
            for (int i = 0; i < amount_of_nodes; i++) {
                if (nodes[i].age_group == adult) {
                    nodes[i].vaccinated = is_vaccinated;
                }
            }
            break;
        case 'e':
            for (int i = 0; i < amount_of_nodes; i++) {
                if (nodes[i].age_group == elder) {
                    nodes[i].vaccinated = is_vaccinated;
                }
            }
            break;
        default:
            printf("Error in vaccination switch.");
            exit(EXIT_FAILURE);
    }
}