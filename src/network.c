#include <stdio.h>
#include <time.h>
#include <math.h>
#include <iso646.h>

#include "network.h"
#include "simulation.h"
#include "stdlib.h"

void create_network(int amount_of_nodes, int infected_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    // Loop that gives each element in the struct, values.
    for (int i = 0; i < amount_of_nodes; i++) {
        nodes[i].status = S;
        nodes[i].infected_connections = 0;
        nodes[i].vaccinated = not_vaccinated;
        nodes[i].time_infected = 0;
    }

    // Special case for infected nodes, as it needs to be generated randomly.
    for (int i = 0; i < infected_nodes;) {
        int node_choose = rand() % amount_of_nodes;

        if (nodes[node_choose].status == S) {
            nodes[node_choose].status = I;
            i++;
        }
    }

    // Makes a 2d connection array, where every node is not connected.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = 0; j < amount_of_nodes; j++) {
            connections[i][j] = not_connected;
        }
    }

    // Makes the population where there is a 21.10% chance of nodes being young, and 50.96% chance of nodes being adult.
    population_amount_s population = {0};

    double chance;

    for (int i = 0; i < amount_of_nodes; i++) {
        // chance = rand() % 100;
        chance = (double)rand() / (RAND_MAX + 1.0) * 100;

        if (chance < 21.10) { // The young group's distribution
            nodes[i].age_group = young;
            population.amount_of_young_people++;
        }
        else if (chance < (50.96 + 21.10)) { // The adult group's distribution
            nodes[i].age_group = adult;
            population.amount_of_adult_people++;
        }
        else { // The elder group's distribution (which is the rest (27,94%))
            nodes[i].age_group = elder;
            population.amount_of_elderly_people++;
        }
    }

    //printf("Amount of young people in the network: %d\n", population.amount_of_young_people);
    //printf("Amount of adult people in the network: %d\n", population.amount_of_adult_people);
    //printf("Amount of elderly people in the network: %d\n\n", population.amount_of_elderly_people);

    add_connections(amount_of_nodes, nodes, connections, population);
}

void add_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes], population_amount_s population) {
    int temp;

    int amount_of_elder_connections = 0;
    int amount_of_adult_connections = 0;
    int amount_of_young_connections = 0;

    // S = sum of all nodes' targets. Dividing by S makes the averages independent of the number of nodes
    double S = ELDER_TARGET * population.amount_of_elderly_people + ADULT_TARGET * population.amount_of_adult_people + YOUNG_TARGET * population.amount_of_young_people;

    // chance between two groups = (target of group A * target of group B) / S, capped at 1 for tiny populations
    double elder_chance = fmin(1.0, ELDER_TARGET * ELDER_TARGET / S);
    double young_chance = fmin(1.0, YOUNG_TARGET * YOUNG_TARGET / S);
    double adult_chance = fmin(1.0, ADULT_TARGET * ADULT_TARGET / S);
    double elder_young_chance = fmin(1.0, ELDER_TARGET * YOUNG_TARGET / S);
    double adult_young_chance = fmin(1.0, ADULT_TARGET * YOUNG_TARGET / S);
    double adult_elder_chance = fmin(1.0, ADULT_TARGET * ELDER_TARGET / S);

    // creates a 2d array, that makes a random connection to other nodes
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            if ((nodes[i].age_group == elder && nodes[j].age_group == young) || (nodes[j].age_group == elder && nodes[i].age_group == young)) {
                temp = CHANCE(elder_young_chance); // uses 0.0-1.0 chance instead of rand() % 100
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) {
                    amount_of_elder_connections++;
                    amount_of_young_connections++;
                }
            }
            else if ((nodes[i].age_group == young && nodes[j].age_group == adult) || (nodes[j].age_group == young && nodes[i].age_group == adult)) {
                temp = CHANCE(adult_young_chance);
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) {
                    amount_of_young_connections++;
                    amount_of_adult_connections++;
                }
            }
            else if ((nodes[i].age_group == elder && nodes[j].age_group == adult) || (nodes[j].age_group == elder && nodes[i].age_group == adult)) {
                temp = CHANCE(adult_elder_chance);
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) {
                    amount_of_adult_connections++;
                    amount_of_elder_connections++;
                }
            }
            else if (nodes[i].age_group == young && nodes[j].age_group == young) {
                temp = CHANCE(young_chance);
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) amount_of_young_connections += 2; // += 2 because both young nodes get a connection
            }
            else if (nodes[i].age_group == adult && nodes[j].age_group == adult) {
                temp = CHANCE(adult_chance);
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) amount_of_adult_connections += 2; // += 2 (both adults)
            }
            else if (nodes[i].age_group == elder && nodes[j].age_group == elder) {
                temp = CHANCE(elder_chance);
                connections[i][j] = temp;
                connections[j][i] = temp;
                if (temp == 1) amount_of_elder_connections += 2; // += 2 (both elders)
            }
        }
    }

    // print the average per person instead of the raw total
    //printf("Elder average connections: %.2f\n", (double)amount_of_elder_connections /* population.amount_of_elderly_people*/);
    //printf("Young average connections: %.2f\n", (double)amount_of_young_connections /* population.amount_of_young_people*/);
    //printf("Adult average connections: %.2f\n\n", (double)amount_of_adult_connections /* population.amount_of_adult_people*/);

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
                int i_is_infectious = nodes[i].status == I && nodes[i].time_infected >= days_before_infectious;

                // Check whether node j can transmit the infection.
                int j_is_infectious = nodes[j].status == I && nodes[j].time_infected >= days_before_infectious;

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