#include "raylib.h"

int main()
{
    // Window dimensions
    const int windowWidth = 800;
    const int windowHeight = 600;


    // Acceleration due to gravity (pixels per frame per frame)
    const int gravity = 1;
    const int jumpStrength = 20;
    bool isGrounded = false;

    //Initialization
    InitWindow(windowWidth, windowHeight, "Dapper Dasher");
    SetTargetFPS(60);

    // Scarfy
    Texture2D scarfy = LoadTexture("textures/scarfy.png");
    Rectangle scarfyRect = { 0, 0, scarfy.width/6, scarfy.height };
    Vector2 scarfyPos = { windowWidth/2 - scarfyRect.width/2, windowHeight - scarfyRect.height };  // Start on the ground

    int velocity = 0;

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        if(scarfyPos.y <= windowHeight - scarfyRect.height) { // If the rectangle is not on the ground
            velocity += gravity;
            isGrounded = false;
        }
        else {
            isGrounded = true;
            velocity = 0;
        }
        if(IsKeyPressed(KEY_SPACE) && isGrounded) velocity -= jumpStrength;  //Jump

        scarfyPos.y += velocity;

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureRec(scarfy, scarfyRect, scarfyPos, WHITE);
        EndDrawing();
    }

    // De-Initialization
    UnloadTexture(scarfy);
    CloseWindow();
}