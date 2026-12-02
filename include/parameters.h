#ifndef P1_PROJECT_SIR_H
#define P1_PROJECT_SIR_H
#include "network.h"

#define amount_of_groups 3

void social_isolation(int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes], node_s nodes[amount_of_nodes], char user_isolation_decision);
void vaccination(int amount_of_nodes, node_s nodes[amount_of_nodes], char user_vaccination_decision);

#endif //P1_PROJECT_SIR_H