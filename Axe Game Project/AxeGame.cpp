#include "raylib.h"

int main(){
    
    int width = 350; // Example variable
    int height = 250; // Example variable

    /*float root_beer = 1.99f;
    double cheese_burger{5.99};Braced initialisation
    bool shouldHaveLunch{};*/

    InitWindow(width, height, "Axe Game"); //width, height, title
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