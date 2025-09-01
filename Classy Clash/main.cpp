#include "raylib.h"
#include "raymath.h"

int main() {

    const int screenDimensions[] = {384, 384};

    InitWindow(screenDimensions[0], screenDimensions[1], "Classy Clash");
    SetTargetFPS(60);

    // Environment variables
    Texture2D texture = LoadTexture("nature_tileset/OpenWorldMap24x24.png");
    Vector2 envPosition{0.0f, 0.0f};

    // Character variables
    Texture2D playerTexture = LoadTexture("characters/knight_idle_spritesheet.png");
    Vector2 playerPos = {
            (float)screenDimensions[0]/2.0f - 4.0f * (0.5f * (float)playerTexture.width/6.0f),
            (float)screenDimensions[1]/2.0f - 4.0f * (0.5f * (float)playerTexture.height)    
        };
    float playerSpeed = 4.0f;

    // Enemy variables
    Texture2D goblinTexture = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture2D slimeTexture = LoadTexture("characters/slime_idle_spritesheet.png");

    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(RAYWHITE);

        Vector2 direction{0.0f, 0.0f};

        if (IsKeyDown(KEY_A))direction.x -= 1.0f;
        if (IsKeyDown(KEY_D))direction.x += 1.0f;
        if (IsKeyDown(KEY_W))direction.y -= 1.0f;
        if (IsKeyDown(KEY_S))direction.y += 1.0f;

        if(Vector2Length(direction) > 0.0f) {
            envPosition = Vector2Subtract(envPosition, Vector2Scale(Vector2Normalize(direction), playerSpeed));
        }

        // Draw map
        DrawTextureEx(texture, envPosition, 0.0f, 4.0f, WHITE);

        // Draw player
        Rectangle source = { 0, 0, (float)playerTexture.width / 6.0f, (float)playerTexture.height };
        Rectangle dest = { playerPos.x, playerPos.y, 4.0f * (float)playerTexture.width / 6.0f, 4.0f * (float)playerTexture.height }; // x, y, width, height
        DrawTexturePro(playerTexture, source, dest, Vector2{}, 0.0f, WHITE); // texture, source, dest, origin, rotation, tint

        EndDrawing();
    }

    UnloadTexture(texture);
    UnloadTexture(playerTexture);
    UnloadTexture(goblinTexture);
    UnloadTexture(slimeTexture);
    CloseWindow();
}