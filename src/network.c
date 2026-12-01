#include <stdio.h>
#include <time.h>

#include "network.h"
#include "stdlib.h"

void create_network(int amount_of_nodes, int infected_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    // Loop that gives each element in the struct, values.
    for (int i = 0; i < amount_of_nodes; i++) {
        nodes[i].status = S;
        nodes[i].infected_connections = 0;
    }

    // Special case for infected nodes, as it needs to be generated randomly.
    for (int i = 0; i < infected_nodes; i++) {
        nodes[(rand() % (amount_of_nodes))].status = I;
    }

    // Makes a 2d connection array, where every node is not connected.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = 0; j < amount_of_nodes; j++) {
            connections[i][j] = not_connected;
        }
    }

    // Makes the elderly population where there is a 80% chance of nodes being young, and 20% chance of nodes being elderly.
    int amount_of_young_people = 0;
    int amount_of_elderly_people = 0;
    int amount_of_adult_people = 0;

    for (int i = 0; i < amount_of_nodes; i++) {
        double chance = rand() % 100;

        if (chance < 21.25) {
            nodes[i].age_group = young;
            amount_of_young_people++;
        }
        else if (chance < 21.25 && chance > 72.57) {
            nodes[i].age_group = adult;
            amount_of_elderly_people++;
        }
        else {
            nodes[i].age_group = elder;
            amount_of_adult_people++;
        }
    }

    printf("Amount of young people in the network: %d\n", amount_of_young_people);
    printf("Amount of adult people in the network: %d\n", amount_of_adult_people);
    printf("Amount of elderly people in the network: %d\n", amount_of_elderly_people);

    add_connections(amount_of_nodes, nodes, connections);
}

void add_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    int temp;

    // Creates a 2d array, that makes a random connection to other nodes.

    // Makes the elderly population where there is a 80% chance of nodes being young, and 20% chance of nodes being elderly.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            if (nodes[i].age_group == elder) {
                temp = (rand() % 100) < 10;
                connections[i][j] = temp;
                connections[j][i] = temp;
            }
            else if (nodes[i].age_group == young) {
                temp = (rand() % 100) < 30;
                connections[i][j] = temp;
                connections[j][i] = temp;
            }
        }
    }

    // Skal kunne tjekke om en node har en connection, for hvis den ikke har nogen connection, skal den tvinges til at have minimum 1. En node må ikke være isoleret.

    // Create a chance of nodes getting more connections on average (adds young and elderly status in the struct).

    update_infected_connections(amount_of_nodes, nodes, connections);
}

void update_infected_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    // Checks if there is a connection and if there is, is it an infection connection, and assigns that to the specific node.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            if (connections[i][j] == connected) {
                if (nodes[i].status == I && nodes[j].status == I) {
                    nodes[i].infected_connections = 0;
                    nodes[j].infected_connections = 0;
                    break;
                }
                else if (nodes[i].status == I) {
                    nodes[j].infected_connections++;
                }
                else if (nodes[j].status == I) {
                    nodes[i].infected_connections++;
                }
                else if (nodes[i].status == R) {
                    nodes[j].infected_connections--;
                }
                else if (nodes[j].status == R) {
                    nodes[i].infected_connections--;
                }
            }
        }
    }
}