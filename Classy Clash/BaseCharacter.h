#ifndef BASE_CHARACTER_H
#define BASE_CHARACTER_H

#include "raylib.h"
#include "raymath.h"

class BaseCharacter 
{
public:
    BaseCharacter();
    Vector2 GetWorldPosition() { return worldPos; };
    Rectangle GetCollisionRec();
    void UndoMovement();

    virtual void Tick(float deltaTime);

protected:
    Texture2D texture{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D idleTexture{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D runningTexture{LoadTexture("characters/knight_run_spritesheet.png")};

    Vector2 worldPos{};
    Vector2 screenPos{};
    Vector2 worldPosLastFrame{};

    float speed = 4.0f;
    float rightLeft = 1.f;

    // Animation variables
    int maxFrames = 6;
    float updateTime = 1.f / 12.f;
    float runningTime = 0.0f;
    int frame = 0;
    float width = 0.0f;
    float height = 0.0f;
    float scale = 4.0f;
};

#endif // BASE_CHARACTER_H