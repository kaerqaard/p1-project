#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#include "simulation.h"
#include "interface.h"
#include "network.h"
#include "parameters.h"

double daily_death(double P, double n) {
    return 1 - pow((1 - P),(1 / n));
}

void calculate_rates(int amount_of_nodes, node_s N[amount_of_nodes], double rzero, population_amount_s *amount_s) {

    // calculate beta using our rzero times our gamma
    double gamma = recovery_period;
    double beta = rzero * gamma;

    beta *= 100;
    gamma *= 100;

    // spread beta over the infectious period
    beta /= infectious_period;

    double vac_beta = beta / 10;

    // for loop for assigning each node a new status, based on statistic probability and parameters
    for (int i = 0; i < amount_of_nodes; i++) {
        if (N[i].status == S && N[i].infected_connections > 0) {
            for (int t = 0; t < N[i].infected_connections; t++) {
                double chance = (double)rand() / (RAND_MAX + 1.0) * 100; // assigns the double chance a number between 0 to 100

                // gives a chance based on the parameters
                if (N[i].vaccinated == is_vaccinated && chance < vac_beta) {
                    N[i].status = I;
                    N[i].time_infected = 0;
                    break;
                }
                else if (N[i].vaccinated == not_vaccinated && chance < beta) {
                    N[i].status = I;
                    N[i].time_infected = 0;
                    break;
                }
            }
        }
        else if (N[i].status == I) { // generates random number and changes I to R if possible for parameters and time infected

            N[i].time_infected++; // begins the count of the nodes time being infected

            if (N[i].age_group == elder) {
                double chance = (double)rand() / RAND_MAX;
                double elder_death = daily_death(0.038, infectious_period + days_before_infectious);
                if (chance < elder_death) {
                    N[i].status = D;
                    amount_s->amount_of_elder_deaths++;
                    continue;
                }
            }
            else if (N[i].age_group == adult) {
                double chance = (double)rand() / RAND_MAX;
                double adult_death = daily_death(0.0008, infectious_period + days_before_infectious);
                if (chance < adult_death) {
                    N[i].status = D;
                    amount_s->amount_of_adult_deaths++;
                    continue;
                }
            }
            else if (N[i].age_group == young) {
                double chance = (double)rand() / RAND_MAX;
                double young_death = daily_death(0.000036, infectious_period + days_before_infectious);
                if (chance < young_death) {
                    N[i].status = D;
                    amount_s->amount_of_young_deaths++;
                    continue;
                }
            }

            if (N[i].time_infected > days_before_infectious) {

                if (N[i].time_infected > time_until_node_can_recover) {

                    double chance = (double)rand() / (RAND_MAX + 1.0) * 100;

                    if (chance < gamma) {
                        N[i].status = R;
                        N[i].time_recovered = 0;
                    }
                }
            }
        }
        else if (N[i].status == R) {
            N[i].time_recovered++;
        }
    }
}

void count_SIR(int amount_of_nodes, node_s nodes[amount_of_nodes], iteration_status_s* iteration_periods, int current_period) {

    iteration_periods[current_period].susceptible_nodes = 0;
    iteration_periods[current_period].infected_nodes = 0;
    iteration_periods[current_period].recovered_nodes = 0;
    iteration_periods[current_period].dead_nodes = 0;

    for (int i = 0; i < amount_of_nodes; i++) {
        if (nodes[i].status == S) {
            iteration_periods[current_period].susceptible_nodes++;
        }
        else if (nodes[i].status == I) {
            iteration_periods[current_period].infected_nodes++;
        }
        else if (nodes[i].status == R) {
            iteration_periods[current_period].recovered_nodes++;
        }
        else if (nodes[i].status == D) {
            iteration_periods[current_period].dead_nodes++;
        }
    }

    if (current_period == 0) {
        iteration_periods[current_period].peak_infection = iteration_periods[current_period].infected_nodes;
    }
    else if (iteration_periods[current_period].infected_nodes > iteration_periods[current_period - 1].peak_infection) {
        iteration_periods[current_period].peak_infection = iteration_periods[current_period].infected_nodes;
    }
    else {
        iteration_periods[current_period].peak_infection = iteration_periods[current_period - 1].peak_infection;
    }

    printf("Peak infections: %d\n", iteration_periods[current_period].peak_infection);
}

int run_simulation(int periods,
    int amount_of_nodes,
    int start_infected_nodes,
    double rzero,
    int seed,
    bool Young_Vaccinated,
    bool Adults_Vaccinated,
    bool Elder_Vaccinated,

    bool Young_Isolated,
    bool Adults_Isolated,
    bool Elder_Isolated,

    iteration_status_s iteration_periods[],

    population_amount_s *amount_s) {

    srand(seed);

    int current_period = 0;

    *amount_s = (population_amount_s){0};

    node_s nodes[amount_of_nodes];

    int connections[amount_of_nodes][amount_of_nodes];

    // making the vaccination option functional
    create_network(amount_of_nodes, start_infected_nodes, nodes, connections);
    if (Young_Vaccinated) {
        vaccination(amount_of_nodes, nodes, 'y');
    }
    if (Adults_Vaccinated) {
        vaccination(amount_of_nodes, nodes, 'a');
    }
    if (Elder_Vaccinated) {
        vaccination(amount_of_nodes, nodes, 'e');
    }
    
    // making the isolation option functional
    if (Young_Isolated) {
        social_isolation(amount_of_nodes, connections, nodes, 'y');
    }
    if (Adults_Isolated) {
        social_isolation(amount_of_nodes, connections, nodes, 'a');
    }
    if (Elder_Isolated) {
        social_isolation(amount_of_nodes, connections, nodes, 'e');
    }

    count_SIR(amount_of_nodes, nodes, iteration_periods, current_period);

    for (current_period = 1; current_period <= periods; current_period++) {

        // Check whether the previous period had any infected nodes.
        if (iteration_periods[current_period - 1].infected_nodes == 0) break;

        // First calculates the rates for the given period.
        calculate_rates(amount_of_nodes, nodes, rzero, amount_s);

        // Then updates the network's connections.
        update_infected_connections(amount_of_nodes, nodes, connections);

        // Rest of the functions are for printing the numbers, and counting the amount of people's status.
        printf("Period %d:\n", current_period);
        count_SIR(amount_of_nodes, nodes, iteration_periods, current_period);
        print_period(&iteration_periods[current_period]);
    }
    return current_period;
}
