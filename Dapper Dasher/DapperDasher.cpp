#include "raylib.h"

int main()
{
    // Window dimensions
    const int windowWidth = 800;
    const int windowHeight = 600;

    // rectangle position and size
    const int rectWidth = 50;
    const int rectHeight = 75;
    int posX = windowWidth / 2 - rectWidth / 2;
    int posY = windowHeight - rectHeight;
    int velocity = -20;

    // Initialization
    InitWindow(windowWidth, windowHeight, "Dapper Dasher");
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        if(IsKeyPressed(KEY_SPACE)) posY += velocity;  //Jump 

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(posX, posY, rectWidth, rectHeight, BLUE);
        EndDrawing();
    }

    // De-Initialization
    CloseWindow();
}