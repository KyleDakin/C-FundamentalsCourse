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
    int velocity = 0;

    // Acceleration due to gravity (pixels per frame per frame)
    const int gravity = 1;
    const int jumpStrength = 20;
    bool isGrounded = false;

    // Scarfy
    Texture2D scarfy = LoadTexture("textures/scarfy.png");
    Rectangle scarfyRect = { 0, 0, 100, 100 };
    Vector2 scarfyPos = { (float)posX, (float)posY };

    // Initialization
    InitWindow(windowWidth, windowHeight, "Dapper Dasher");
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        if(posY <= windowHeight - rectHeight) { // If the rectangle is not on the ground
            velocity += gravity;
            isGrounded = false;
        }
        else {
            isGrounded = true;
            velocity = 0;
        }
        if(IsKeyPressed(KEY_SPACE) && isGrounded) velocity -= jumpStrength;  //Jump

        posY += velocity;

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        //DrawRectangle(posX, posY, rectWidth, rectHeight, BLUE);
        DrawTextureRec(scarfy, scarfyRect, scarfyPos, WHITE);
        EndDrawing();
    }

    // De-Initialization
    CloseWindow();
}