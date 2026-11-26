//
// Created by EliasRazer on 16-11-2026.
//

#ifndef P1_PROJECT_NETWORK_H
#define P1_PROJECT_NETWORK_H

#define amount_of_nodes 40
#define period 10000

typedef enum {
    S = 0,
    I = 1,
    R = 2,
    D = 3
} SIR_e;

typedef enum {
    not_connected = 0,
    connected = 1,
} connected_e;

typedef enum {
    elder = 0,
    young = 1
} age_e;

typedef struct {
    int id;
    SIR_e status;
    int infected_connections;
    age_e age_group;
} node_s;

void create_network(node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]);
void add_connections(node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]);
void update_infected_connections(node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]);

#endif //P1_PROJECT_NETWORK_H