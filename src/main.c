#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#include "parameters.h"
#include "interface.h"
#include "sir_test.h"
#include "network.h"
#include "simulation.h"
#include "sir_graph.h"

population_amount_s amount_s;

int main(void) {
    // Initialize the variables the user needs to enter from the start.
    int periods, amount_of_nodes, start_infected_nodes;
    double rzero;

    amount_of_nodes = 1000;
    periods = 100;
    start_infected_nodes = 1;
    rzero = 3.9;

    iteration_status_s iteration_periods[1001];

    int current_period = run_simulation(
        periods,
        amount_of_nodes,
        start_infected_nodes,
        rzero,
        67,  // seed
        false, // young vaccinated
        false, // adult vaccinated
        false, // elder vaccinated

        false, // young isolation
        false, // adult isolation
        false, // elder vaccinated

        iteration_periods,
        &amount_s);

    raylib_graph_sir(current_period, amount_of_nodes, iteration_periods, &amount_s);

    return 0;
}

/*
  // Calls the user input function, that allows for user input.
  user_input_start_variables(&periods, &amount_of_nodes, &start_infected_nodes, &rzero);

  // Node array for the different nodes in the network.
   node_s nodes[amount_of_nodes];

  // Connection array between the nodes.
  int connections[amount_of_nodes][amount_of_nodes];

  // Current period.
  int current_period = 0;

  // Struct array, that keeps track of the SIR in the given period.
  iteration_status_s iteration_periods[periods + 1];
  iteration_periods->peak_infection = 0;

  // Creates the first network and prints everything to the terminal (base case)
  create_network(amount_of_nodes, start_infected_nodes, nodes, connections);
  printf("Base case:\n");
  count_SIR(amount_of_nodes, nodes, iteration_periods, current_period);
  print_period(&iteration_periods[current_period]);
  // connections_matrix_print(amount_of_nodes, connections);
  node_status_array_print(amount_of_nodes, nodes);

  // The user's optional parameter inputs (vaccination and isolation).
  user_parameter_input(amount_of_nodes, connections, nodes);
  // connections_matrix_print(amount_of_nodes, connections);
*/