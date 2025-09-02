#ifndef CHARACTER_H
#define CHARACTER_H

#include "BaseCharacter.h"

class Character : public BaseCharacter
{
public:
    Character(Texture2D idleTexture, Texture2D runningTexture, int winWidth, int winHeight);
    virtual void Tick(float deltaTime) override;
    virtual Vector2 GetScreenPosition() override;
    Rectangle GetWeaponCollisionRec() { return weaponCollisionRec; }
    float GetHealth() const { return health; }
    void TakeDamage(float damage) { health -= damage; if (health <= 0.0f) Die(); }

private:
    int winWidth{};
    int winHeight{};
    Texture2D weapon{LoadTexture("characters/weapon_sword.png")};
    Rectangle weaponCollisionRec{};
    float health{100.0f};
};

#endif // CHARACTER_H