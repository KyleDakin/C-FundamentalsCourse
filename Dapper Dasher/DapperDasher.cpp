#include "raylib.h"

int main()
{
    // Window dimensions
    const int windowWidth = 800;
    const int windowHeight = 600;

    // Initialization
    InitWindow(windowWidth, windowHeight, "Dapper Dasher");
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Welcome to Dapper Dasher!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    // De-Initialization
    CloseWindow();
}