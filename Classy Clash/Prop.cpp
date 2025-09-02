#include "Prop.h"

Prop::Prop(Texture2D texture, Vector2 worldPos) :
    texture(texture), worldPos(worldPos)
{
}

void Prop::Draw(Vector2 playerPos)
{
    Vector2 dest = Vector2Subtract(worldPos, playerPos);
    DrawTextureEx(texture, dest, 0.0f, scale, WHITE);
}
