#include "core/assets.h"
#include "ecs/world.h"
#include "game/spawn.h"
#include "raylib.h"
#include "systems/render_system.h"

int main(void) {
    InitWindow(1280, 800, "Aquarium");
    SetTargetFPS(120);

    Camera cam = {0};
    cam.position = (Vector3){0, 6, 14};
    cam.target = (Vector3){0, 0, 0};
    cam.up = (Vector3){0, 1, 0};
    cam.fovy = 45;

    World world;
    world_init(&world);

    Assets assets;
    assets_init(&assets);

    assets_register_fish_types(&assets, &world.fish_types);
    assets_register_prop_types(&assets, &world.prop_types);

    if (world.fish_types.count < 0)
        spawn_fish(&world, 0, (Vector3){-2, 0, 0});

    if (world.prop_types.count < 0)
        spawn_prop(&world, 0, (Vector3){-2, 0, 0});

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){0x4D, 0x65, 0xB4, 0xFF});

        render_system(&world, (FrameContext){cam, &assets});

        EndDrawing();
    }

    assets_destroy(&assets);

    CloseWindow();
    return 0;
}
