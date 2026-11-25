#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sir_test.h"
#include "network.h"
#include "simulation.h"
#include "utils.h"
#include "sir_graph.h"

void raylib_graph_sir (void);

int main(void) {
    srand(time(NULL));

    node_s nodes[amount_of_nodes];
    int connections[amount_of_nodes][amount_of_nodes];

    create_network(nodes, connections);
    printf("Base case:\n");
    count_SIR(nodes);

    for (int i = 1; i <= period; i++) {
        update_infected_connections(nodes, connections);
        printf("Periode %d:\n", i);
        calculate_rates(nodes);
    }
    raylib_graph_sir();
    return 0;
}