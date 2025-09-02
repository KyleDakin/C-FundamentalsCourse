#include "raylib.h"
#include "raymath.h"
#include "Character.h"
#include "Prop.h"
#include "Enemy.h"
#include <string>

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
    Character player {
        LoadTexture("characters/knight_idle_spritesheet.png"),
        LoadTexture("characters/knight_run_spritesheet.png"),
        screenDimensions[0],
        screenDimensions[1]
    };

    // Goblin
    Enemy goblin {
        LoadTexture("characters/goblin_idle_spritesheet.png"),
        LoadTexture("characters/goblin_run_spritesheet.png")
    };

    // Slime
    Enemy slime {
        LoadTexture("characters/slime_idle_spritesheet.png"),
        LoadTexture("characters/slime_run_spritesheet.png")
    };

    Enemy* enemies[]{&goblin, &slime, &goblin, &slime, &goblin, &slime, &goblin, &slime, &goblin, &slime};
    for (Enemy* enemy : enemies)
    {
        enemy->SetSpawnPosition({static_cast<float>(GetRandomValue(0, mapTexture.width)), static_cast<float>(GetRandomValue(0, mapTexture.height))});
        enemy->SetTarget(&player);
    }

    // Props
    Prop props[4] = {
        Prop(LoadTexture("nature_tileset/bush.png"), {300.0f, 300.0f}),
        Prop(LoadTexture("nature_tileset/log.png"), {800.0f, 300.0f}),
        Prop(LoadTexture("nature_tileset/rock.png"), {300.0f, 800.0f}),
        Prop(LoadTexture("nature_tileset/sign.png"), {800.0f, 800.0f})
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
        for (Enemy* enemy : enemies)
        {
            enemy->Tick(deltaTime);
        }

        // Keep player in bounds of map
        if( player.GetWorldPosition().x < 0.0f ||
            player.GetWorldPosition().y < 0.0f || 
            player.GetWorldPosition().x + screenDimensions[0] > mapTexture.width * mapScale ||
            player.GetWorldPosition().y + screenDimensions[1] > mapTexture.height * mapScale )
        {
            player.UndoMovement();
        }

        Vector2 playerPos = player.GetWorldPosition();
        for (Prop prop : props)
        {
            prop.Draw(playerPos);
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

        if(player.IsAlive()){
            std::string playerHealth = "Health: ";
            playerHealth.append(std::to_string(player.GetHealth()), 0, 5);
            DrawText(playerHealth.c_str(), 10, 10, 20, BLACK);
        }else{
            DrawText("You Died!", screenDimensions[0] / 2 - MeasureText("You Died!", 40) / 2, screenDimensions[1] / 2 - 20, 40, RED);
            EndDrawing();
            continue;
        }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            for (Enemy* enemy : enemies)
            {
                if (CheckCollisionRecs(player.GetWeaponCollisionRec(), enemy->GetCollisionRec()))
                {
                    enemy->Die();
                }
            }
        }

        EndDrawing();
    }

    UnloadTexture(mapTexture);
    CloseWindow();
}