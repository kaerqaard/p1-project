//
// Created by EliasRazer on 16-11-2026.
//

#ifndef P1_PROJECT_NETWORK_H
#define P1_PROJECT_NETWORK_H

#define TARGET_ADULT_CONNECTIONS 12.0

typedef enum {
    S = 0,
    I = 1,
    R = 2,
    D = 3
} SIR_e;

typedef enum {
    is_vaccinated = 1,
    not_vaccinated = 0
} vaccinated_e;

typedef enum {
    not_connected = 0,
    connected = 1,
} connected_e;

typedef enum {
    elder = 0, // 60+
    young = 1, // 0 - 20
    adult = 2 // 20 - 60
} age_e;

typedef struct {
    int time_infected;
    SIR_e status;
    vaccinated_e vaccinated;
    int infected_connections;
    age_e age_group;
} node_s;

typedef struct {
    int amount_of_young_people;
    int amount_of_adult_people;
    int amount_of_elderly_people;
} amount;

typedef struct {
    int amount_of_elder_connections;
    int amount_of_young_connections;
    int amount_of_adult_connections;
} connectionsnumber;

void create_network(int amount_of_nodes, int infected_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]);
void add_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes], amount population);
void update_infected_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]);

#endif //P1_PROJECT_NETWORK_H