#ifndef CHARACTER_H
#define CHARACTER_H

#include "BaseCharacter.h"

class Character : public BaseCharacter
{
public:
    Character(int winWidth, int winHeight);
    virtual void Tick(float deltaTime) override;
    Vector2 GetScreenPosition() const { return screenPos; }

private:
    
};

#endif // CHARACTER_H