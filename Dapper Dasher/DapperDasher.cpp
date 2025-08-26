#include "raylib.h"

int main()
{
    // Window dimensions
    const int windowWidth = 800;
    const int windowHeight = 600;

    //Initialization
    InitWindow(windowWidth, windowHeight, "Dapper Dasher");
    SetTargetFPS(60);

    // Acceleration due to gravity (pixels per second per second)
    const int gravity = 1000;
    const int jumpStrength = 500;
    bool isGrounded = false;
    int velocity = 0;

    // Scarfy
    Texture2D scarfy = LoadTexture("textures/scarfy.png");
    Rectangle scarfyRect = { 0, 0, scarfy.width/6, scarfy.height };
    Vector2 scarfyPos = { windowWidth/2 - scarfyRect.width/2, windowHeight - scarfyRect.height };  // Start on the ground    

    //Animation variables
    const float updateTime = 1.0f / 12.0f;
    float runningTime = 0.0f;
    int framesCounter = 0;

    // Main game loop
    while (!WindowShouldClose())
    { 
        // Get the delta time between frames
        const float deltaTime = GetFrameTime();
        runningTime += deltaTime;
        if(runningTime >= updateTime)
        {
            scarfyRect.x = framesCounter * scarfyRect.width;
            framesCounter++;
            if(framesCounter >= 6) framesCounter = 0;
            runningTime = 0.0f;
        }

        // Update
        if(scarfyPos.y <= windowHeight - scarfyRect.height) { // If the rectangle is not on the ground
            velocity += gravity * deltaTime;
            isGrounded = false;
        }
        else {
            isGrounded = true;
            velocity = 0;
        }
        if(IsKeyPressed(KEY_SPACE) && isGrounded) velocity -= jumpStrength;  //Jump

        scarfyPos.y += velocity * deltaTime; // Update position based on velocity and deltaTime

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