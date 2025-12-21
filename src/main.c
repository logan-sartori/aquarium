/**
 * @file main.c
 * @brief Main entry point for the aquarium ECS simulation.
 *
 * Initializes the ECS world, loads assets, sets up the game context, and runs
 * the main simulation loop with rendering, behavior updates, and user input.
 */

#include "game/init.h"
#include "game/spawn.h"
#include "raylib.h"
#include "raymath.h"
#include "systems/animation_system.h"
#include "systems/behavior_system.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"
#include <stdlib.h>
#include <time.h>

/**
 * @brief Main application entry point.
 *
 * Sets up Raylib, initializes the game, and runs the simulation loop
 * handling input, updates, and rendering.
 *
 * @return Exit code (0 on success).
 */
int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 800, "Aquarium");
    SetTargetFPS(120);
    srand(time(NULL)); // Seed random number generator

    Camera camera = {0};
    camera.position = (Vector3){0, 12, 30};
    camera.target = (Vector3){0, 8, 0};
    camera.up = (Vector3){0, 1, 0};
    camera.fovy = 45;
    camera.projection = CAMERA_PERSPECTIVE;

    GameState gs;
    init_game(&gs);

    FrameContext ctx = {
        .camera = camera,
        .assets = &gs.assets,
        .lighting = &gs.lighting,
        .scene = &gs.scene,
    };

    while (!WindowShouldClose()) {
        animation_system(&gs.world, &gs.assets);
        behavior_system(&gs.world, &gs.game_context);
        movement_system(&gs.world);

        // Handle mouse click to spawn food
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();
            Ray ray = GetMouseRay(mousePos, camera);
            // Intersect with plane y = 5 (approximate water surface)
            Vector3 planePoint = {0, 5, 0};
            Vector3 planeNormal = {0, 1, 0};
            float denom = Vector3DotProduct(planeNormal, ray.direction);
            if (fabsf(denom) > 0.0001f) {
                Vector3 diff = Vector3Subtract(planePoint, ray.position);
                float t = Vector3DotProduct(diff, planeNormal) / denom;
                if (t > 0) {
                    Vector3 spawnPos = Vector3Add(ray.position, Vector3Scale(ray.direction, t));
                    // Clamp to tank bounds
                    spawnPos.x = Clamp(spawnPos.x, -20.0f, 20.0f);
                    spawnPos.z = Clamp(spawnPos.z, -10.0f, 10.0f);
                    spawnPos.y = 5.0f; // Fixed height
                    spawn_food(&gs.world, &gs.assets, spawnPos);
                }
            }
        }

        BeginDrawing();
        ClearBackground((Color){0x48, 0x4a, 0x77});

        render_system(&gs.world, ctx);

        EndDrawing();
    }

    assets_destroy(&gs.assets);
    CloseWindow();
    return 0;
}
