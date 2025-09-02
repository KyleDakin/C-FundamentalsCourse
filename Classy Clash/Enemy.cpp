#include "Enemy.h"

Enemy::Enemy(Texture2D idleTexture, Texture2D runningTexture, Vector2 spawnPosition)
{
    texture = idleTexture;
    idleTexture = idleTexture;
    runningTexture = runningTexture;
    worldPos = spawnPosition;
    width = static_cast<float>(idleTexture.width) / maxFrames;
    height = static_cast<float>(idleTexture.height);
}

void Enemy::Tick(float deltaTime)
{
    screenPos = Vector2Subtract(worldPos, target->GetWorldPosition());
    BaseCharacter::Tick(deltaTime);
}
