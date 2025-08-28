#include "raylib.h"

struct AnimData {
    Rectangle rec;
    Vector2 pos;
    int frameCounter;
    float runningTime;
    float updateTime;
    Color tint;
    int maxFrameCount;
};

Color GenerateRandomColor()
{
    return CLITERAL(Color){GetRandomValue(0, 255), GetRandomValue(0, 255), GetRandomValue(0, 255), 255};
}

bool isOnGround(const AnimData& animData, int screenHeight)
{
    return animData.pos.y >= (screenHeight - animData.rec.height);
}

void UpdateAnimations(AnimData& animData, float deltaTime)
{
    animData.runningTime += deltaTime;
    if(animData.runningTime >= animData.updateTime)
    {
        animData.rec.x = animData.frameCounter * animData.rec.width;
        animData.frameCounter++;
        if(animData.frameCounter >= animData.maxFrameCount) animData.frameCounter = 0;
        animData.runningTime = 0.0f;
    }
}

int main()
{
    // Window dimensions
    int windowDimensions[2] = {800, 600}; // Width x, height y

    //Initialization
    InitWindow(windowDimensions[0], windowDimensions[1], "Dapper Dasher");
    SetTargetFPS(60);

    // Acceleration due to gravity (pixels per second per second)
    const int gravity = 1000;
    const int jumpStrength = 500;

    // Scarfy
    Texture2D scarfy = LoadTexture("textures/scarfy.png");
    AnimData scarfyData = { 
        {0, 0, scarfy.width/6, scarfy.height}, // Rectangle rec
        {windowDimensions[0]/2 - scarfy.width/12, windowDimensions[1] - scarfy.height}, // Vector2 pos
        0, // int frameCounter
        0.0f, // float runningTime
        1.0f / 12.0f, // float updateTime
        WHITE,
        6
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
                     GenerateRandomColor(),
                     8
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
            UpdateAnimations(nebulae[i], deltaTime);
            nebulae[i].pos.x -= nebulaVelocity * deltaTime;
        }

        // Update scarfy position and animation
        if(isOnGround(scarfyData, windowDimensions[1])) { // If scarfy is on the ground            
            scarfyVelocity = 0; // Reset vertical velocity
            UpdateAnimations(scarfyData, deltaTime);
            if(IsKeyPressed(KEY_SPACE)) scarfyVelocity -= jumpStrength;  //Jump
        }
        else {
            scarfyVelocity += gravity * deltaTime;
        }        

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