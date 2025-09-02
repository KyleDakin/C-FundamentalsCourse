#ifndef BASE_CHARACTER_H
#define BASE_CHARACTER_H

#include "raylib.h"
#include "raymath.h"

class BaseCharacter 
{
public:
    BaseCharacter();
    virtual Vector2 GetWorldPosition() { return worldPos; };
    virtual Rectangle GetCollisionRec();
    virtual void UndoMovement();

protected:
    Texture2D texture{};
    Texture2D idleTexture{};
    Texture2D runningTexture{};
    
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