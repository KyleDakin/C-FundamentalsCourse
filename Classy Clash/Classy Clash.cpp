#include "raylib.h"

int main() {
    InitWindow(800, 600, "Classy Clash");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Welcome to Classy Clash!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();
}