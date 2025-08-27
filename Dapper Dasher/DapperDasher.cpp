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
    Rectangle scarfyRect = { 0, 0, scarfy.width/6, scarfy.height }; // x, y, width, height
    Vector2 scarfyPos = { windowWidth/2 - scarfyRect.width/2, windowHeight - scarfyRect.height };  // Start on the ground  

    //Scarfy animation variables
    const float updateTime = 1.0f / 12.0f;
    float runningTime = 0.0f;
    int framesCounter = 0;

    // Nebula
    Texture2D nebula = LoadTexture("textures/12_nebula_spritesheet.png");
    Rectangle nebulaRect = { 0, 0, nebula.width/8, nebula.height/8 };
    Vector2 nebulaPos = { windowWidth, windowHeight - nebulaRect.height }; //Temporary positions to render to screen for testing
    Rectangle nebula2Rect = { 0, 0, nebula.width/8, nebula.height/8 };
    Vector2 nebula2Pos = { windowWidth + nebula2Rect.width, windowHeight - nebula2Rect.height };
    int nebulaVelocity = 500; //Pixels per second

    //Nebula animation variables
    float nebulaRunningTime = 0.0f;
    float nebula2RunningTime = 0.0f;
    int nebulaFramesCounter = 0;
    int nebula2FramesCounter = 0;

    // Main game loop
    while (!WindowShouldClose())
    { 
        // Get the delta time between frames
        const float deltaTime = GetFrameTime();

        // Update scarfy animation
        runningTime += deltaTime;
        if(runningTime >= updateTime && isGrounded)  // Update animation frame only if on the ground
        {
            scarfyRect.x = framesCounter * scarfyRect.width;
            framesCounter++;
            if(framesCounter >= 6) framesCounter = 0;
            runningTime = 0.0f;
        }

        // Update nebula animation
        nebulaRunningTime += deltaTime;
        if(nebulaRunningTime >= updateTime)
        {
            nebulaRect.x = nebulaFramesCounter * nebulaRect.width;
            nebulaFramesCounter++;
            if(nebulaFramesCounter >= 8) nebulaFramesCounter = 0;
            nebulaRunningTime = 0.0f;
        }

        // Update nebula2 animation
        nebula2RunningTime += deltaTime;
        if(nebula2RunningTime >= updateTime)
        {
            nebula2Rect.x = nebula2FramesCounter * nebula2Rect.width;
            nebula2FramesCounter++;
            if(nebula2FramesCounter >= 8) nebula2FramesCounter = 0;
            nebula2RunningTime = 0.0f;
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

        scarfyPos.y += velocity * deltaTime; // Update scarfy position based on velocity and deltaTime
        nebulaPos.x -= nebulaVelocity * deltaTime; // Update nebula position based on velocity and deltaTime
        nebula2Pos.x -= nebulaVelocity * deltaTime; // Update nebula2 position based on velocity and deltaTime

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureRec(scarfy, scarfyRect, scarfyPos, WHITE);
        DrawTextureRec(nebula, nebulaRect, nebulaPos, WHITE);
        DrawTextureRec(nebula, nebula2Rect, nebula2Pos, PURPLE);
        EndDrawing();
    }

    // De-Initialization
    UnloadTexture(scarfy);
    UnloadTexture(nebula);
    UnloadTexture(nebula);
    CloseWindow();
}