#include "core/assets.h"
#include "ecs/world.h"
#include "game/fish_types.h"
#include "game/game_context.h"
#include "game/prop_types.h"
#include "game/scene.h"
#include "game/spawn.h"
#include "raylib.h"
#include "systems/lighting_system.h"
#include "systems/render_system.h"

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

    GameContext game_context;
    game_context_init(&game_context);

    World world;
    world_init(&world);

    Assets assets;
    assets_init(&assets);

    Lighting lighting;
    lighting_init(&lighting);
    assets_set_render_shader(&assets, lighting.shader);

    assets_register_fish_types(&assets, &game_context.fish_types);
    assets_register_prop_types(&assets, &game_context.prop_types);

    Scene scene;
    scene_init_default(&scene);

    scene.ground_model_id = assets_register_model(&assets, "assets/ground_sand.glb");

    // Spawn entities directly
    int clownfish_type = fish_type_index_by_name(&game_context.fish_types, "clownfish");
    if (clownfish_type >= 0) {
        spawn_fish(&world, &game_context, clownfish_type, (Vector3){0, 5, 0});
    }

    int rock_type = prop_type_index_by_name(&game_context.prop_types, "rock_small");
    if (rock_type >= 0) {
        spawn_prop(&world, &game_context, rock_type, (Vector3){-5, 2.5f, 3});
        spawn_prop(&world, &game_context, rock_type, (Vector3){-5.5, 2.5f, 3});
        spawn_prop(&world, &game_context, rock_type, (Vector3){-5.5, 2.5f, 5});
        spawn_prop(&world, &game_context, rock_type, (Vector3){-6, 3.0f, 4});
    }

    FrameContext ctx = {
        .camera = camera,
        .assets = &assets,
        .lighting = &lighting,
        .scene = &scene,
    };

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        render_system(&world, ctx);

        EndDrawing();
    }

    assets_destroy(&assets);

    CloseWindow();
    return 0;
}
