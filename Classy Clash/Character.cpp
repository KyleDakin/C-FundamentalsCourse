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
    if (!IsAlive())return;

    if (IsKeyDown(KEY_A))
        velocity.x -= 1.0f;
    if (IsKeyDown(KEY_D))
        velocity.x += 1.0f;
    if (IsKeyDown(KEY_W))
        velocity.y -= 1.0f;
    if (IsKeyDown(KEY_S))
        velocity.y += 1.0f;
        
    BaseCharacter::Tick(deltaTime);

    Vector2 origin{};
    Vector2 offset{};
    float rotation{};
    if(rightLeft > 0.0f){
        origin = {0.f, weapon.height * scale};
        offset = {35.f, 55.f};
        weaponCollisionRec = {
            GetScreenPosition().x + offset.x,
            GetScreenPosition().y + offset.y - weapon.height * scale,
            weapon.width * scale,
            weapon.height * scale
        };
        rotation = (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) ? 35.0f : 0;

    }else{
        origin = {weapon.width * scale, weapon.height * scale};
        offset = {25.f, 55.f};
        weaponCollisionRec = {
            GetScreenPosition().x + offset.x - weapon.width * scale,
            GetScreenPosition().y + offset.y - weapon.height * scale,
            weapon.width * scale,
            weapon.height * scale
        };
        rotation = (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) ? -35.0f : 0;
    }

    // Draw weapon
    Rectangle source = {0.f, 0.f, weapon.width * rightLeft, static_cast<float>(weapon.height)};
    Rectangle dest = {GetScreenPosition().x + offset.x, GetScreenPosition().y + offset.y, weapon.width * scale, weapon.height * scale};
    DrawTexturePro(weapon, source, dest, origin, rotation, WHITE);

    DrawRectangleLines(weaponCollisionRec.x, weaponCollisionRec.y, weaponCollisionRec.width, weaponCollisionRec.height, RED);

    if(health <= 0.0f)
    {
        Die();
    }
}

Vector2 Character::GetScreenPosition()
{
    return Vector2{
        static_cast<float>(winWidth) / 2.0f - scale * (0.5f * width),
        static_cast<float>(winHeight) / 2.0f - scale * (0.5f * height)
    };
}