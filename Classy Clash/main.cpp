#include "raylib.h"
#include "raymath.h"

class Character
{
public:
    Character() = default;
    Vector2 GetWorldPosition() const { return worldPos; }
    void SetWorldPosition(Vector2 pos) { worldPos = pos; }
    void SetScreenPosition(int winWidth, int winHeight);
    void Tick(float deltaTime);

private:
    Texture2D texture{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D idleTexture{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D runningTexture{LoadTexture("characters/knight_run_spritesheet.png")};

    Vector2 screenPos{};
    Vector2 worldPos{};

    const float speed = 4.0f;
    float rightLeft = 1.f; // 1.f for right, -1.f for left

    // Animation variables
    const int maxFrames = 6;
    const float updateTime = 1.f / 12.f;
    float runningTime = 0.0f;
    int frame = 0;
};

void Character::SetScreenPosition(int winWidth, int winHeight)
{
    screenPos = {
        (float)winWidth / 2.0f - 4.0f * (0.5f * (float)texture.width / 6.0f),
        (float)winHeight / 2.0f - 4.0f * (0.5f * (float)texture.height)};
}

void Character::Tick(float deltaTime)
{

    Vector2 direction{0.0f, 0.0f};
    if (IsKeyDown(KEY_A))
        direction.x -= 1.0f;
    if (IsKeyDown(KEY_D))
        direction.x += 1.0f;
    if (IsKeyDown(KEY_W))
        direction.y -= 1.0f;
    if (IsKeyDown(KEY_S))
        direction.y += 1.0f;

    if (Vector2Length(direction) > 0.0f)
    {
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(direction), speed));
        texture = runningTexture;
        if (direction.x != 0.0f)
            rightLeft = direction.x;
    }
    else
    {
        texture = idleTexture;
    }

    // Update animation frame
    runningTime += deltaTime;
    if (runningTime >= updateTime)
    {
        runningTime = 0.0f;
        frame++;
        if (frame >= maxFrames)
            frame = 0;
    }

    // Draw player
    Rectangle source = {frame * (float)texture.width / 6.0f, 0, rightLeft * (float)texture.width / 6.0f, (float)texture.height};
    Rectangle dest = {screenPos.x, screenPos.y, 4.0f * (float)texture.width / 6.0f, 4.0f * (float)texture.height}; // x, y, width, height
    DrawTexturePro(texture, source, dest, Vector2{}, 0.0f, WHITE); // texture, source, dest, origin, rotation, tint
}

int main()
{

    const int screenDimensions[] = {384, 384};

    InitWindow(screenDimensions[0], screenDimensions[1], "Classy Clash");
    SetTargetFPS(60);

    // Environment variables
    Texture2D mapTexture = LoadTexture("nature_tileset/OpenWorldMap24x24.png");
    Vector2 envPosition{0.0f, 0.0f};

    // Character variables
    Character player;
    Texture2D knightIdleTexture = LoadTexture("characters/knight_idle_spritesheet.png");
    Texture2D knightRunningTexture = LoadTexture("characters/knight_run_spritesheet.png");
    player.SetScreenPosition(screenDimensions[0], screenDimensions[1]);   

    // Enemy variables
    Character goblin;
    Character slime;
    Texture2D goblinIdleTexture = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture2D goblinRunningTexture = LoadTexture("characters/goblin_run_spritesheet.png");
    Texture2D slimeIdleTexture = LoadTexture("characters/slime_idle_spritesheet.png");
    Texture2D slimeRunningTexture = LoadTexture("characters/slime_run_spritesheet.png");

    while (!WindowShouldClose())
    {

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw map
        envPosition = Vector2Scale(player.GetWorldPosition(), -1.0f);
        DrawTextureEx(mapTexture, envPosition, 0.0f, 4.0f, WHITE);

        // Get delta time
        float deltaTime = GetFrameTime();
        player.Tick(deltaTime);
        goblin.Tick(deltaTime);
        slime.Tick(deltaTime);

        EndDrawing();
    }

    UnloadTexture(mapTexture);

    UnloadTexture(knightIdleTexture);
    UnloadTexture(knightRunningTexture);

    UnloadTexture(goblinIdleTexture);
    UnloadTexture(goblinRunningTexture);

    UnloadTexture(slimeIdleTexture);
    UnloadTexture(slimeRunningTexture);

    CloseWindow();
}