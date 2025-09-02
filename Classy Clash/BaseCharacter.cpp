#include "BaseCharacter.h"

BaseCharacter::BaseCharacter()
{
    // Constructor implementation
}

Rectangle BaseCharacter::GetCollisionRec()
{
    return Rectangle{ GetScreenPosition().x, GetScreenPosition().y, width * scale, height * scale };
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

    if (Vector2Length(velocity) != 0.0f)
    {
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(velocity), speed));
        rightLeft = velocity.x < 0.f ? -1.f : 1.f;
        texture = running;
    }
    else texture = idle;
    velocity = {};

    Rectangle source = {frame * width, 0, rightLeft * width, height};
    Rectangle dest = {GetScreenPosition().x, GetScreenPosition().y, scale * width, scale * height}; // x, y, width, height
    DrawTexturePro(texture, source, dest, Vector2{}, 0.0f, WHITE); // texture, source, dest, origin, rotation, tint

}
