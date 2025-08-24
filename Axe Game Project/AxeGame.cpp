#include "raylib.h"

int main(){
    
    //Window Dimensions
    int width = 750; // Example variable
    int height = 500; // Example variable

    //Circle Coordinates
    int CircleX = 100;
    int CircleY = 100;
    int CircleRadius = 25;

    //Axe Coordinates - Axe is the blue square
    int axeX = 375;
    int axeY = 250;
    int axeSize = 50;
    int direction = 5;

    //Collision detection
    bool isColliding = false;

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
        BeginDrawing(); 
        ClearBackground(PURPLE);

        //Game logic starts
        DrawCircle(CircleX, CircleY, CircleRadius, BLACK); // CentreX, CentreY, Radius, Colour
        DrawRectangle(axeX, axeY, axeSize, axeSize, BLUE); // PosX, PosY, Width, Height, Colour

        // Collision detection - variables for readability
        Vector2 circlePosition = {(float)CircleX, (float)CircleY};
        Rectangle axe = {(float)axeX, (float)axeY, (float)axeSize, (float)axeSize};

        isColliding = CheckCollisionCircleRec(circlePosition, CircleRadius, axe); // Vector2 centre, float radius, Rectangle rec

        if(isColliding) {
            DrawText("Game Over!", 100, 10, 100, BLACK); // PosX, PosY, FontSize, Text Colour
        }else {         
            axeY += direction;
            if(axeY <= 0 || axeY + axeSize >= height) {
                direction = -direction; // Reverse direction
            }

            if(IsKeyDown(KEY_A) && CircleX > CircleRadius) {
                CircleX -= 5; // Move left
            }

            if(IsKeyDown(KEY_D) && CircleX < width - CircleRadius) {
                CircleX += 5; // Move right
            }

            if(IsKeyDown(KEY_W) && CircleY > CircleRadius) {
                CircleY -= 5; // Move up
            }

            if(IsKeyDown(KEY_S) && CircleY < height - CircleRadius) {
                CircleY += 5; // Move down
            }        
        }
        //Game logic ends
        EndDrawing(); 
    }

    CloseWindow();
    return 0;
}