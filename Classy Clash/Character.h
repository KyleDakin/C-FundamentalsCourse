#include "raylib.h"
#include "raymath.h"

class Character
{
public:
    Character(Texture2D idleTexture, Texture2D runningTexture);
    Vector2 GetWorldPosition() const { return worldPos; }
    void SetWorldPosition(Vector2 pos) { worldPos = pos; }
    void SetScreenPosition(int winWidth, int winHeight);
    void Tick(float deltaTime);

private:
    Texture2D texture{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D idleTexture{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D runningTexture{LoadTexture("characters/knight_run_spritesheet.png")};

    Vector2 screenPos{};
    Vector2 worldPos{};

    float speed = 4.0f;
    float rightLeft = 1.f; // 1.f for right, -1.f for left

    // Animation variables
    int maxFrames = 6;
    float updateTime = 1.f / 12.f;
    float runningTime = 0.0f;
    int frame = 0;
    float width = 0.0f;
    float height = 0.0f;
};