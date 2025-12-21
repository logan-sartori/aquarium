/**
 * @file main.c
 * @brief Main entry point for the aquarium ECS simulation.
 */

#include "game/init.h"
#include "raylib.h"
#include "systems/animation_system.h"
#include "systems/behavior_system.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"

/**
 * @brief Main application entry point.
 */
int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 800, "Aquarium");
    SetTargetFPS(120);

    Camera camera = {0};
    camera.position = (Vector3){0, 10, 25};
    camera.target = (Vector3){0, 5, 0};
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

        BeginDrawing();
        ClearBackground(BLACK);

        render_system(&gs.world, ctx);

        EndDrawing();
    }

    assets_destroy(&gs.assets);
    CloseWindow();
    return 0;
}
