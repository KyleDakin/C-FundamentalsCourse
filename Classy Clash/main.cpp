#include "raylib.h"

int main() {

    const int screenDimensions[] = {384, 384};

    InitWindow(screenDimensions[0], screenDimensions[1], "Classy Clash");
    SetTargetFPS(60);

    // Environment textures
    Texture2D texture = LoadTexture("nature_tileset/OpenWorldMap24x24.png");

    // Character textures
    Texture2D playerTexture = LoadTexture("characters/knight_idle_spritesheet.png");
    // Enemy textures
    Texture2D goblinTexture = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture2D slimeTexture = LoadTexture("characters/slime_idle_spritesheet.png");

    while (!WindowShouldClose()) {
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureEx(texture, (Vector2){0, 0}, 0.0f, 4.0f, WHITE);
        EndDrawing();
    }

    UnloadTexture(texture);
    UnloadTexture(playerTexture);
    UnloadTexture(goblinTexture);
    UnloadTexture(slimeTexture);
    CloseWindow();
}