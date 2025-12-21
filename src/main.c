#include "core/assets.h"
#include "ecs/world.h"
#include "game/scene.h"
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

    World world;
    world_init(&world);

    Assets assets;
    assets_init(&assets);

    Lighting lighting;
    lighting_init(&lighting);
    assets.render_shader = lighting.shader;

    assets_register_fish_types(&assets, &world.fish_types);
    assets_register_prop_types(&assets, &world.prop_types);

    Scene scene;
    scene_init_default(&scene);

    scene.ground_model_id = assets_register_model(&assets, "assets/ground_sand.glb");

    scene_spawn_entities(&scene, &world);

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
