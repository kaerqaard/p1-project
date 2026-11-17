
#include "simulation.h"
#include "stdlib.h"

void simulate() {
    // Gennemgår alle smittede noder, undersøger deres forbindelser og beregner, hvem der bliver smittet eller rask.
    // Opdaterer alle statusser efter dagens beregninger.
}


struct N {
    int id;
    enum status {S, I, R} status;
};

void calculate_rates (int size, struct N N[size][size]);

void calculate_rates (int size, struct N N[size][size]) {
    size = 5;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (N[i][j].status == S && N[i][j+1].status == I) {

            }
        }
    }
}