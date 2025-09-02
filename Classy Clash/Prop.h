#include "raylib.h"
#include "raymath.h"

class Prop
{
public:
    Prop(Texture2D texture, Vector2 position);
    void Draw();

private:
    Texture2D texture{};
    Vector2 worldPos{};
};