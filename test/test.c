#include "mtest.h"
#include "network.h"
#include "simulation.h"

TEST_CASE(count_sir_status, {
/* Arrange */
    node_s nodes[4] = {{.status = S}, {.status = I},{.status = I},{.status = D}};
    iteration_status_s period[1];

/* Act */
    count_SIR(4, nodes, period, 0);

/* Assert */
    CHECK_EQ_INT(1, period[0].susceptible_nodes);
    CHECK_EQ_INT(2, period[0].infected_nodes);
    CHECK_EQ_INT(0, period[0].recovered_nodes);
    CHECK_EQ_INT(1, period[0].dead_nodes);
    })

TEST_CASE(count_vaccinated,{
    /* Arrange */
        node_s nodes[4] = {{.vaccinated = is_vaccinated}, {.vaccinated = is_vaccinated},
{.vaccinated = not_vaccinated},{.vaccinated = not_vaccinated}};

    /* Act */

    /* Assert */
    CHECK_EQ_INT(2, nodes[1].)

})

MAIN_RUN_TESTS(count_sir_status)