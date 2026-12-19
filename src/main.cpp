// Squadfire — prototype: one player moves (WASD), aims with the mouse and shoots (left click).
// Walls block movement and bullets. Placeholder shapes until Meshy-made models land.

#include <raylib.h>
#include <raymath.h>

#include <algorithm>
#include <vector>

namespace {

constexpr int kScreenW = 1280;
constexpr int kScreenH = 720;
constexpr float kPlayerRadius = 18.0f;
constexpr float kPlayerSpeed = 260.0f;
constexpr float kBulletSpeed = 720.0f;
constexpr float kBulletRadius = 5.0f;
constexpr float kFireCooldown = 0.18f;

struct Bullet {
    Vector2 pos;
    Vector2 vel;
    bool alive = true;
};

bool CircleHitsAnyWall(Vector2 c, float r, const std::vector<Rectangle>& walls) {
    return std::any_of(walls.begin(), walls.end(),
                       [&](const Rectangle& w) { return CheckCollisionCircleRec(c, r, w); });
}

}  // namespace

int main() {
    InitWindow(kScreenW, kScreenH, "Squadfire (prototype)");
    SetTargetFPS(60);

    const std::vector<Rectangle> walls = {
        {0, 0, kScreenW, 20}, {0, kScreenH - 20, kScreenW, 20},
        {0, 0, 20, kScreenH}, {kScreenW - 20, 0, 20, kScreenH},
        {420, 180, 60, 360},  {800, 180, 60, 360},
        {560, 330, 160, 60},
    };

    Vector2 player = {200, kScreenH / 2.0f};
    std::vector<Bullet> bullets;
    float cooldown = 0.0f;

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();

        Vector2 dir = {0, 0};
        if (IsKeyDown(KEY_W)) dir.y -= 1;
        if (IsKeyDown(KEY_S)) dir.y += 1;
        if (IsKeyDown(KEY_A)) dir.x -= 1;
        if (IsKeyDown(KEY_D)) dir.x += 1;
        if (Vector2Length(dir) > 0) dir = Vector2Normalize(dir);

        // Move per axis so the player slides along walls.
        Vector2 next = {player.x + dir.x * kPlayerSpeed * dt, player.y};
        if (!CircleHitsAnyWall(next, kPlayerRadius, walls)) player = next;
        next = {player.x, player.y + dir.y * kPlayerSpeed * dt};
        if (!CircleHitsAnyWall(next, kPlayerRadius, walls)) player = next;

        const Vector2 aim = Vector2Normalize(Vector2Subtract(GetMousePosition(), player));
        cooldown -= dt;
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && cooldown <= 0.0f) {
            bullets.push_back({Vector2Add(player, Vector2Scale(aim, kPlayerRadius + 6)),
                               Vector2Scale(aim, kBulletSpeed)});
            cooldown = kFireCooldown;
        }

        for (auto& b : bullets) {
            b.pos = Vector2Add(b.pos, Vector2Scale(b.vel, dt));
            if (CircleHitsAnyWall(b.pos, kBulletRadius, walls)) b.alive = false;
        }
        std::erase_if(bullets, [](const Bullet& b) { return !b.alive; });

        BeginDrawing();
        ClearBackground({34, 40, 49, 255});
        for (const auto& w : walls) DrawRectangleRec(w, {57, 62, 70, 255});
        for (const auto& b : bullets) DrawCircleV(b.pos, kBulletRadius, {255, 211, 105, 255});
        DrawCircleV(player, kPlayerRadius, {0, 173, 181, 255});
        DrawLineEx(player, Vector2Add(player, Vector2Scale(aim, kPlayerRadius + 14)), 6,
                   {238, 238, 238, 255});
        DrawText("WASD move  |  mouse aim  |  LMB shoot", 32, 32, 20, {200, 200, 200, 255});
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
