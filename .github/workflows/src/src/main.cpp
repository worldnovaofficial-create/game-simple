#include "raymob.h"
#include <math.h>

void DrawTree(float x, float z)
{
    DrawCylinder(
        (Vector3){x, 0, z},
        0.2f, 0.2f, 1.5f, 8, BROWN
    );

    DrawSphere(
        (Vector3){x, 1.5f, z},
        0.9f, DARKGREEN
    );

    DrawSphere(
        (Vector3){x, 2.1f, z},
        0.6f, GREEN
    );
}

int main()
{
    InitWindow(1280, 720, "Pocket Wilds");
    SetTargetFPS(60);

    Vector3 player = {0, 0, 5};

    Camera3D camera = {0};
    camera.up = (Vector3){0, 1, 0};
    camera.fovy = 55;
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        float x = 0;
        float z = 0;

        if (IsKeyDown(KEY_W)) z -= 1;
        if (IsKeyDown(KEY_S)) z += 1;
        if (IsKeyDown(KEY_A)) x -= 1;
        if (IsKeyDown(KEY_D)) x += 1;

        if (GetTouchPointCount() > 0)
        {
            Vector2 t = GetTouchPosition(0);

            if (t.x < 150 && t.y > GetScreenHeight() - 200)
            {
                if (t.y < GetScreenHeight() - 130)
                    z -= 1;
                else if (t.y > GetScreenHeight() - 60)
                    z += 1;
                else if (t.x < 75)
                    x -= 1;
                else
                    x += 1;
            }
        }

        float length = sqrtf(x*x + z*z);

        if (length > 0)
        {
            player.x += x / length * 7 * dt;
            player.z += z / length * 7 * dt;
        }

        camera.position =
            (Vector3){player.x, 8, player.z + 12};

        camera.target =
            (Vector3){player.x, 1, player.z - 2};

        BeginDrawing();
        ClearBackground(SKYBLUE);

        BeginMode3D(camera);

        DrawPlane(
            (Vector3){0, -0.1f, 0},
            (Vector2){180, 180},
            (Color){92, 145, 78, 255}
        );

        DrawCube(
            (Vector3){0, 1.2f, -24},
            8, 2.4f, 7, BROWN
        );

        DrawCube(
            (Vector3){0, 2.8f, -24},
            9, 0.5f, 8, DARKBROWN
        );

        DrawCube(
            (Vector3){24, 0.05f, 8},
            18, 0.1f, 13, BLUE
        );

        for (int i = 0; i < 32; i++)
        {
            float a = i * 2.39996f;
            float r = 20 + (i % 5) * 6;

            float tx = cosf(a) * r;
            float tz = sinf(a) * r;

            DrawTree(tx, tz);
        }

        for (int i = 0; i < 12; i++)
        {
            float rx = (i * 17) % 55 - 27;
            float rz = (i * 23) % 60 - 30;

            DrawCube(
                (Vector3){rx, 0.3f, rz},
                0.8f, 0.6f, 0.7f, GRAY
            );
        }

        DrawCylinder(
            (Vector3){player.x, 0, player.z},
            0.4f, 0.4f, 1.4f, 10, BLUE
        );

        DrawSphere(
            (Vector3){player.x, 1.7f, player.z},
            0.34f, BEIGE
        );

        EndMode3D();

        DrawText("POCKET WILDS", 20, 18, 28, WHITE);
        DrawText("Explore the valley", 22, 52, 18, RAYWHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
