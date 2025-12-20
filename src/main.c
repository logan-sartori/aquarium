#include "raylib.h"
#include "ecs/world.h"
#include "core/assets.h"
#include "game/spawn.h"
#include "systems/render_system.h"

int main(void) {
    InitWindow(1280, 800, "Aquarium Minimal ECS");
    SetTargetFPS(120);

    Camera cam = {0};
    cam.position = (Vector3){0, 6, 14};
    cam.target = (Vector3){0, 0, 0};
    cam.up = (Vector3){0, 1, 0};
    cam.fovy = 45;

    World world;
    world_init(&world);

    Assets assets;
    assets_load_for_types(&assets, &world.fish_types);

    if (world.fish_types.count > 0)
        spawn_fish(&world, 0, (Vector3){-2, 0, 0});
    if (world.fish_types.count > 1)
        spawn_fish(&world, 1, (Vector3){ 2, 0, 0});

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        render_system(&world, (FrameContext){cam, &assets});

        EndDrawing();
    }

    assets_unload_for_types(&assets, &world.fish_types);
    CloseWindow();
    return 0;
}
