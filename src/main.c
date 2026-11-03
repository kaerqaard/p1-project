//
// Created by valde on 29-10-2026.
//
#include <stdio.h>

int main(void) {
    int N, day;
    double S, I, R = 0;
    printf("Skriv N mange personer og I mange infected int\n");
    scanf("%d %lf", &N, &I);

    double beta = 0.3, gamma = 0.1;
    double temp_s, temp_i, temp_r, check;
    S = N - I;

    while (R < 900) {
        temp_s = -beta * (S * I) / N; //Calculate new S

        temp_i = beta * (S * I) / N - gamma * I; //Calculate new I

        temp_r = gamma * I; //Calculate new R

        S += temp_s;
        I += temp_i;
        R += temp_r;

        check = 0;
        check = S + I + R; //Check if N is still the same

        //print progress
        printf("New values are: S = %lf I = %lf R = %lf Check that N is still the same %lf\n", S, I, R, check);
    }
    return 0;
}