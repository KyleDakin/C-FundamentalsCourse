#include "Character.h"

Character::Character(int winWidth, int winHeight)
{
    // Constructor implementation
    screenPos = {
        static_cast<float>(winWidth) / 2.0f - scale * (0.5f * width),
        static_cast<float>(winHeight) / 2.0f - scale * (0.5f * height)
    };
    width = static_cast<float>(idleTexture.width) / maxFrames;
    height = static_cast<float>(idleTexture.height);
}

void Character::Tick(float deltaTime)
{
    BaseCharacter::Tick(deltaTime);

    Vector2 direction{};
    if (IsKeyDown(KEY_A))
        direction.x -= 1.0f;
    if (IsKeyDown(KEY_D))
        direction.x += 1.0f;
    if (IsKeyDown(KEY_W))
        direction.y -= 1.0f;
    if (IsKeyDown(KEY_S))
        direction.y += 1.0f;

    if (Vector2Length(direction) > 0.0f)
    {
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(direction), speed));
        texture = runningTexture;
        if (direction.x != 0.0f)
            rightLeft = direction.x;
    }
    else texture = idleTexture;

}