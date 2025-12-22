#include "game/game.h"

#include "raylib.h"
#include "raymath.h"
#include "systems/animation_system.h"
#include "systems/behavior_system.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/// Entry point that sets up the ECS simulation with interactive camera controls
/// to enable exploration of the aquarium environment and entity behaviors.
int main(void) {
    // Enable anti-aliasing for smoother visual rendering
    // SetConfigFlags(FLAG_MSAA_4X_HINT);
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
    bool mouse_control = true;

    GameState gs;
    init_game(&gs);

    FrameContext ctx = {
        .camera = camera,
        .assets = &gs.assets,
        .lighting = &gs.lighting,
        .game_context = &gs.game_context,
        .show_hitboxes = false,
    };

    bool show_stats = false;

    // Main simulation loop processing input, updating ECS systems, and rendering
    while (!WindowShouldClose()) {
        // Handle mouse control toggle
        if (mouse_control) {
            // Handle mouse look for camera orientation control
            Vector2 mouseDelta = GetMouseDelta();
            yaw -= mouseDelta.x * MOUSE_SENSITIVITY;
            pitch -= mouseDelta.y * MOUSE_SENSITIVITY;
            pitch = Clamp(pitch, -PITCH_LIMIT,
                          PITCH_LIMIT); // Limit vertical look to prevent camera flipping
            DisableCursor();
        } else {
            EnableCursor();
        }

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

        // Toggle mouse control for window management
        if (IsKeyPressed(KEY_M)) {
            mouse_control = !mouse_control;
        }

        // Toggle PS1-style upscaling effect
        if (IsKeyPressed(KEY_T)) {
            gs.ps1_effect_enabled = !gs.ps1_effect_enabled;
        }

        // Update camera target to maintain orbital distance from look position
        camera.target = Vector3Add(camera.position, Vector3Scale(forward, camera_distance));
        ctx.camera = camera;
        ctx.show_hitboxes = show_stats;

        // Update ECS systems in dependency order for correct simulation
        animation_system(&gs.world, &gs.assets);
        behavior_system(&gs.world, &gs.game_context);
        movement_system(&gs.world);

        if (IsKeyPressed(KEY_F1)) {
            show_stats = !show_stats;
        }

        if (gs.ps1_effect_enabled) {
            // Render to low-resolution texture for PS1-style effect
            BeginTextureMode(gs.render_texture);
            ClearBackground((Color){0x48, 0x4a, 0x77});

            render_system(&gs.world, ctx);

            EndTextureMode();

            // Draw the upscaled texture to screen
            BeginDrawing();
            ClearBackground((Color){0x48, 0x4a, 0x77});

            DrawTexturePro(gs.render_texture.texture, (Rectangle){0, 0, 640, -480},
                           (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()}, (Vector2){0, 0},
                           0, WHITE);
        } else {
            // Render directly to screen without PS1 effect
            BeginDrawing();
            ClearBackground((Color){0x48, 0x4a, 0x77});

            render_system(&gs.world, ctx);
        }

        // Draw debug text over fish if enabled
        if (show_stats) {
            for (int i = 0; i < gs.world.fish.dense_count; i++) {
                int id = gs.world.fish.dense[i];
                Position *p = PositionSet_try_get(&gs.world.positions, id);
                Rotation *r = RotationSet_try_get(&gs.world.rotations, id);
                Fish *f = &gs.world.fish.data[i];
                if (!p || !f)
                    continue;

                // Convert world position to screen coordinates
                Vector2 screen_pos = GetWorldToScreen(p->pos, ctx.camera);
                screen_pos.y -= 60; // Offset higher above the fish

                const char *state_text = (f->state == FISH_IDLE) ? "IDLE" : "SWIMMING";
                DrawText(state_text, (int)screen_pos.x, (int)screen_pos.y, 16, GREEN);

                // Display position data
                char pos_text[64];
                sprintf(pos_text, "POS: %.1f,%.1f,%.1f", p->pos.x, p->pos.y, p->pos.z);
                DrawText(pos_text, (int)screen_pos.x, (int)screen_pos.y + 16, 12, WHITE);

                // Display rotation data if available
                if (r) {
                    char rot_text[64];
                    sprintf(rot_text, "ROT: Y%.1f P%.1f", r->yaw * RAD2DEG, r->pitch * RAD2DEG);
                    DrawText(rot_text, (int)screen_pos.x, (int)screen_pos.y + 28, 12, WHITE);
                }
            }
        }

        if (show_stats) {
            DrawRectangle(10, 10, 350, 140, Fade(BLACK, 0.7f));
            DrawText(TextFormat("FPS: %d", GetFPS()), 20, 20, 20, WHITE);
            DrawText(TextFormat("Entities: %d", gs.world.positions.dense_count), 20, 40, 20, WHITE);
            DrawText(TextFormat("Fish: %d", gs.world.fish.dense_count), 20, 60, 20, WHITE);
            DrawText(TextFormat("Models: %d", gs.world.models.dense_count), 20, 80, 20, WHITE);
            DrawText(TextFormat("PS1 Effect: %s", gs.ps1_effect_enabled ? "ON" : "OFF"), 20, 100,
                     16, WHITE);
            DrawText("Press F1 to hide debug, T to toggle PS1", 20, 116, 16, GRAY);
        }

        EndDrawing();
    }

    assets_destroy(&gs.assets);
    UnloadRenderTexture(gs.render_texture);
    CloseWindow();
    return 0;
}
