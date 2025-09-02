#include "raylib.h"
#include "raymath.h"

class Enemy
{
public:
    Enemy(Texture2D idleTexture, Texture2D runningTexture);
    Vector2 GetWorldPosition() const;

private:
    Texture2D idleTexture{};
    Texture2D runningTexture{};
    Vector2 worldPos{};
    float speed = 100.0f;
};