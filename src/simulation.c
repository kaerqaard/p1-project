
#include "simulation.h"
#include "stdlib.h"
#include <time.h>
#include <stdio.h>

struct N {
    int id;
    enum status {S, I, R} status;
    int infected_connections;
};

void calculate_rates (int size, struct N N[size][size]);

void simulate() {
    // Gennemgår alle smittede noder, undersøger deres forbindelser og beregner, hvem der bliver smittet eller rask.
    // Opdaterer alle statusser efter dagens beregninger.

    //temporary indtil network folkene catcher up
    double beta = 0.3;
    double gamma = 0.1;
    int size = 2;
    struct N N[size][size];

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            N[i][j].status = I;
            N[i][j].infected_connections = 1;
        }
    }

    calculate_rates(size, N);
}

void calculate_rates (int size, struct N N[size][size]) {
    double beta = 0.3;
    double gamma = 0.1;

    srand(time(NULL)); //makes seed
    beta = beta * 100; //sets parameters to a number between 1 and 100
    gamma = gamma * 100;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) { // for loop to go through every element in 2d array
            if (N[i][j].status == S && N[i][j].infected_connections > 0) {
                for (int t = 0; t < N[i][j].infected_connections; t++) { //generates random number and compares
                    int chance = rand() % 101;                           //that to beta and changes S to I if true
                    if (chance <= beta) {
                        N[i][j].status = I;
                    }
                }
            } else if (N[i][j].status == I) { //generates random number and changes I to R if necessary
                int chance = rand() % 101;
                if (chance <= gamma) {
                    N[i][j].status = R;
                }
            }
        }
    }

}