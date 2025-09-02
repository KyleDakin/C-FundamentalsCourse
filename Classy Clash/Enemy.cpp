#include "Enemy.h"

Enemy::Enemy(Texture2D idleTexture, Texture2D runningTexture)
{
    texture = idleTexture;
    idle = idleTexture;
    running = runningTexture;
    width = static_cast<float>(idleTexture.width) / maxFrames;
    height = static_cast<float>(idleTexture.height);
    speed = 2.0f;
}

void Enemy::Tick(float deltaTime)
{
    if (!IsAlive())
        return;

    velocity = Vector2Subtract(target->GetScreenPosition(), GetScreenPosition());
    if(Vector2Length(velocity) < radius)
        velocity = {};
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
