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

    AnimData nebulae[2] = {nebulaData, nebula2Data};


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

        // Iterate through nebulae and update their animations
        for(int i = 0; i < 2; i++)
        {
            nebulae[i].runningTime += deltaTime;
            if(nebulae[i].runningTime >= nebulae[i].updateTime)
            {
                nebulae[i].rec.x = nebulae[i].frameCounter * nebulae[i].rec.width;
                nebulae[i].frameCounter++;
                if(nebulae[i].runningTime >= 8) nebulae[i].runningTime = 0;
                nebulae[i].runningTime = 0.0f;
            }
        }

        // Update nebula/nebula[0] animation
        /*nebulae[0].runningTime += deltaTime;
        if(nebulae[0].runningTime >= nebulae[0].updateTime)
        {
            nebulae[0].rec.x = nebulae[0].frameCounter * nebulae[0].rec.width;
            nebulae[0].frameCounter++;
            if(nebulae[0].runningTime >= 8) nebulae[0].runningTime = 0;
            nebulae[0].runningTime = 0.0f;
        }*/

        // Update nebula2/nebula[1] animation
        /*nebulae[1].runningTime += deltaTime;
        if(nebulae[1].runningTime >= nebulae[1].updateTime)
        {
            nebulae[1].rec.x = nebulae[1].frameCounter * nebulae[1].rec.width;
            nebulae[1].frameCounter++;
            if(nebulae[1].frameCounter >= 8) nebulae[1].frameCounter = 0;
            nebulae[1].runningTime = 0.0f;
        }*/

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
        nebulae[0].pos.x -= nebulaVelocity * deltaTime; // Update nebula/nebula[0] position based on velocity and deltaTime
        nebulae[1].pos.x -= nebulaVelocity * deltaTime; // Update nebula2/nebula[1] position based on velocity and deltaTime

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureRec(scarfy, scarfyData.rec, scarfyData.pos, WHITE);
        DrawTextureRec(nebula, nebulae[0].rec, nebulae[0].pos, WHITE);
        DrawTextureRec(nebula, nebulae[1].rec, nebulae[1].pos, PURPLE);
        EndDrawing();
    }

    // De-Initialization
    UnloadTexture(scarfy);
    UnloadTexture(nebula);
    UnloadTexture(nebula);
    CloseWindow();
}