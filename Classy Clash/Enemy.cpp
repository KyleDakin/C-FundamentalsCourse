#include "Enemy.h"

Enemy::Enemy(Texture2D idleTexture, Texture2D runningTexture, Vector2 spawnPosition)
{
    texture = idleTexture;
    idleTexture = idleTexture;
    runningTexture = runningTexture;
    worldPos = spawnPosition;
    width = static_cast<float>(idleTexture.width) / maxFrames;
    height = static_cast<float>(idleTexture.height);
    speed = 3.5f;
}

void Enemy::Tick(float deltaTime)
{
    Vector2 toTarget = Vector2Subtract(target->GetScreenPosition(), screenPos);
    worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(toTarget), speed));
    screenPos = Vector2Subtract(worldPos, target->GetWorldPosition());

    BaseCharacter::Tick(deltaTime);
}
