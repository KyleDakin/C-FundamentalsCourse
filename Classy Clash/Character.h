#include "BaseCharacter.h"

class Character : public BaseCharacter
{
public:
    Character(Texture2D idleTexture, Texture2D runningTexture, int winWidth, int winHeight);
    Vector2 GetWorldPosition() const { return worldPos; }
    Rectangle GetCollisionRec();

    void Tick(float deltaTime);
    void UndoMovement();

private:
    Texture2D texture{};
    Texture2D idleTexture{};
    Texture2D runningTexture{};

    Vector2 screenPos{};
    Vector2 worldPos{};
    Vector2 worldPosLastFrame{};

    float speed = 4.0f;
    float rightLeft = 1.f; // 1.f for right, -1.f for left

    // Animation variables
    int maxFrames = 6;
    float updateTime = 1.f / 12.f;
    float runningTime = 0.0f;
    int frame = 0;
    float width = 0.0f;
    float height = 0.0f;
    float scale = 4.0f;
};