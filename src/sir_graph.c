//
// Created by Christoffer Basse Boisen on 24/11/2026.
//

#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>
#define RAYGUI_IMPLEMENTATION
#include "../include/raygui.h"
#include "sir_graph.h"
#include "simulation.h"
#include "network.h"



void raylib_graph_sir (int period, int amount_of_nodes, iteration_status_s SIR_period[period], population_amount_s *amount_s) {

    // Creates a 1400x700 window and names it graph_sir.
    InitWindow(1400, 700, "graph_sir");
    // Updates 60 times per second
    SetTargetFPS(60);

    // Starting point of the graph
    int graph_x = 50;
    int graph_y = 600;


    // Height and width of the graph
    int graph_height = 550;
    int graph_width = 935;

    // Determines the number of pixels per node
    float y_scale = (float) graph_height / amount_of_nodes;

    // Determines the number of pixels per period
    float x_scale = (float) graph_width / (period - 1);

    // Temporary variables
    int population = 1000;
    int Initial_infected = 1;
    int input_periods = 100;
    float rzero = 3.9f;

    int seed = 67;
    bool seed_edit = false;


    bool Young_Vaccinated = false;
    bool Adults_Vaccinated = false;
    bool Elder_Vaccinated = false;

    bool Young_isolation = false;
    bool Adults_isolation = false;
    bool Elder_isolation = false;

    bool population_edit = false;
    bool periods_edit = false;
    bool infected_edit = false;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        // Draws the X and Y axes
        DrawLine(50, 600, 1000, 600, BLACK);
        DrawLine(50, 50, 50, 600, BLACK);

        int step_y = amount_of_nodes / 5;
        if (step_y < 1) {
            step_y = 1;
        }
        int small_step_y = step_y / 4;
        if (small_step_y < 1) {
            small_step_y = 1;
        }
        int step_x = period / 5;
        if (step_x < 1) {
            step_x = 1;
        }
        int small_step_x = step_x / 4;
        if (step_x < 1) {
            step_x = 1;
        }

        // Creates the numbers and tick marks on the Y-axis
        for (int i = 0; i <= amount_of_nodes; i += step_y) {
            float y = graph_y - (i * y_scale);
            DrawText(TextFormat("%d", i), 15, y, 20, BLACK);
            DrawLine(40, y, 50, y, BLACK); // Major tick marks



        }

        for (int i = 0; i <= amount_of_nodes; i += small_step_y) {
            float y = graph_y - (i * y_scale);
            DrawLine(45, y, 50, y, BLACK); // Minor tick marks

            DrawLine(1000, y, 50, y, GRAY);

        }




        // Draws the tick marks on the X-axis
        for (int i = 0; i < period; i += step_x) {
            float x = graph_x + (i * x_scale);
            DrawText(TextFormat("%d", i), x, graph_y + 12, 20, BLACK);
            DrawLine(x, graph_y, x, graph_y + 10, BLACK); // Major tick marks



        }

        for (int i = 0; i < period; i += small_step_x) {
            float x = graph_x + (i * x_scale);
            DrawLine(x, graph_y, x, graph_y + 5, BLACK); // Minor tick marks
            DrawLine(x, graph_y, x, graph_y - 550, GRAY);

            if (small_step_x < 1) {
                small_step_x = 1;
            }


        }


        // Displays the number of periods at the bottom of the window
        DrawText(TextFormat("Simulation duration: %d days", period - 1), 420, 650, 20, BLACK);




        // For loop for the SIRD curves
        for (int i = 0; i < period - 1; i++) {


            // Draws points and lines for infected nodes
            DrawCircle(
                graph_x + (i * x_scale),
                graph_y - (SIR_period[i].infected_nodes * y_scale),
                3,
                RED);

            float x1 = graph_x + (i * x_scale);
            float x2 = graph_x + ((i + 1) * x_scale);

            float y1 = graph_y - (SIR_period[i].infected_nodes * y_scale);
            float y2 = graph_y - (SIR_period[i + 1].infected_nodes * y_scale);

            DrawLine(x1, y1, x2, y2, RED);

            // Draws points and lines for susceptible nodes
            DrawCircle(
                graph_x + (i * x_scale),
                graph_y - (SIR_period[i].susceptible_nodes * y_scale),
                3,
                BLUE);


            float y3 = graph_y - (SIR_period[i].susceptible_nodes * y_scale);
            float y4 = graph_y - (SIR_period[i + 1].susceptible_nodes * y_scale);

            DrawLine(x1, y3, x2, y4, BLUE);


            // Draws points and lines for recovered nodes
            DrawCircle(
              graph_x + (i * x_scale),
              graph_y - (SIR_period[i].recovered_nodes * y_scale),
              3,
              DARKGREEN);

            float y5 = graph_y - (SIR_period[i].recovered_nodes * y_scale);
            float y6 = graph_y - (SIR_period[i + 1].recovered_nodes * y_scale);

            DrawLine(x1, y5, x2, y6, DARKGREEN);

            // Draws points and lines for dead nodes
            DrawCircle(
              graph_x + (i * x_scale),
              graph_y - (SIR_period[i].dead_nodes * y_scale),
              3,
              BLACK);

            float y7 = graph_y - (SIR_period[i].dead_nodes * y_scale);
            float y8 = graph_y - (SIR_period[i + 1].dead_nodes * y_scale);

            DrawLine(x1, y7, x2, y8, BLACK);

        }

        if (GuiButton((Rectangle){1100, 575, 250, 40}, "Run simulation")) {

            period = run_simulation(
                input_periods,
                population,
                Initial_infected,
                rzero,
                seed,
                Young_Vaccinated,
                Adults_Vaccinated,
                Elder_Vaccinated,

                Young_isolation,
                Adults_isolation,
                Elder_isolation,
                SIR_period,
                amount_s);

            amount_of_nodes = population;

            y_scale = (float) graph_height / amount_of_nodes;
            x_scale = (float) graph_width / (period > 1 ? period - 1:1);
        }

        // Creates spinners and a slider for simulation parameters
            if (GuiSpinner((Rectangle){1140, 30, 180, 30},
            "Population  ", &population, 10, 100000, population_edit)) {

                population_edit = !population_edit;
                periods_edit = false;
                infected_edit = false;
            }

            if (GuiSpinner((Rectangle){1140, 80, 180, 30},
            "Periods  ", &input_periods, 10, 1000, periods_edit)) {
                periods_edit = !periods_edit;
                population_edit = false;
                infected_edit = false;
            }

            if (GuiSpinner((Rectangle){1140, 130, 180, 30},
            "infected ", &Initial_infected, 1, 100, infected_edit)) {
                periods_edit = false;
                population_edit = false;
                infected_edit = !infected_edit;
            }

            if (GuiSpinner((Rectangle){1140, 520, 180, 30},
            "Seed ", &seed, 0, 1000, seed_edit)) {
                seed_edit = !seed_edit;
                periods_edit = false;
                population_edit = false;
                infected_edit = false;

        }

            GuiSlider((Rectangle){1130, 175, 200, 20}, "R0.", TextFormat("%.2f", rzero), &rzero, 0.5, 10);


        DrawLine(1080, 210, 1370, 210, BLACK);
        DrawText(TextFormat("Vaccinated"), 1140, 230, 20, BLACK);


        GuiCheckBox((Rectangle){1140, 260, 20, 20}, "Young", &Young_Vaccinated);
        GuiCheckBox((Rectangle){1140, 290, 20, 20}, "Adults", &Adults_Vaccinated);
        GuiCheckBox((Rectangle){1140, 320, 20, 20}, "Elder", &Elder_Vaccinated);

        DrawLine(1080, 360, 1370, 360, BLACK);
        DrawText(TextFormat("Social isolation"), 1140, 380, 20, BLACK);


        GuiCheckBox((Rectangle){1140, 410, 20, 20}, "Young", &Young_isolation);
        GuiCheckBox((Rectangle){1140, 440, 20, 20}, "Adults", &Adults_isolation);
        GuiCheckBox((Rectangle){1140, 470, 20, 20}, "Elder", &Elder_isolation);

        DrawLine(1050, 600, 1050, 50, BLACK);

        // Displays the SIRD labels with their corresponding colors
        DrawText(TextFormat("Peak infections: %d", SIR_period[period - 1].peak_infection), 800, 220, 20, DARKPURPLE);
        DrawText(TextFormat("Total infected: %d", amount_of_nodes - SIR_period[period - 1].susceptible_nodes), 800, 245, 20, DARKGRAY);
        DrawText(TextFormat("Susceptible: %d", SIR_period[period - 1].susceptible_nodes), 800, 370, 20, BLUE);
        DrawText(TextFormat("Infected: %d", SIR_period[period - 1].infected_nodes), 800, 395, 20, RED);
        DrawText(TextFormat("Recovered: %d", SIR_period[period - 1].recovered_nodes), 800, 420, 20, DARKGREEN);
        DrawText(TextFormat("Dead: %d", SIR_period[period - 1].dead_nodes), 800, 445, 20, BLACK);

        DrawText(TextFormat("Elder deaths - %d", amount_s->amount_of_elder_deaths), 100, 320, 20, BLACK);
        DrawText(TextFormat("Adult deaths - %d", amount_s->amount_of_adult_deaths), 100, 345, 20, BLACK);
        DrawText(TextFormat("Young deaths - %d", amount_s->amount_of_young_deaths), 100, 370, 20, BLACK);


        if (GuiButton((Rectangle){1100, 630, 250, 40}, "Exit")) {
            EndDrawing();
            break;
        }
        EndDrawing();

    }

    CloseWindow();
}