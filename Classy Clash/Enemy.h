#ifndef ENEMY_H
#define ENEMY_H

#include "BaseCharacter.h"
#include "Character.h"

class Enemy : public BaseCharacter
{
public:
    Enemy(Texture2D idleTexture, Texture2D runningTexture);
    virtual void Tick(float deltaTime) override;
    void SetTarget(Character* character) { target = character; }
    void Attack(float deltaTime);
    void SetSpawnPosition(Vector2 position) { worldPos = position; }

    Vector2 GetScreenPosition() override;

private:
    Character* target = nullptr;
    float damagePerSecond{10.0f};
    float radius{35.0f};
};

#endif // ENEMY_H