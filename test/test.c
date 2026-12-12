#include "mtest.h"
#include "network.h"
#include "simulation.h"

    int periods, amount_of_nodes, start_infected_nodes;
TEST_CASE(test_case, {
/* Arrange */
node_s nodes = ;

/* Act */
    create_network(amount_of_nodes, start_infected_nodes, nodes, connections);
    /* Assert */
CHECK_EQ_INT();
    })
MAIN_RUN_TESTS(test_case)