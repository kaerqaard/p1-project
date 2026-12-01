#include <stdio.h>
#include <stdlib.h>
#include "network.h"

void social_isolation (int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes], node_s nodes[amount_of_nodes], char user_isolation_decision) {
    double percent_of_nodes_to_be_isolated;

    switch (user_isolation_decision) {
        case 'y':
            for (int i = 0; i < amount_of_nodes; i++) {
                for (int j = i + 1; j < amount_of_nodes; j++) {
                    if (nodes[i].age_group == young) {
                        percent_of_nodes_to_be_isolated = (rand() % 100) < 90;
                        if (percent_of_nodes_to_be_isolated == connections[i][j]) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                        }
                    }
                }
            }
            break;
        case 'a':
            for (int i = 0; i < amount_of_nodes; i++) {
                for (int j = i + 1; j < amount_of_nodes; j++) {
                    if (nodes[i].age_group == adult) {
                        percent_of_nodes_to_be_isolated = (rand() % 100) < 90;
                        if (percent_of_nodes_to_be_isolated == connections[i][j]) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                        }
                    }
                }
            }
            break;
        case 'e':
            for (int i = 0; i < amount_of_nodes; i++) {
                for (int j = i + 1; j < amount_of_nodes; j++) {
                    if (nodes[i].age_group == elder) {
                        percent_of_nodes_to_be_isolated = (rand() % 100) < 90;
                        if (percent_of_nodes_to_be_isolated == connections[i][j]) {
                            connections[i][j] = 0;
                            connections[j][i] = 0;
                        }
                    }
                }
            }
            break;
        default:
            printf("Fejl i social_isolation switch.");
            exit(EXIT_FAILURE);
    }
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
    }
}