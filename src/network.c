#include "network.h"
#include "stdlib.h"

typedef enum {
    S = 0,
    I = 1,
    R = 2
} SIR_e;

typedef enum {
    not_connected = 0,
    connected = 1
} connected_e;

typedef struct {
    int id;
    SIR_e status;
    int infected_connections;
} node_s;

void add_connections(node_s nodes, int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes]);

void create_network() {
    int amount_of_nodes = 5;
    int infected_nodes = 1;
    int connections[amount_of_nodes][amount_of_nodes];

    node_s nodes[amount_of_nodes];

    // Loop that gives each element in the struct, values.
    for (int i = 0; i < amount_of_nodes; i++) {
        nodes[i].id = i;
        nodes[i].status = S;
        nodes[i].infected_connections = 0;
    }

    // Special case for infected nodes, as it needs to be generated randomly.
    for (int i = 0; i < infected_nodes; i++) {
        nodes[(rand() % (amount_of_nodes - 0 + 1)) + 0].status = I;
    }

    // Makes an 2d connection array, where every node is not connected.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = 0; j < amount_of_nodes; j++) {
            connections [i][j] = not_connected;
        }
    }

    add_connections(*nodes, amount_of_nodes, connections);
}

void add_connections(node_s nodes, int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes]) {
    int temp;

    // Creates a 2d array, that makes a random connection to other nodes.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            temp = rand() % (connected - not_connected + 1) + not_connected;
            connections[i][j] = temp;
            connections[j][i] = temp;
        }
    }

    // Checks if there is a connection and if there is, is it an infection connection, and assigns that to the specific node.
    for (int i = 0; i < amount_of_nodes; i++) {
        for (int j = i + 1; j < amount_of_nodes; j++) {
            
        }
    }

}