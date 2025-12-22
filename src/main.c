#include "game/init.h"

#include "raylib.h"
#include "raymath.h"
#include "systems/animation_system.h"
#include "systems/behavior_system.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"
#include <math.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 800, "Aquarium");
    SetTargetFPS(165);
    srand(time(NULL));

    Camera camera = {0};
    Vector3 initial_pos = {0, 12, 30};
    Vector3 initial_target = {0, 8, 0};
    camera.position = initial_pos;
    camera.target = initial_target;
    camera.up = (Vector3){0, 1, 0};
    camera.fovy = 45;
    camera.projection = CAMERA_PERSPECTIVE;

    Vector3 dir = Vector3Normalize(Vector3Subtract(initial_target, initial_pos));
    float yaw = atan2f(dir.x, dir.z);
    float pitch = asinf(dir.y);
    float initial_yaw = yaw;
    float initial_pitch = pitch;
    float camera_distance = Vector3Distance(initial_pos, initial_target);

    DisableCursor();

    GameState gs;
    init_game(&gs);

    FrameContext ctx = {
        .camera = camera,
        .assets = &gs.assets,
        .lighting = &gs.lighting,
        .scene = &gs.scene,
    };

    bool show_stats = false;

    while (!WindowShouldClose()) {

        Vector2 mouseDelta = GetMouseDelta();
        yaw -= mouseDelta.x * 0.005f;
        pitch -= mouseDelta.y * 0.005f;
        pitch = Clamp(pitch, -PI * 0.45f, PI * 0.45f);

        Vector3 forward = {sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch)};
        Vector3 right = Vector3CrossProduct(forward, camera.up);

        float speed = 20.0f;
        if (IsKeyDown(KEY_W))
            camera.position =
                Vector3Add(camera.position, Vector3Scale(forward, speed * GetFrameTime()));
        if (IsKeyDown(KEY_S))
            camera.position =
                Vector3Subtract(camera.position, Vector3Scale(forward, speed * GetFrameTime()));
        if (IsKeyDown(KEY_A))
            camera.position =
                Vector3Subtract(camera.position, Vector3Scale(right, speed * GetFrameTime()));
        if (IsKeyDown(KEY_D))
            camera.position =
                Vector3Add(camera.position, Vector3Scale(right, speed * GetFrameTime()));

        if (IsKeyPressed(KEY_R)) {
            camera.position = initial_pos;
            camera.target = initial_target;
            yaw = initial_yaw;
            pitch = initial_pitch;
        }

        camera.target = Vector3Add(camera.position, Vector3Scale(forward, camera_distance));
        ctx.camera = camera;

        animation_system(&gs.world, &gs.assets);
        behavior_system(&gs.world, &gs.game_context);
        movement_system(&gs.world);

        if (IsKeyPressed(KEY_F1)) {
            show_stats = !show_stats;
        }

        BeginDrawing();
        ClearBackground((Color){0x48, 0x4a, 0x77});

        render_system(&gs.world, ctx);

        if (show_stats) {
            DrawRectangle(10, 10, 300, 120, Fade(BLACK, 0.7f));
            DrawText(TextFormat("FPS: %d", GetFPS()), 20, 20, 20, WHITE);
            DrawText(TextFormat("Entities: %d", gs.world.positions.dense_count), 20, 40, 20, WHITE);
            DrawText(TextFormat("Fish: %d", gs.world.fish.dense_count), 20, 60, 20, WHITE);
            DrawText(TextFormat("Models: %d", gs.world.models.dense_count), 20, 80, 20, WHITE);
            DrawText("Press F1 to hide stats", 20, 120, 16, GRAY);
        }

        EndDrawing();
    }

    assets_destroy(&gs.assets);
    CloseWindow();
    return 0;
}
