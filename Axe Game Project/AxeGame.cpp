#include "raylib.h"

int main(){
    InitWindow(800, 600, "Axe Game"); //width, height, title
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Welcome to Axe Game!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }


    CloseWindow();
    return 0;
}