#include "raylib.h"
#include "raymath.h"

class Prop
{
public:
    Prop(Texture2D texture, Vector2 position);
    void Draw(Vector2 playerPos);
    Rectangle GetCollisionRec(Vector2 playerPos);

private:
    Texture2D texture{};
    Vector2 worldPos{};
    float scale = 4.0f;
};