#include "raylib.h"
#include "raymath.h"
#include "Character.h"
#include "Prop.h"

int main()
{
    const int screenDimensions[] = {384, 384};

    InitWindow(screenDimensions[0], screenDimensions[1], "Classy Clash");
    SetTargetFPS(60);

    // Environment variables
    Texture2D mapTexture = LoadTexture("nature_tileset/OpenWorldMap24x24.png");
    Vector2 envPosition{0.0f, 0.0f};
    const float mapScale = 4.0f;

    // Knight
    Texture2D knightIdleTexture = LoadTexture("characters/knight_idle_spritesheet.png");
    Texture2D knightRunningTexture = LoadTexture("characters/knight_run_spritesheet.png");
    Character player {knightIdleTexture, knightRunningTexture, screenDimensions[0], screenDimensions[1]};

    // Sword
    Texture2D swordTexture = LoadTexture("characters/weapon_sword.png");
    Prop sword {swordTexture, {100.0f, 100.0f}};

    // Goblin
    Texture2D goblinIdleTexture = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture2D goblinRunningTexture = LoadTexture("characters/goblin_run_spritesheet.png");
    Character goblin {goblinIdleTexture, goblinRunningTexture, screenDimensions[0], screenDimensions[1]};

    // Slime
    Texture2D slimeIdleTexture = LoadTexture("characters/slime_idle_spritesheet.png");
    Texture2D slimeRunningTexture = LoadTexture("characters/slime_run_spritesheet.png");
    Character slime {slimeIdleTexture, slimeRunningTexture, screenDimensions[0], screenDimensions[1]};

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw map
        envPosition = Vector2Scale(player.GetWorldPosition(), -1.0f);
        DrawTextureEx(mapTexture, envPosition, 0.0f, mapScale, WHITE);

        // Get delta time
        float deltaTime = GetFrameTime();
        player.Tick(deltaTime);
        sword.Draw();
        //goblin.Tick(deltaTime);
        //slime.Tick(deltaTime);

        // Keep player in bounds of map
        if( player.GetWorldPosition().x < 0.0f ||
            player.GetWorldPosition().y < 0.0f || 
            player.GetWorldPosition().x + screenDimensions[0] > mapTexture.width * mapScale ||
            player.GetWorldPosition().y + screenDimensions[1] > mapTexture.height * mapScale )
        {
            player.UndoMovement();
        }

        EndDrawing();
    }

    UnloadTexture(mapTexture);

    UnloadTexture(knightIdleTexture);
    UnloadTexture(knightRunningTexture);

    UnloadTexture(swordTexture);

    UnloadTexture(goblinIdleTexture);
    UnloadTexture(goblinRunningTexture);

    UnloadTexture(slimeIdleTexture);
    UnloadTexture(slimeRunningTexture);

    CloseWindow();
}