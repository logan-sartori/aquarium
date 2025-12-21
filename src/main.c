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

    // Initialize camera for 3D view of the aquarium
    // Positioned above and behind the tank for a good overview
    Camera camera = {0};
    camera.position = (Vector3){0, 12, 30};  // Camera position (x, y, z)
    camera.target = (Vector3){0, 8, 0};      // Look-at target (center of tank)
    camera.up = (Vector3){0, 1, 0};          // Up vector (Y-axis up)
    camera.fovy = 45;                        // Field of view in degrees
    camera.projection = CAMERA_PERSPECTIVE;  // Perspective projection

    GameState gs;
    init_game(&gs);

    FrameContext ctx = {
        .camera = camera,
        .assets = &gs.assets,
        .lighting = &gs.lighting,
        .scene = &gs.scene,
    };

    bool show_stats = false; // Toggle for stats display

    // Main simulation loop
    while (!WindowShouldClose()) {
        // Update systems in order: animation, behavior, movement
        animation_system(&gs.world, &gs.assets);
        behavior_system(&gs.world, &gs.game_context);
        movement_system(&gs.world);

        // Handle user input
        if (IsKeyPressed(KEY_F1)) {
            show_stats = !show_stats; // Toggle stats display
        }

        // Handle mouse click to spawn food at water surface
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();
            Ray ray = GetMouseRay(mousePos, camera);
            // Intersect ray with horizontal plane at y=5 (water surface)
            Vector3 planePoint = {0, 5, 0};
            Vector3 planeNormal = {0, 1, 0};
            float denom = Vector3DotProduct(planeNormal, ray.direction);
            if (fabsf(denom) > 0.0001f) {
                Vector3 diff = Vector3Subtract(planePoint, ray.position);
                float t = Vector3DotProduct(diff, planeNormal) / denom;
                if (t > 0) {
                    Vector3 spawnPos = Vector3Add(ray.position, Vector3Scale(ray.direction, t));
                    // Clamp spawn position to tank bounds
                    spawnPos.x = Clamp(spawnPos.x, -20.0f, 20.0f);
                    spawnPos.z = Clamp(spawnPos.z, -10.0f, 10.0f);
                    spawnPos.y = 5.0f; // Fixed depth in water
                    spawn_food(&gs.world, &gs.assets, spawnPos);
                }
            }
        }

        // Render frame
        BeginDrawing();
        ClearBackground((Color){0x48, 0x4a, 0x77}); // Ocean blue background

        render_system(&gs.world, ctx);

        // Draw toggleable stats UI overlay
        if (show_stats) {
            DrawRectangle(10, 10, 300, 120, Fade(BLACK, 0.7f)); // Semi-transparent panel
            DrawText(TextFormat("FPS: %d", GetFPS()), 20, 20, 20, WHITE);
            DrawText(TextFormat("Entities: %d", gs.world.positions.dense_count), 20, 40, 20, WHITE);
            DrawText(TextFormat("Fish: %d", gs.world.fish.dense_count), 20, 60, 20, WHITE);
            DrawText(TextFormat("Food: %d", gs.world.foods.dense_count), 20, 80, 20, WHITE);
            DrawText(TextFormat("Models: %d", gs.world.models.dense_count), 20, 100, 20, WHITE);
            DrawText("Press F1 to hide stats", 20, 120, 16, GRAY);
        }

        EndDrawing();
    }

    assets_destroy(&gs.assets);
    CloseWindow();
    return 0;
}
