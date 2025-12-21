#include "core/assets.h"
#include "ecs/world.h"
#include "game/spawn.h"
#include "raylib.h"
#include "systems/lighting_system.h"
#include "systems/render_system.h"

int main(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 800, "Aquarium");
    SetTargetFPS(120);

    Camera cam = {0};
    cam.position = (Vector3){0, 5, 20};
    cam.target = (Vector3){0, 5, 0};
    cam.up = (Vector3){0, 1, 0};
    cam.fovy = 45;
    cam.projection = CAMERA_PERSPECTIVE;

    World world;
    world_init(&world);

    Assets assets;
    assets_init(&assets);

    Lighting lighting;
    lighting_init(&lighting);

    assets.render_shader = lighting.shader;

    assets_register_fish_types(&assets, &world.fish_types);
    assets_register_prop_types(&assets, &world.prop_types);

    spawn_prop(&world, prop_type_index_by_name(&world.prop_types, "rock_small"),
               (Vector3){-5, 0.5f, 3});
    spawn_fish(&world, fish_type_index_by_name(&world.fish_types, "clownfish"), (Vector3){0, 5, 0});

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        render_system(&world, (FrameContext){cam, &lighting, &assets});

        EndDrawing();
    }

    assets_destroy(&assets);

    CloseWindow();
    return 0;
}
