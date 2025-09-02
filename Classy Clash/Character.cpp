#include "Character.h"

Character::Character(Texture2D idleTexture, Texture2D runningTexture, int winWidth, int winHeight) : winWidth{winWidth}, winHeight{winHeight}
{
    // Constructor implementation
    texture = idleTexture;
    idle = idleTexture;
    running = runningTexture;

    width = static_cast<float>(idleTexture.width) / maxFrames;
    height = static_cast<float>(idleTexture.height);
}

void Character::Tick(float deltaTime)
{
    if (IsKeyDown(KEY_A))
        velocity.x -= 1.0f;
    if (IsKeyDown(KEY_D))
        velocity.x += 1.0f;
    if (IsKeyDown(KEY_W))
        velocity.y -= 1.0f;
    if (IsKeyDown(KEY_S))
        velocity.y += 1.0f;
        
    BaseCharacter::Tick(deltaTime);
}

Vector2 Character::GetScreenPosition()
{
    return Vector2{
        static_cast<float>(winWidth) / 2.0f - scale * (0.5f * width),
        static_cast<float>(winHeight) / 2.0f - scale * (0.5f * height)
    };
}