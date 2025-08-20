#include "raylib.h"

int main(){
    
    int width = 750; // Example variable
    int height = 500; // Example variable

    /*
    float root_beer = 1.99f; // C-style initialisation
    double cheese_burger{5.99}; // Braced initialisation
    bool shouldHaveLunch{};

    bool equal{4 == 9}; False
    bool notEqual{4 != 9}; True
    bool less{4 < 9}; True
    bool greater{4 > 9}; False
    bool lessEqual{4 <= 9}; True
    bool greaterEqual{4 >= 9}; False
    */

    InitWindow(width, height, "Axe Game"); //width, height, title
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing(); // Start drawing
        ClearBackground(PURPLE);
        //DrawText("Welcome to Axe Game!", 250, 250, 20, BLACK); // PosX, PosY, FontSize, Text Colour
        DrawCircle(375, 250, 100, BLACK); // CentreX, CentreY, Radius, Colour
        EndDrawing(); // End drawing
    }

    CloseWindow();
    return 0;
}