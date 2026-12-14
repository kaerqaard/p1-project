//
// Created by EliasRazer on 16-11-2026.
//

#ifndef P1_PROJECT_NETWORK_H
#define P1_PROJECT_NETWORK_H

#define ELDER_TARGET 5.5
#define ADULT_TARGET 12.0
#define YOUNG_TARGET 15.0
#define CHANCE(p) (((double)rand() / ((double)RAND_MAX + 1.0)) < (p))

typedef enum {
    S = 0,
    I = 1,
    R = 2,
    D = 3
} SIR_e;

typedef enum {
    not_vaccinated = 0,
    is_vaccinated = 1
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
    int time_recovered;
    SIR_e status;
    vaccinated_e vaccinated;
    int infected_connections;
    age_e age_group;
} node_s;

typedef struct {
    int amount_of_young_people;
    int amount_of_adult_people;
    int amount_of_elderly_people;
    int amount_of_young_deaths;
    int amount_of_adult_deaths;
    int amount_of_elder_deaths;
} population_amount_s;

typedef struct {
    int amount_of_elder_connections;
    int amount_of_young_connections;
    int amount_of_adult_connections;
} connectionsnumber_s;

void create_network(int amount_of_nodes, int infected_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]);
void add_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes], population_amount_s population);
void update_infected_connections(int amount_of_nodes, node_s nodes[amount_of_nodes], int connections[amount_of_nodes][amount_of_nodes]);

#endif //P1_PROJECT_NETWORK_H