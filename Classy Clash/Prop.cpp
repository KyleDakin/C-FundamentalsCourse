#include "Prop.h"

Prop::Prop(Texture2D texture, Vector2 worldPos) :
    texture(texture), worldPos(worldPos)
{
}

void Prop::Draw(Vector2 playerPos)
{
    Vector2 screenPos = Vector2Subtract(worldPos, playerPos);
    DrawTextureEx(texture, screenPos, 0.0f, scale, WHITE);
}

Rectangle Prop::GetCollisionRec(Vector2 playerPos)
{
    Vector2 screenPos = Vector2Subtract(worldPos, playerPos);
    return Rectangle{ screenPos.x, screenPos.y, texture.width * scale, texture.height * scale };
}
