#include "BaseCharacter.h"

class Enemy : public BaseCharacter
{
public:
    Enemy(Texture2D idleTexture, Texture2D runningTexture, Vector2 spawnPosition);

private:
    Texture2D texture{};
    Texture2D idleTexture{};
    Texture2D runningTexture{};
    Vector2 worldPos{};
    Vector2 screenPos{};
    Vector2 worldPosLastFrame{};
    float rightLeft = 1.f;
    float speed = 100.0f;
};