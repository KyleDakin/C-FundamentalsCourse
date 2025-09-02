#include "Enemy.h"

Enemy::Enemy(Texture2D idleTexture, Texture2D runningTexture, Vector2 spawnPosition)
{
    texture = idleTexture;
    idle = idleTexture;
    running = runningTexture;
    worldPos = spawnPosition;
    width = static_cast<float>(idleTexture.width) / maxFrames;
    height = static_cast<float>(idleTexture.height);
    speed = 3.5f;
}

void Enemy::Tick(float deltaTime)
{
    if (!IsAlive())
        return;

    velocity = Vector2Subtract(target->GetScreenPosition(), GetScreenPosition());
    BaseCharacter::Tick(deltaTime);

    if (CheckCollisionRecs(GetCollisionRec(), target->GetCollisionRec()))
    {
        Attack(deltaTime);
    }
}

Vector2 Enemy::GetScreenPosition()
{
    return Vector2Subtract(worldPos, target->GetWorldPosition());
}

void Enemy::Attack(float deltaTime)
{
    if (target && target->IsAlive())
    {
        target->TakeDamage(damagePerSecond * deltaTime);
    }
}
