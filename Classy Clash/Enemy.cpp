#include "Enemy.h"

Enemy::Enemy(Texture2D idleTexture, Texture2D runningTexture) : idleTexture(idleTexture), runningTexture(runningTexture)
{
}

Vector2 Enemy::GetWorldPosition() const
{
    return worldPos;
}
