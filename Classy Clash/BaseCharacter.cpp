#include "BaseCharacter.h"

BaseCharacter::BaseCharacter()
{
    // Constructor implementation
}

Rectangle BaseCharacter::GetCollisionRec()
{
    return Rectangle{ screenPos.x, screenPos.y, width * scale, height * scale };
}

void BaseCharacter::UndoMovement()
{
    worldPos = worldPosLastFrame;
}

void BaseCharacter::Tick(float deltaTime)
{
    worldPosLastFrame = worldPos;

    // Update character position and animation
    runningTime += deltaTime;
    if (runningTime >= updateTime)
    {
        runningTime = 0.0f;
        frame++;
        if (frame >= maxFrames)
            frame = 0;
    }

    // Draw enemy
    Rectangle source = {frame * width, 0, rightLeft * width, height};
    Rectangle dest = {screenPos.x, screenPos.y, scale * width, scale * height}; // x, y, width, height
    DrawTexturePro(texture, source, dest, Vector2{}, 0.0f, WHITE); // texture, source, dest, origin, rotation, tint
}
