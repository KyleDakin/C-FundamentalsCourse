#include "Enemy.h"

Enemy::Enemy(Texture2D idleTexture, Texture2D runningTexture) : idleTexture(idleTexture), runningTexture(runningTexture)
{
    width = static_cast<float>(idleTexture.width) / maxFrames;
    height = static_cast<float>(idleTexture.height);
}

void Enemy::Tick(float deltaTime)
{
    Vector2 direction{0.0f, 0.0f};    

    if (Vector2Length(direction) > 0.0f)
    {
        worldPosLastFrame = worldPos;
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(direction), speed));
        texture = runningTexture;
        if (direction.x != 0.0f)
            rightLeft = direction.x;
    }
    else texture = idleTexture;

    // Update animation frame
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

Vector2 Enemy::GetWorldPosition() const
{
    return worldPos;
}

Rectangle Enemy::GetCollisionRec()
{
    return Rectangle{ worldPos.x, worldPos.y, static_cast<float>(idleTexture.width), static_cast<float>(idleTexture.height) };
}

void Enemy::UndoMovement()
{
    worldPos = screenPos;
}
