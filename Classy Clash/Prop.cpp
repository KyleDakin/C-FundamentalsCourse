#include "Prop.h"

Prop::Prop(Texture2D texture, Vector2 worldPos) :
    texture(texture), worldPos(worldPos)
{
}

void Prop::Draw()
{
    Rectangle source = {0, 0, static_cast<float>(texture.width), static_cast<float>(texture.height)};
    Rectangle dest = {worldPos.x, worldPos.y, texture.width, texture.height};
    DrawTexturePro(texture, source, dest, Vector2{}, 0.0f, WHITE);
}
