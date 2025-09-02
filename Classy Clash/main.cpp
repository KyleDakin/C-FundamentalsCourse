#include "raylib.h"
#include "raymath.h"
#include "Character.h"
#include "Prop.h"
#include "Enemy.h"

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

    // Goblin
    Texture2D goblinIdleTexture = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture2D goblinRunningTexture = LoadTexture("characters/goblin_run_spritesheet.png");
    Enemy goblin {goblinIdleTexture, goblinRunningTexture, Vector2{}};

    // Slime
    Texture2D slimeIdleTexture = LoadTexture("characters/slime_idle_spritesheet.png");
    Texture2D slimeRunningTexture = LoadTexture("characters/slime_run_spritesheet.png");
    Enemy slime {slimeIdleTexture, slimeRunningTexture, Vector2{}};

    // Props
    Texture2D bushTexture = LoadTexture("nature_tileset/bush.png");
    Texture2D logTexture = LoadTexture("nature_tileset/log.png");
    Texture2D rockTexture = LoadTexture("nature_tileset/rock.png");
    Texture2D signTexture = LoadTexture("nature_tileset/sign.png");

    Prop props[4] = {
        Prop(bushTexture, {600.0f, 600.0f}),
        Prop(logTexture, {200.0f, 500.0f}),
        Prop(rockTexture, {300.0f, 400.0f}),
        Prop(signTexture, {400.0f, 200.0f})
    };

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
        goblin.Tick(deltaTime);
        slime.Tick(deltaTime); 

        Vector2 playerPos = player.GetWorldPosition();
        for (Prop prop : props)
        {
            prop.Draw(playerPos);
        }

        // Keep player in bounds of map
        if( player.GetWorldPosition().x < 0.0f ||
            player.GetWorldPosition().y < 0.0f || 
            player.GetWorldPosition().x + screenDimensions[0] > mapTexture.width * mapScale ||
            player.GetWorldPosition().y + screenDimensions[1] > mapTexture.height * mapScale )
        {
            player.UndoMovement();
        }

        // Player collision with props
        for (Prop prop : props)
        {
            if (CheckCollisionRecs(player.GetCollisionRec(), prop.GetCollisionRec(playerPos)))
            {
                player.UndoMovement();
                break; // Break out of the loop if a collision is detected because no point checking against more than one if we are already colliding
            }
        }

        EndDrawing();
    }

    UnloadTexture(mapTexture);

    UnloadTexture(knightIdleTexture);
    UnloadTexture(knightRunningTexture);

    UnloadTexture(bushTexture);
    UnloadTexture(logTexture);
    UnloadTexture(rockTexture);
    UnloadTexture(signTexture);

    UnloadTexture(goblinIdleTexture);
    UnloadTexture(goblinRunningTexture);

    UnloadTexture(slimeIdleTexture);
    UnloadTexture(slimeRunningTexture);

    CloseWindow();
}