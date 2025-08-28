#include "raylib.h"

struct AnimData {
    Rectangle rec;
    Vector2 pos;
    int frameCounter;
    float runningTime;
    float updateTime;
    Color color;
    int maxFrameCount;
};

Color GenerateRandomColor()
{
    return CLITERAL(Color){GetRandomValue(0, 255), GetRandomValue(0, 255), GetRandomValue(0, 255), 255};
}

bool isOnGround(AnimData animData, int screenHeight)
{
    return animData.pos.y >= (screenHeight - animData.rec.height);
}

AnimData UpdateAnimations(AnimData animData, float deltaTime)
{
    animData.runningTime += deltaTime;
    if(animData.runningTime >= animData.updateTime)
    {
        animData.rec.x = animData.frameCounter * animData.rec.width;
        animData.frameCounter++;
        if(animData.frameCounter >= animData.maxFrameCount) animData.frameCounter = 0;
        animData.runningTime = 0.0f;
    }

    return animData;
}

float DrawBackground(Texture2D background, float backgroundX, float scale, float scrollSpeed, float deltaTime)
{
    backgroundX -= scrollSpeed * deltaTime;

    Vector2 backgroundPos = {backgroundX, 0.0f};
    Vector2 backgroundPos2 = {backgroundX + background.width * scale, 0.0f};

    DrawTextureEx(background, backgroundPos, 0.0f, scale, WHITE);
    DrawTextureEx(background, backgroundPos2, 0.0f, scale, WHITE);

    if(backgroundX <= -background.width * scale) backgroundX = 0.0f;
    return backgroundX;
}

int main()
{
    // Window dimensions
    int windowDimensions[2] = {800, 600}; // Width x, height y
    bool isColliding = false;

    //Initialization
    InitWindow(windowDimensions[0], windowDimensions[1], "Dapper Dasher");
    SetTargetFPS(60);

    // Acceleration due to gravity (pixels per second per second)
    const int gravity = 1000;
    const int jumpStrength = 500;

    // Background
    Texture2D background = LoadTexture("textures/far-buildings.png");
    float backgroundX = 0.0f;
    float backgroundScrollSpeed = 50.0f;
    float scale = 3.5f;

    // Midground
    Texture2D midground = LoadTexture("textures/back-buildings.png");
    float midgroundX = 0.0f;
    float midgroundScrollSpeed = 100.0f;

    // Foreground
    Texture2D foreground = LoadTexture("textures/foreground.png");
    float foregroundX = 0.0f;
    float foregroundScrollSpeed = 150.0f;

    // Scarfy
    Texture2D scarfy = LoadTexture("textures/scarfy.png");
    AnimData scarfyData = { 
        {0, 0, scarfy.width/6, scarfy.height}, // Rectangle rec
        {windowDimensions[0]/2 - scarfy.width/12, windowDimensions[1] - scarfy.height}, // Vector2 pos
        0, // int frameCounter
        0.0f, // float runningTime
        1.0f / 12.0f, // float updateTime
        WHITE, // Color color
        6 // int maxFrameCount
    }; 
    int scarfyVelocity = 0;

    // Nebulas
    Texture2D nebula = LoadTexture("textures/12_nebula_spritesheet.png");
    int nebulaVelocity = 500; //Pixels per second
    const int numberOfNebulae = 2;
    AnimData nebulae[numberOfNebulae]{};
    for (int i = 0; i < numberOfNebulae; i++)
    {
        nebulae[i] = {{0.0, 0.0, nebula.width/8, nebula.height/8}, // Rectangle rec
                     {windowDimensions[0] + i * 500, windowDimensions[1] - nebula.height/8}, // Vector2 pos - offset each nebula by 500 * i
                     0, // int frameCounter
                     0.0f, // float runningTime
                     1.0f / 16.0f, // float updateTime
                     GenerateRandomColor(), // Color color
                     8 // int maxFrameCount
                    }; 
    }

    float finishLine = nebulae[numberOfNebulae - 1].pos.x;

    // Main game loop
    while (!WindowShouldClose())
    { 
        // Get the delta time between frames
        const float deltaTime = GetFrameTime();

        // Begin drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw background
        backgroundX = DrawBackground(background, backgroundX, scale, backgroundScrollSpeed, deltaTime);

        // Draw midground
        midgroundX = DrawBackground(midground, midgroundX, scale, midgroundScrollSpeed, deltaTime);

        // Draw foreground
        foregroundX = DrawBackground(foreground, foregroundX, scale, foregroundScrollSpeed, deltaTime);

        // Check for collision
        for(AnimData nebula : nebulae)
        {
            float padding = 50.0f;
            Rectangle nebulaRec = { nebula.pos.x + padding,
                                    nebula.pos.y + padding, 
                                    nebula.rec.width - padding * 2, 
                                    nebula.rec.height - padding * 2
                                };

            Rectangle scarfyRec = { scarfyData.pos.x,
                                    scarfyData.pos.y,
                                    scarfyData.rec.width,
                                    scarfyData.rec.height
                                };

            if(CheckCollisionRecs(nebulaRec, scarfyRec)) isColliding = true;
           
        }

        // Iterate through nebulae, update their animations and position then draw them
        for(int i = 0; i < numberOfNebulae; i++)
        {
            nebulae[i] = UpdateAnimations(nebulae[i], deltaTime);
            nebulae[i].pos.x -= nebulaVelocity * deltaTime;            
            if(!isColliding) DrawTextureRec(nebula, nebulae[i].rec, nebulae[i].pos, nebulae[i].color);
        }
        // Update finish line
        finishLine -= nebulaVelocity * deltaTime;

        // Update scarfy position and animation
        if(isOnGround(scarfyData, windowDimensions[1])) { // If scarfy is on the ground            
            scarfyVelocity = 0; // Reset vertical velocity
            scarfyData = UpdateAnimations(scarfyData, deltaTime);
            if(IsKeyPressed(KEY_SPACE)) scarfyVelocity -= jumpStrength; // Jump
        }
        else {
            scarfyVelocity += gravity * deltaTime;
        }       
        scarfyData.pos.y += scarfyVelocity * deltaTime; // Update scarfy position based on velocity and deltaTime        

        if(isColliding) {
            // Handle collision
            DrawText("Game Over!", windowDimensions[0] / 2 - MeasureText("Game Over!", 75) / 2, windowDimensions[1] / 2 - 75 / 2, 75, RED);
        }
        else if(scarfyData.pos.x >= finishLine) {
            DrawText("You Win!", windowDimensions[0] / 2 - MeasureText("You Win!", 75) / 2, windowDimensions[1] / 2 - 75 / 2, 75, GREEN);
        }
        else{
            // Draw scarfy
            DrawTextureRec(scarfy, scarfyData.rec, scarfyData.pos, scarfyData.color);
        }        

        // End drawing
        EndDrawing();
    }

    // De-Initialization
    UnloadTexture(background);
    UnloadTexture(midground);
    UnloadTexture(foreground);
    UnloadTexture(nebula);
    UnloadTexture(scarfy);

    CloseWindow();
}