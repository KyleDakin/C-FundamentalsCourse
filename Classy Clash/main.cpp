#include "raylib.h"
#include "raymath.h"
#include "Character.h"

int main()
{
    const int screenDimensions[] = {384, 384};

    InitWindow(screenDimensions[0], screenDimensions[1], "Classy Clash");
    SetTargetFPS(60);

    // Environment variables
    Texture2D mapTexture = LoadTexture("nature_tileset/OpenWorldMap24x24.png");
    Vector2 envPosition{0.0f, 0.0f};

    // Character variables
    Texture2D knightIdleTexture = LoadTexture("characters/knight_idle_spritesheet.png");
    Texture2D knightRunningTexture = LoadTexture("characters/knight_run_spritesheet.png");
    Character player {knightIdleTexture, knightRunningTexture};
    player.SetScreenPosition(screenDimensions[0], screenDimensions[1]);   

    // Enemy variables
    Texture2D goblinIdleTexture = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture2D goblinRunningTexture = LoadTexture("characters/goblin_run_spritesheet.png");
    Texture2D slimeIdleTexture = LoadTexture("characters/slime_idle_spritesheet.png");
    Texture2D slimeRunningTexture = LoadTexture("characters/slime_run_spritesheet.png");
    Character goblin {goblinIdleTexture, goblinRunningTexture};
    Character slime {slimeIdleTexture, slimeRunningTexture};

    while (!WindowShouldClose())
    {

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw map
        envPosition = Vector2Scale(player.GetWorldPosition(), -1.0f);
        DrawTextureEx(mapTexture, envPosition, 0.0f, 4.0f, WHITE);

        // Get delta time
        float deltaTime = GetFrameTime();
        player.Tick(deltaTime);
        goblin.Tick(deltaTime);
        slime.Tick(deltaTime);

        EndDrawing();
    }

    UnloadTexture(mapTexture);

    UnloadTexture(knightIdleTexture);
    UnloadTexture(knightRunningTexture);

    UnloadTexture(goblinIdleTexture);
    UnloadTexture(goblinRunningTexture);

    UnloadTexture(slimeIdleTexture);
    UnloadTexture(slimeRunningTexture);

    CloseWindow();
}