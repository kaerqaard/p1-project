//
// Created by Christoffer Basse Boisen on 24/11/2026.
//

#include <raylib.h>
#include "sir_graph.h"
#include "simulation.h"
#include "network.h"

void raylib_graph_sir (int period, int amount_of_nodes, iteration_status_s SIR_period[period])
{
    // opratter et vindue på 1050X650 og kalder den graph_sir.
    InitWindow(1050, 650, "graph_sir");
    // opdateres 60 gange i sekundet
    SetTargetFPS(60);

    // grafens start punkt
    int graph_x = 50;
    int graph_y = 600;

    // grafens højde og bredde
    int graph_height = 550;
    int graph_width = 950;

    // bestemmer antal pixels pr. person
    float y_scale = (float) graph_height / amount_of_nodes;
    float y = graph_y - (3 * y_scale);

    // bestemmer antal pixels pr. periode
    float x_scale = (float) graph_width / 10;
    float x = graph_x + (3 * x_scale);

    // for (int )

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(RAYWHITE);
        // Tegner X og Y
        DrawLine(50, 600, 1000, 600, BLACK);
        DrawLine(50, 50, 50, 600, BLACK);


        EndDrawing();
    }

    CloseWindow();
}

