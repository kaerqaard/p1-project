//
// Created by Christoffer Basse Boisen on 24/11/2026.
//

#include <raylib.h>
#include "sir_graph.h"
#include "simulation.h"
#include "network.h"

void raylib_graph_sir (int period, int amount_of_nodes, iteration_status_s SIR_period[period]) {
    // opratter et vindue på 1050X650 og kalder den graph_sir.
    InitWindow(1050, 650, "graph_sir");
    // opdateres 60 gange i sekundet
    SetTargetFPS(60);

    // grafens start punkt
    int graph_x = 50;
    int graph_y = 600;

    /*
    int susceptible_graph_x = 50;
    int susceptible_graph_y = 600;
    */

    // grafens højde og bredde
    int graph_height = 550;
    int graph_width = 950;

    // bestemmer antal pixels pr. person
    float y_scale = (float) graph_height / amount_of_nodes;

    // bestemmer antal pixels pr. periode
    float x_scale = (float) graph_width / 10;


    // laver en forløkke som beregner både x og y koordinaterne for hver dag.
    for (int i = 0; i < period; i++) {
        float x = graph_x + (i * x_scale);
        float y = graph_y - (SIR_period[i].infected_nodes * y_scale);
    }



    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(RAYWHITE);
        // Tegner X og Y
        DrawLine(50, 600, 1000, 600, BLACK);
        DrawLine(50, 50, 50, 600, BLACK);


        for (int i = 0; i < period - 1; i++) {

            // tegner punkter og linjer for infected
            DrawCircle(
                graph_x + (i * x_scale),
                graph_y - (SIR_period[i].infected_nodes * y_scale),
                3,
                DARKGREEN);

            float x1 = graph_x + (i * x_scale);
            float x2 = graph_x + ((i + 1) * x_scale);

            float y1 = graph_y - (SIR_period[i].infected_nodes * y_scale);
            float y2 = graph_y - (SIR_period[i + 1].infected_nodes * y_scale);

            DrawLine(x1, y1, x2, y2, DARKGREEN);

            // tegner punkter og linjer for susceptible
            DrawCircle(
                graph_x + (i * x_scale),
                graph_y - (SIR_period[i].susceptible_nodes * y_scale),
                3,
                BLUE);

            //float x3 = graph_x + (i * x_scale);
            //float x4 = graph_x + ((i + 1) * x_scale);

            float y3 = graph_y - (SIR_period[i].susceptible_nodes * y_scale);
            float y4 = graph_y - (SIR_period[i + 1].susceptible_nodes * y_scale);

            DrawLine(x1, y3, x2, y4, BLUE);


            // tegner punkter og linjer for infected
            DrawCircle(
              graph_x + (i * x_scale),
              graph_y - (SIR_period[i].recovered_nodes * y_scale),
              3,
              RED);

            float y5 = graph_y - (SIR_period[i].recovered_nodes * y_scale);
            float y6 = graph_y - (SIR_period[i + 1].recovered_nodes * y_scale);

            DrawLine(x1, y5, x2, y6, RED);


            DrawCircle(
              graph_x + (i * x_scale),
              graph_y - (SIR_period[i].dead_nodes * y_scale),
              3,
              DARKGRAY);

            float y7 = graph_y - (SIR_period[i].dead_nodes * y_scale);
            float y8 = graph_y - (SIR_period[i + 1].dead_nodes * y_scale);

            DrawLine(x1, y7, x2, y8, DARKGRAY);

        }



        EndDrawing();
    }

    CloseWindow();
}
