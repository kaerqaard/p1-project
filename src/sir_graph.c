//
// Created by Christoffer Basse Boisen on 24/11/2026.
//

#include <raylib.h>
#include "sir_graph.h"
#include "simulation.h"
#include "network.h"

void raylib_graph_sir (int period, iteration_status_s SIR_period[period])
{
    // opratter et vindue på 1050X650 og kalder den graph_sir.
    InitWindow(1050, 650, "graph_sir");
    // opdateres 60 gange i sekundet
    SetTargetFPS(60);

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

