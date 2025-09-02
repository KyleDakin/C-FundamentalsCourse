#include "BaseCharacter.h"

BaseCharacter::BaseCharacter()
{
    // Constructor implementation
}

Vector2 BaseCharacter::GetWorldPosition()
{
    return worldPos;
}

Rectangle BaseCharacter::GetCollisionRec()
{
    return Rectangle{ screenPos.x, screenPos.y, 0,0 };
}

void BaseCharacter::UndoMovement()
{
    worldPos = worldPosLastFrame;
}
