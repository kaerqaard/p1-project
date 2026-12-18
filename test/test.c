#include "mtest.h"
#include "network.h"
#include "simulation.h"
#include "parameters.h"

#define AMOUNT_OF_NODES 4

TEST_CASE(count_sir_status, {
/* Arrange */
    node_s nodes[AMOUNT_OF_NODES] = {{.status = S}, {.status = I},{.status = I},{.status = D}};
    iteration_status_s period[1];

/* Act */
    count_SIR(AMOUNT_OF_NODES, nodes, period, 0);

/* Assert */
    CHECK_EQ_INT(1, period[0].susceptible_nodes);
    CHECK_EQ_INT(2, period[0].infected_nodes);
    CHECK_EQ_INT(0, period[0].recovered_nodes);
    CHECK_EQ_INT(1, period[0].dead_nodes);
    })
TEST_CASE(young_vaccinated, {
    /* Arrange */
    node_s nodes[4] = {
{.age_group = young, .vaccinated = not_vaccinated},
{.age_group = young, .vaccinated = not_vaccinated},
{.age_group = young, .vaccinated = not_vaccinated},
{.age_group = young, .vaccinated = not_vaccinated}};

    /* Act */
    vaccination (AMOUNT_OF_NODES, nodes, 'y');

        /* Assert */
        CHECK_EQ_INT(young, nodes[0].age_group);
        CHECK_EQ_INT(is_vaccinated, nodes[0].vaccinated);

        CHECK_EQ_INT(young, nodes[1].age_group);
        CHECK_EQ_INT(is_vaccinated, nodes[1].vaccinated);

        CHECK_EQ_INT(young, nodes[2].age_group);
        CHECK_EQ_INT(is_vaccinated, nodes[2].vaccinated);

        CHECK_EQ_INT(young, nodes[3].age_group);
        CHECK_EQ_INT(is_vaccinated, nodes[3].vaccinated);
    })
TEST_CASE(adult_vaccinated,{
    /* Arrange */
node_s nodes[4] = {
  {.age_group = adult, .vaccinated = not_vaccinated},
  {.age_group = adult, .vaccinated = not_vaccinated},
  {.age_group = adult, .vaccinated = not_vaccinated},
  {.age_group = adult, .vaccinated = not_vaccinated}};

/* Act */
vaccination (AMOUNT_OF_NODES, nodes, 'a');

/* Assert */
CHECK_EQ_INT(adult, nodes[0].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[0].vaccinated);

CHECK_EQ_INT(adult, nodes[1].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[1].vaccinated);

CHECK_EQ_INT(adult, nodes[2].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[2].vaccinated);

CHECK_EQ_INT(adult, nodes[3].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[3].vaccinated);
})
TEST_CASE(elder_vaccinated,{
    /* Arrange */

node_s nodes[4] = {
  {.age_group = elder, .vaccinated = not_vaccinated},
  {.age_group = elder, .vaccinated = not_vaccinated},
  {.age_group = elder, .vaccinated = not_vaccinated},
  {.age_group = elder, .vaccinated = not_vaccinated}};

/* Act */
vaccination (AMOUNT_OF_NODES, nodes, 'e');

/* Assert */
CHECK_EQ_INT(elder, nodes[0].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[0].vaccinated);

CHECK_EQ_INT(elder, nodes[1].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[1].vaccinated);

CHECK_EQ_INT(elder, nodes[2].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[2].vaccinated);

CHECK_EQ_INT(elder, nodes[3].age_group);
CHECK_EQ_INT(is_vaccinated, nodes[3].vaccinated);
})
TEST_CASE(young_isolated,{
            /* Arrange */
            int amount_of_nodes = 3;

            node_s nodes[3] = {
                {.age_group = young},
                {.age_group = adult},
                {.age_group = adult}
            };

            int connections[3][3] = {
                {0, 1, 1},
                {1, 0, 1},
                {1, 1, 0}
            };

            srand(3);

            /* Act */
            social_isolation(amount_of_nodes, connections, nodes, 'y');

            /* Assert */
            CHECK_EQ_INT(0, connections[0][1]);
            CHECK_EQ_INT(0, connections[1][0]);

            CHECK_EQ_INT(1, connections[1][2]);
            CHECK_EQ_INT(1, connections[2][1]);
            })

MAIN_RUN_TESTS(count_sir_status,
    young_vaccinated,
    adult_vaccinated,
    elder_vaccinated,
    young_isolated
    )
