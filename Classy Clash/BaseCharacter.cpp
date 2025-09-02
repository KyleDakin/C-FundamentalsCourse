#include "BaseCharacter.h"

BaseCharacter::BaseCharacter()
{
    // Constructor implementation
}

Rectangle BaseCharacter::GetCollisionRec()
{
    return Rectangle{ screenPos.x, screenPos.y, 0,0 };
}

void BaseCharacter::UndoMovement()
{
    worldPos = worldPosLastFrame;
}
