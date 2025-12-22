#include "game/init.h"

#include "raylib.h"
#include "systems/animation_system.h"
#include "systems/behavior_system.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"
#include <stdlib.h>
#include <time.h>

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 800, "Aquarium");
    SetTargetFPS(120);
    srand(time(NULL));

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

    bool show_stats = false;

    while (!WindowShouldClose()) {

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
