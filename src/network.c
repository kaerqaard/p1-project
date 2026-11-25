#include <stdio.h>
#include <time.h>

#include "network.h"
#include "stdlib.h"

void create_network(node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    int infected_nodes = 1;

    // Loop that gives each element in the struct, values.
    for (int i = 0; i < amount_of_nodes; i++) {
        nodes[i].id = i;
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

    add_connections(nodes, connections);
}

void add_connections(node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {
    int temp;

    // Creates a 2d array, that makes a random connection to other nodes.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            temp = rand() % (connected - not_connected + 1) + not_connected;
            connections[i][j] = temp;
            connections[j][i] = temp;
        }
    }
    // Skal kunne tjekke om en node har en connection, for hvis den ikke har nogen connection, skal den tvinges til at have minimum 1. En node må ikke være isoleret.

    // Create a chance of nodes getting more connections on average (adds young and elderly status in the struct).


    update_infected_connections(nodes, connections);
}

void update_infected_connections(node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]) {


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