#include "raylib.h"

struct AnimData {
    Rectangle rec;
    Vector2 pos;
    int frameCounter;
    float runningTime;
    float updateTime;
};

int main()
{
    // Window dimensions
    // const int windowWidth = 800;
    // const int windowHeight = 600;
    int windowDimensions[2] = {800, 600};

    //Initialization
    InitWindow(windowDimensions[0], windowDimensions[1], "Dapper Dasher");
    SetTargetFPS(60);

    // Acceleration due to gravity (pixels per second per second)
    const int gravity = 1000;
    const int jumpStrength = 500;
    bool isGrounded = false;

    // Scarfy
    Texture2D scarfy = LoadTexture("textures/scarfy.png");
    AnimData scarfyData = { 
        {0, 0, scarfy.width/6, scarfy.height}, // Rectangle rec
        {windowDimensions[0]/2 - scarfy.width/12, windowDimensions[1] - scarfy.height}, // Vector2 pos
        0, // int frameCounter
        0.0f, // float runningTime
        1.0f / 12.0f // float updateTime
    }; 
    int scarfyVelocity = 0;

    // Nebulas
    Texture2D nebula = LoadTexture("textures/12_nebula_spritesheet.png");
    AnimData nebulaData = {{0, 0, nebula.width/8, nebula.height/8}, {windowDimensions[0], windowDimensions[1] - nebula.height/8}, 0, 0.0f, 1.0f / 12.0f};
    AnimData nebula2Data= {{0, 0, nebula.width/8, nebula.height/8}, {windowDimensions[0] + nebula.width/8, windowDimensions[1] - nebula.height/8}, 0, 0.0f, 1.0f / 16.0f};
    int nebulaVelocity = 500; //Pixels per second


    // Main game loop
    while (!WindowShouldClose())
    { 
        // Get the delta time between frames
        const float deltaTime = GetFrameTime();

        // Update scarfy animation
        scarfyData.runningTime += deltaTime;
        if(scarfyData.runningTime >= scarfyData.updateTime && isGrounded)  // Update animation frame only if on the ground
        {
            scarfyData.rec.x = scarfyData.frameCounter * scarfyData.rec.width;
            scarfyData.frameCounter++;
            if(scarfyData.runningTime >= 6) scarfyData.runningTime = 0;
            scarfyData.runningTime = 0.0f;
        }

        // Update nebula animation
        nebulaData.runningTime += deltaTime;
        if(nebulaData.runningTime >= nebulaData.updateTime)
        {
            nebulaData.rec.x = nebulaData.frameCounter * nebulaData.rec.width;
            nebulaData.frameCounter++;
            if(nebulaData.runningTime >= 8) nebulaData.runningTime = 0;
            nebulaData.runningTime = 0.0f;
        }

        // Update nebula2 animation
        nebula2Data.runningTime += deltaTime;
        if(nebula2Data.runningTime >= nebula2Data.updateTime)
        {
            nebula2Data.rec.x = nebula2Data.runningTime * nebula2Data.rec.width;
            nebula2Data.frameCounter++;
            if(nebula2Data.frameCounter >= 8) nebula2Data.frameCounter = 0;
            nebula2Data.runningTime = 0.0f;
        }

        // Update
        if(scarfyData.pos.y <= windowDimensions[1] - scarfyData.rec.height) { // If the rectangle is not on the ground
            isGrounded = false;
            scarfyVelocity += gravity * deltaTime;
        }
        else {
            isGrounded = true;
            scarfyVelocity = 0;
        }
        if(IsKeyPressed(KEY_SPACE) && isGrounded) scarfyVelocity -= jumpStrength;  //Jump

        scarfyData.pos.y += scarfyVelocity * deltaTime; // Update scarfy position based on velocity and deltaTime
        nebulaData.pos.x -= nebulaVelocity * deltaTime; // Update nebula position based on velocity and deltaTime
        nebula2Data.pos.x -= nebulaVelocity * deltaTime; // Update nebula2 position based on velocity and deltaTime

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureRec(scarfy, scarfyData.rec, scarfyData.pos, WHITE);
        DrawTextureRec(nebula, nebulaData.rec, nebulaData.pos, WHITE);
        DrawTextureRec(nebula, nebula2Data.rec, nebula2Data.pos, PURPLE);
        EndDrawing();
    }

    // De-Initialization
    UnloadTexture(scarfy);
    UnloadTexture(nebula);
    UnloadTexture(nebula);
    CloseWindow();
}