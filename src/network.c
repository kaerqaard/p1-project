#include <stdio.h>
#include <time.h>

#include "network.h"

#include "simulation.h"
#include "stdlib.h"

void create_network(int amount_of_nodes, int infected_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    // Loop that gives each element in the struct, values.
    for (int i = 0; i < amount_of_nodes; i++) {
        nodes[i].status = S;
        nodes[i].infected_connections = 0;
        nodes[i].vaccinated = 0;
        nodes[i].time_infected = 0;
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

    // Makes the elderly population where there is a 21.25% chance of nodes being young, and 51.32% chance of nodes being adult.
    int amount_of_young_people = 0;
    int amount_of_elderly_people = 0;
    int amount_of_adult_people = 0;
    double chance;

    for (int i = 0; i < amount_of_nodes; i++) {
        chance = rand() % 100;

        if (chance < 21.25) {
            nodes[i].age_group = young;
            amount_of_young_people++;
        }
        else if (chance < 72.57) {
            nodes[i].age_group = adult;
            amount_of_adult_people++;
        }
        else {
            nodes[i].age_group = elder;
            amount_of_elderly_people++;
        }
    }

    printf("Amount of young people in the network: %d\n", amount_of_young_people);
    printf("Amount of adult people in the network: %d\n", amount_of_adult_people);
    printf("Amount of elderly people in the network: %d\n\n", amount_of_elderly_people);

    amount population = {
        amount_of_young_people,
        amount_of_adult_people,
        amount_of_elderly_people
    };

    add_connections(amount_of_nodes, nodes, connections, population);
}

void add_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes], amount population) {
    int temp;

    int amount_of_elder_connections = 0;
    int amount_of_adult_connections = 0;
    int amount_of_young_connections = 0;

    int elder_chance = 11;
    int young_chance = 32;
    int adult_chance = 22;

    double elder_young_chance = (elder_chance + young_chance) / 2;
    double adult_young_chance = (adult_chance + young_chance) / 2;
    double adult_elder_chance = (adult_chance + elder_chance) / 2;

    // Creates a 2d array, that makes a random connection to other nodes.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            if ((nodes[i].age_group == elder && nodes[j].age_group == young) || (nodes[j].age_group == elder && nodes[i].age_group == young)) {
                temp = (rand() % 100) < elder_young_chance;
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) {
                    amount_of_elder_connections++;
                    amount_of_young_connections++;
                }
            }
            else if ((nodes[i].age_group == young && nodes[j].age_group == adult) || (nodes[j].age_group == young && nodes[i].age_group == adult)) {
                temp = (rand() % 100) < adult_young_chance;
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) {
                    amount_of_young_connections++;
                    amount_of_adult_connections++;
                }
            }
            else if ((nodes[i].age_group == elder && nodes[j].age_group == adult) || (nodes[j].age_group == elder && nodes[i].age_group == adult)) {
                temp = (rand() % 100) < adult_elder_chance;
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) {
                    amount_of_adult_connections++;
                    amount_of_elder_connections++;
                }
            }
            else if (nodes[i].age_group == young && nodes[j].age_group == young) {
                temp = (rand() % 100) < young_chance;
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) amount_of_young_connections++;
            }
            else if (nodes[i].age_group == adult && nodes[j].age_group == adult) {
                temp = (rand() % 100) < adult_chance;
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) amount_of_adult_connections++;
            }
            else if (nodes[i].age_group == elder && nodes[j].age_group == elder) {
                temp = (rand() % 100) < elder_chance;
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) amount_of_elder_connections++;
            }
        }
    }

    printf("Elder amount of connections: %d\n", amount_of_elder_connections);
    printf("Young amount of connections: %d\n", amount_of_young_connections);
    printf("Adult amount of connections: %d\n\n", amount_of_adult_connections);

    // Skal kunne tjekke om en node har en connection, for hvis den ikke har nogen connection, skal den tvinges til at have minimum 1. En node må ikke være isoleret.

    // Create a chance of nodes getting more connections on average (adds young and elderly status in the struct).

    update_infected_connections(amount_of_nodes, nodes, connections);
}

void update_infected_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    // Step 1: Reset all infected connections.
    for (int i = 0; i < amount_of_nodes; i++) {
        nodes[i].infected_connections = 0;
    }

    // Step 2: Check every connection between two nodes.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            // Only continue if the two nodes are connected.
            if (connections[i][j] == connected) {
                // Check whether node i can transmit the infection.
                int i_is_infectious = nodes[i].status == I && nodes[i].time_infected > days_before_infectious;

                // Check whether node j can transmit the infection.
                int j_is_infectious = nodes[j].status == I && nodes[j].time_infected > days_before_infectious;

                // If i is infectious and j is susceptible,
                // increase j's infected connections.
                if (i_is_infectious && nodes[j].status == S) {
                    nodes[j].infected_connections++;
                }

                // If j is infectious and i is susceptible,
                // increase i's infected connections.
                if (j_is_infectious && nodes[i].status == S) {
                    nodes[i].infected_connections++;
                }
            }
        }
    }
}