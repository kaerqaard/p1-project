#include "simulation.h"

void print_period(iteration_status_s* iteration_periods);
void connections_matrix_print(int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes]);
void node_status_array_print(int amount_of_nodes, node_s nodes[amount_of_nodes]);
void user_parameter_input(int amount_of_nodes, int connections[amount_of_nodes][amount_of_nodes], node_s nodes[amount_of_nodes]);
void user_input_start_variables(int* periods, int* amount_of_nodes, int* start_infected_nodes, double* rzero);