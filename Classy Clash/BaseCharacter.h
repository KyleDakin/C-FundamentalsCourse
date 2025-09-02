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
    bool IsAlive() { return isAlive; };
    void Die() { isAlive = false; };

    virtual void Tick(float deltaTime);
    virtual Vector2 GetScreenPosition() = 0;

protected:
    Texture2D texture{};
    Texture2D idle{};
    Texture2D running{};

    Vector2 worldPos{};
    Vector2 worldPosLastFrame{};
    Vector2 velocity{};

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

private:
    bool isAlive = true;
};

#endif // BASE_CHARACTER_H