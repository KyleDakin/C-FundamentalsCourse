#include "BaseCharacter.h"

class Enemy : public BaseCharacter
{
public:
    Enemy(Texture2D idleTexture, Texture2D runningTexture, Vector2 spawnPosition);
    virtual void Tick(float deltaTime) override;

private:
};