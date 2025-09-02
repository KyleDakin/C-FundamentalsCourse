#include "Character.h"

Character::Character(Texture2D idleTexture, Texture2D runningTexture)
    : idleTexture(idleTexture), runningTexture(runningTexture)
{
    // Constructor implementation
    idleTexture = idleTexture;
    runningTexture = runningTexture;
    width = (float)idleTexture.width / maxFrames;
    height = (float)idleTexture.height;
}

void Character::SetScreenPosition(int winWidth, int winHeight)
{
    screenPos = {
        (float)winWidth / 2.0f - 4.0f * (0.5f * width),
        (float)winHeight / 2.0f - 4.0f * (0.5f * height)};
}

void Character::Tick(float deltaTime)
{

    Vector2 direction{0.0f, 0.0f};
    if (IsKeyDown(KEY_A))
        direction.x -= 1.0f;
    if (IsKeyDown(KEY_D))
        direction.x += 1.0f;
    if (IsKeyDown(KEY_W))
        direction.y -= 1.0f;
    if (IsKeyDown(KEY_S))
        direction.y += 1.0f;

    if (Vector2Length(direction) > 0.0f)
    {
        worldPosLastFrame = worldPos;
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(direction), speed));
        texture = runningTexture;
        if (direction.x != 0.0f)
            rightLeft = direction.x;
    }
    else
    {
        texture = idleTexture;
    }

    // Update animation frame
    runningTime += deltaTime;
    if (runningTime >= updateTime)
    {
        runningTime = 0.0f;
        frame++;
        if (frame >= maxFrames)
            frame = 0;
    }

    // Draw player
    Rectangle source = {frame * width, 0, rightLeft * width, height};
    Rectangle dest = {screenPos.x, screenPos.y, 4.0f * width, 4.0f * height}; // x, y, width, height
    DrawTexturePro(texture, source, dest, Vector2{}, 0.0f, WHITE); // texture, source, dest, origin, rotation, tint
}

void Character::UndoMovement()
{
    worldPos = worldPosLastFrame;
}