#include "raylib.h"
#include "raymath.h"

class Character{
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

        Vector2 screenPos;
        Vector2 worldPos;

        const float speed = 4.0f;
        float rightLeft = 1.f; // 1.f for right, -1.f for left

        // Animation variables
        const int maxFrames = 6;
        const float updateTime = 1.f / 12.f;
        float runningTime = 0.0f;
        int frame = 0;

};

void Character::SetScreenPosition(int winWidth, int winHeight) {
    screenPos = {
            (float)winWidth/2.0f - 4.0f * (0.5f * (float)texture.width/6.0f),
            (float)winHeight/2.0f - 4.0f * (0.5f * (float)texture.height) 
        };
}

void Character::Tick(float deltaTime) {

    Vector2 direction{0.0f, 0.0f};
    if (IsKeyDown(KEY_A))direction.x -= 1.0f;
    if (IsKeyDown(KEY_D))direction.x += 1.0f;
    if (IsKeyDown(KEY_W))direction.y -= 1.0f;
    if (IsKeyDown(KEY_S))direction.y += 1.0f;

    if(Vector2Length(direction) > 0.0f) {
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(direction), speed));
        texture = runningTexture;
        if(direction.x != 0.0f) rightLeft = direction.x;
    }else{
        texture = idleTexture;
    }

    // Update animation frame
    runningTime += deltaTime;
    if (runningTime >= updateTime) {
        runningTime = 0.0f;
        frame++;
        if (frame >= maxFrames) frame = 0;
    }
}

int main() {

    const int screenDimensions[] = {384, 384};

    InitWindow(screenDimensions[0], screenDimensions[1], "Classy Clash");
    SetTargetFPS(60);

    // Environment variables
    Texture2D texture = LoadTexture("nature_tileset/OpenWorldMap24x24.png");
    Vector2 envPosition{0.0f, 0.0f};

    // Character variables
    Character player;
    Texture2D playerTexture;
    Texture2D playerIdleTexture = LoadTexture("characters/knight_idle_spritesheet.png");
    Texture2D playerRunningTexture = LoadTexture("characters/knight_run_spritesheet.png");
    Vector2 playerPos = {
            (float)screenDimensions[0]/2.0f - 4.0f * (0.5f * (float)playerIdleTexture.width/6.0f),
            (float)screenDimensions[1]/2.0f - 4.0f * (0.5f * (float)playerIdleTexture.height)    
        };
    float rightLeft = 1.f; // 1.f for right, -1.f for left
    float playerSpeed = 4.0f;

    // Player animations
    const int maxFrames = 6;
    const float updateTime = 1.f / 12.f;
    float runningTime = 0.0f;
    int frame = 0;

    // Enemy variables
    Character goblin;
    Character slime;
    Texture2D goblinTexture = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture2D slimeTexture = LoadTexture("characters/slime_idle_spritesheet.png");

    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(RAYWHITE);

        Vector2 direction{0.0f, 0.0f};

        if (IsKeyDown(KEY_A))direction.x -= 1.0f;
        if (IsKeyDown(KEY_D))direction.x += 1.0f;
        if (IsKeyDown(KEY_W))direction.y -= 1.0f;
        if (IsKeyDown(KEY_S))direction.y += 1.0f;

        if(Vector2Length(direction) > 0.0f) {
            envPosition = Vector2Subtract(envPosition, Vector2Scale(Vector2Normalize(direction), playerSpeed));
            playerTexture = playerRunningTexture;
            if(direction.x != 0.0f) rightLeft = direction.x;
        }else{
            playerTexture = playerIdleTexture;
        }

        // Draw map
        DrawTextureEx(texture, envPosition, 0.0f, 4.0f, WHITE);

        // Update animation frame
        runningTime += GetFrameTime();
        if (runningTime >= updateTime) {
            runningTime = 0.0f;
            frame++;
            if (frame >= maxFrames) frame = 0;
        }

        // Draw player
        Rectangle source = { frame * (float)playerTexture.width / 6.0f, 0, rightLeft * (float)playerTexture.width / 6.0f, (float)playerTexture.height };
        Rectangle dest = { playerPos.x, playerPos.y, 4.0f * (float)playerTexture.width / 6.0f, 4.0f * (float)playerTexture.height }; // x, y, width, height
        DrawTexturePro(playerTexture, source, dest, Vector2{}, 0.0f, WHITE); // texture, source, dest, origin, rotation, tint

        EndDrawing();
    }

    UnloadTexture(texture);
    UnloadTexture(playerTexture);
    UnloadTexture(goblinTexture);
    UnloadTexture(slimeTexture);
    CloseWindow();
}