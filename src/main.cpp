#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <vector>

struct Tree { Vector3 position; float scale; };
struct Rock { Vector3 position; float scale; };

static bool PointIn(Vector2 p, Rectangle r) {
    return CheckCollisionPointRec(p, r);
}

int main() {
    const int screenW = 960;
    const int screenH = 544;
    InitWindow(screenW, screenH, "Pocket Wilds");
    SetTargetFPS(60);
#if !defined(PLATFORM_ANDROID)
    DisableCursor();
#endif

    Vector3 player = {0.0f, 1.0f, 0.0f};
    Vector3 velocity = {0.0f, 0.0f, 0.0f};
    float yaw = 0.0f;
    float pitch = 0.32f;
    bool grounded = true;

    Camera3D camera = {};
    camera.position = {0.0f, 5.0f, 9.0f};
    camera.target = player;
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    std::vector<Tree> trees;
    std::vector<Rock> rocks;
    for (int z = -9; z <= 9; ++z) {
        for (int x = -9; x <= 9; ++x) {
            if (((x*17 + z*31 + 500) % 7) == 0 && (std::abs(x) > 1 || std::abs(z) > 1)) {
                trees.push_back({{(float)x*4.0f, 0.0f, (float)z*4.0f},
                    0.8f + (float)((x-z+30)%4)*0.12f});
            }
            if (((x*11 + z*19 + 700) % 17) == 0) {
                rocks.push_back({{(float)x*4.0f+1.1f, 0.0f, (float)z*4.0f}, 0.5f});
            }
        }
    }

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Vector2 movement = {0.0f, 0.0f};
        bool jumpPressed = IsKeyPressed(KEY_SPACE);

        Rectangle left  = {28.0f, (float)screenH-132.0f, 58.0f, 58.0f};
        Rectangle right = {156.0f, (float)screenH-132.0f, 58.0f, 58.0f};
        Rectangle up    = {92.0f, (float)screenH-190.0f, 58.0f, 58.0f};
        Rectangle down  = {92.0f, (float)screenH-74.0f, 58.0f, 58.0f};
        Rectangle jump  = {(float)screenW-116.0f, (float)screenH-124.0f, 88.0f, 88.0f};

#if defined(PLATFORM_ANDROID)
        if (GetTouchPointCount() > 0) {
            Vector2 touch = GetTouchPosition(0);
            if (PointIn(touch, left)) movement.x -= 1.0f;
            if (PointIn(touch, right)) movement.x += 1.0f;
            if (PointIn(touch, up)) movement.y += 1.0f;
            if (PointIn(touch, down)) movement.y -= 1.0f;
            if (PointIn(touch, jump)) jumpPressed = true;
        }
#else
        if (IsKeyDown(KEY_A)) movement.x -= 1.0f;
        if (IsKeyDown(KEY_D)) movement.x += 1.0f;
        if (IsKeyDown(KEY_W)) movement.y += 1.0f;
        if (IsKeyDown(KEY_S)) movement.y -= 1.0f;
        Vector2 mouseDelta = GetMouseDelta();
        yaw -= mouseDelta.x*0.0035f;
        pitch = Clamp(pitch + mouseDelta.y*0.0025f, -0.15f, 0.85f);
#endif

        if (Vector2Length(movement) > 1.0f) movement = Vector2Normalize(movement);
        Vector3 forward = {sinf(yaw), 0.0f, -cosf(yaw)};
        Vector3 rightVector = {cosf(yaw), 0.0f, sinf(yaw)};
        Vector3 direction = Vector3Add(Vector3Scale(rightVector, movement.x),
                                       Vector3Scale(forward, movement.y));
        player.x += direction.x*5.0f*dt;
        player.z += direction.z*5.0f*dt;

        if (jumpPressed && grounded) {
            velocity.y = 6.2f;
            grounded = false;
        }
        velocity.y -= 16.0f*dt;
        player.y += velocity.y*dt;
        if (player.y < 1.0f) {
            player.y = 1.0f;
            velocity.y = 0.0f;
            grounded = true;
        }
        float terrainY = 0.12f*sinf(player.x*0.12f) + 0.10f*cosf(player.z*0.10f);
        if (grounded) player.y = 1.0f + terrainY;

        camera.target = player;
        Vector3 cameraOffset = {-sinf(yaw)*8.0f, 3.8f + pitch*2.0f, cosf(yaw)*8.0f};
        camera.position = Vector3Lerp(camera.position, Vector3Add(player, cameraOffset), 5.0f*dt);

        BeginDrawing();
        ClearBackground({135, 190, 225, 255});
        BeginMode3D(camera);

        DrawPlane({0.0f, -0.08f, 0.0f}, {220.0f, 220.0f}, {75, 145, 83, 255});
        for (int i = -5; i <= 5; ++i) {
            DrawCube({(float)i*24.0f, 1.2f, -52.0f}, 26.0f,
                     4.5f + (float)((i*i)%5), 18.0f, {92, 132, 91, 255});
        }
        DrawCube({0.0f, 0.01f, -8.0f}, 3.0f, 0.05f, 38.0f, {166, 145, 105, 255});
        DrawCube({19.0f, 0.0f, -9.0f}, 17.0f, 0.08f, 13.0f, {55, 145, 190, 255});

        for (const Tree &tree : trees) {
            float h = 3.2f*tree.scale;
            DrawCylinder({tree.position.x, h*0.28f, tree.position.z},
                         0.22f*tree.scale, 0.28f*tree.scale, h*0.55f, 8, {105, 72, 43, 255});
            DrawSphere({tree.position.x, h*0.83f, tree.position.z},
                       1.05f*tree.scale, {42, 119, 62, 255});
            DrawSphere({tree.position.x+0.35f*tree.scale, h*1.02f, tree.position.z},
                       0.72f*tree.scale, {55, 143, 72, 255});
        }
        for (const Rock &rock : rocks) {
            DrawSphere({rock.position.x, 0.45f, rock.position.z}, rock.scale, {117, 123, 125, 255});
        }

        DrawCube({-9.0f, 1.1f, -13.0f}, 5.0f, 2.2f, 4.2f, {174, 116, 72, 255});
        DrawCube({-9.0f, 2.55f, -13.0f}, 5.8f, 0.7f, 4.8f, {95, 54, 42, 255});
        DrawCube({-9.0f, 0.9f, -10.85f}, 0.9f, 1.7f, 0.08f, {80, 55, 38, 255});
        DrawCylinder({player.x, player.y-0.35f, player.z}, 0.34f, 0.30f, 0.9f, 10, {42, 83, 190, 255});
        DrawSphere({player.x, player.y+0.32f, player.z}, 0.28f, {232, 190, 145, 255});

        EndMode3D();

        DrawText("POCKET WILDS", 22, 18, 24, DARKBLUE);
        DrawText("Explore the valley", 24, 48, 18, DARKGRAY);
        DrawText(TextFormat("X %.1f   Z %.1f", player.x, player.z), 24, 72, 16, DARKGRAY);

#if defined(PLATFORM_ANDROID)
        auto drawButton = [](Rectangle r, const char *label) {
            DrawRectangleRounded(r, 0.22f, 8, Fade(DARKBLUE, 0.48f));
            DrawRectangleRoundedLines(r, 0.22f, 8, 2, Fade(WHITE, 0.8f));
            int textWidth = MeasureText(label, 25);
            DrawText(label, (int)(r.x+r.width/2-textWidth/2),
                     (int)(r.y+r.height/2-13), 25, WHITE);
        };
        drawButton(left, "<");
        drawButton(right, ">");
        drawButton(up, "^");
        drawButton(down, "v");
        drawButton(jump, "JUMP");
#else
        DrawText("WASD move | Mouse look | SPACE jump", 22, screenH-30, 18, DARKGRAY);
#endif
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
