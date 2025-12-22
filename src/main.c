#include "game/game.h"

#include "raylib.h"
#include "raymath.h"
#include "systems/animation_system.h"
#include "systems/behavior_system.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"
#include <math.h>
#include <stdlib.h>
#include <time.h>

/// Entry point that sets up the ECS simulation with interactive camera controls
/// to enable exploration of the aquarium environment and entity behaviors.
int main(void) {
    // Enable anti-aliasing for smoother visual rendering
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Aquarium");
    // Target high frame rate for smooth real-time simulation
    SetTargetFPS(TARGET_FPS);
    // Seed random number generator for varied entity behaviors
    srand(time(NULL));

    // Initialize camera with orbital view to showcase the 3D aquarium space
    Camera camera = {0};
    Vector3 initial_pos = {0, CAMERA_INITIAL_Y, CAMERA_INITIAL_Z};
    Vector3 initial_target = {0, CAMERA_TARGET_Y, 0};
    camera.position = initial_pos;
    camera.target = initial_target;
    camera.up = (Vector3){0, 1, 0};
    camera.fovy = CAMERA_FOV;
    camera.projection = CAMERA_PERSPECTIVE;

    // Extract initial camera orientation for mouse look implementation
    Vector3 dir = Vector3Normalize(Vector3Subtract(initial_target, initial_pos));
    float yaw = atan2f(dir.x, dir.z);
    float pitch = asinf(dir.y);
    float initial_yaw = yaw;
    float initial_pitch = pitch;
    float camera_distance = Vector3Distance(initial_pos, initial_target);

    // Hide cursor for immersive first-person camera control
    DisableCursor();

    GameState gs;
    init_game(&gs);

    FrameContext ctx = {
        .camera = camera,
        .assets = &gs.assets,
        .lighting = &gs.lighting,
        .show_hitboxes = false,
    };

    bool show_stats = false;
    bool show_hitboxes = false;

    // Main simulation loop processing input, updating ECS systems, and rendering
    while (!WindowShouldClose()) {
        // Handle mouse look for camera orientation control
        Vector2 mouseDelta = GetMouseDelta();
        yaw -= mouseDelta.x * MOUSE_SENSITIVITY;
        pitch -= mouseDelta.y * MOUSE_SENSITIVITY;
        pitch = Clamp(pitch, -PITCH_LIMIT,
                      PITCH_LIMIT); // Limit vertical look to prevent camera flipping

        // Calculate movement directions from current camera orientation
        Vector3 forward = {sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch)};
        Vector3 right = Vector3CrossProduct(forward, camera.up);

        // Process WASD movement with frame-rate independent speed
        float speed = CAMERA_SPEED;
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

        // Reset camera to initial position for quick repositioning during development
        if (IsKeyPressed(KEY_R)) {
            camera.position = initial_pos;
            camera.target = initial_target;
            yaw = initial_yaw;
            pitch = initial_pitch;
        }

        // Update camera target to maintain orbital distance from look position
        camera.target = Vector3Add(camera.position, Vector3Scale(forward, camera_distance));
        ctx.camera = camera;
        ctx.show_hitboxes = show_hitboxes;

        // Update ECS systems in dependency order for correct simulation
        animation_system(&gs.world, &gs.assets);
        behavior_system(&gs.world, &gs.game_context);
        movement_system(&gs.world);

        if (IsKeyPressed(KEY_F1)) {
            show_stats = !show_stats;
        }

        if (IsKeyPressed(KEY_H)) {
            show_hitboxes = !show_hitboxes;
        }

        BeginDrawing();
        ClearBackground((Color){0x48, 0x4a, 0x77});

        render_system(&gs.world, ctx);

        if (show_stats) {
            DrawRectangle(10, 10, 350, 140, Fade(BLACK, 0.7f));
            DrawText(TextFormat("FPS: %d", GetFPS()), 20, 20, 20, WHITE);
            DrawText(TextFormat("Entities: %d", gs.world.positions.dense_count), 20, 40, 20, WHITE);
            DrawText(TextFormat("Fish: %d", gs.world.fish.dense_count), 20, 60, 20, WHITE);
            DrawText(TextFormat("Models: %d", gs.world.models.dense_count), 20, 80, 20, WHITE);
            DrawText(TextFormat("Hitboxes: %s (H to toggle)", show_hitboxes ? "On" : "Off"), 20, 100, 20, WHITE);
            DrawText("Press F1 to hide debug", 20, 140, 16, GRAY);
        }

        EndDrawing();
    }

    assets_destroy(&gs.assets);
    CloseWindow();
    return 0;
}
