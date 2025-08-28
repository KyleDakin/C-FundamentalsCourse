#include "raylib.h"

struct AnimData {
    Rectangle rec;
    Vector2 pos;
    int frameCounter;
    float runningTime;
    float updateTime;
    Color tint;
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
        1.0f / 12.0f, // float updateTime
        WHITE
    }; 
    int scarfyVelocity = 0;

    // Nebulas
    Texture2D nebula = LoadTexture("textures/12_nebula_spritesheet.png");
    int nebulaVelocity = 500; //Pixels per second
    const int numberOfNebulae = 6;
    AnimData nebulae[numberOfNebulae]{};
    for (int i = 0; i < numberOfNebulae; i++)
    {
        nebulae[i] = {{0.0, 0.0, nebula.width/8, nebula.height/8}, // Rectangle rec
                     {windowDimensions[0] + i * 300, windowDimensions[1] - nebula.height/8}, // Vector2 pos - offset each nebula by 300 * i
                     0, // int frameCounter
                     0.0f, // float runningTime
                     1.0f / 16.0f, // float updateTime
                     CLITERAL(Color){GetRandomValue(0, 255), GetRandomValue(0, 255), GetRandomValue(0, 255), 255}
                    }; 
    }

    // Main game loop
    while (!WindowShouldClose())
    { 
        // Get the delta time between frames
        const float deltaTime = GetFrameTime();        

        // Iterate through nebulae, update their animations and position
        for(int i = 0; i < numberOfNebulae; i++)
        {
            nebulae[i].runningTime += deltaTime;
            if(nebulae[i].runningTime >= nebulae[i].updateTime)
            {
                nebulae[i].rec.x = nebulae[i].frameCounter * nebulae[i].rec.width;
                nebulae[i].frameCounter++;
                if(nebulae[i].runningTime >= 8) nebulae[i].runningTime = 0;
                nebulae[i].runningTime = 0.0f;
            }
            nebulae[i].pos.x -= nebulaVelocity * deltaTime;
        }

        // Update scarfy animation
        scarfyData.runningTime += deltaTime;
        if(scarfyData.runningTime >= scarfyData.updateTime && isGrounded)  // Update animation frame only if on the ground
        {
            scarfyData.rec.x = scarfyData.frameCounter * scarfyData.rec.width;
            scarfyData.frameCounter++;
            if(scarfyData.runningTime >= 6) scarfyData.runningTime = 0;
            scarfyData.runningTime = 0.0f;
        }

        // Update scarfy position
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

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureRec(scarfy, scarfyData.rec, scarfyData.pos, scarfyData.tint);

        for(int i = 0; i < numberOfNebulae; i++)
            DrawTextureRec(nebula, nebulae[i].rec, nebulae[i].pos, nebulae[i].tint);
        EndDrawing();
    }

    // De-Initialization
    UnloadTexture(scarfy);
    for(int i = 0; i < numberOfNebulae; i++)
        UnloadTexture(nebula);
    CloseWindow();
}