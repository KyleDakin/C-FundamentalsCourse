#ifndef CHARACTER_H
#define CHARACTER_H

#include "BaseCharacter.h"

class Character : public BaseCharacter
{
public:
    Character(Texture2D idleTexture, Texture2D runningTexture, int winWidth, int winHeight);
    virtual void Tick(float deltaTime) override;
    Vector2 GetScreenPosition() override;

private:
    int winWidth{};
    int winHeight{};
};

#endif // CHARACTER_H