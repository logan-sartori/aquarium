#include "raylib.h"

#include "core/assets.h"
#include "core/event.h"

#include "ecs/command_buffer.h"
#include "ecs/ecs.h"
#include "ecs/serialize.h"
#include "ecs/world.h"

#include "systems/game_systems.h"
#include "systems/scheduler.h"

static const char *SAVE_PATH = "save.txt";

int main(void) {
    InitWindow(1280, 800, "Aquarium");
    SetTargetFPS(165);

    Camera cam = {0};
    cam.position = (Vector3){0, 10, 20};
    cam.target = (Vector3){0, 0, 0};
    cam.up = (Vector3){0, 1, 0};
    cam.fovy = 45;

    Assets assets = {0};
    assets_load(&assets);

    World world;
    world_init(&world);

    // int coins = 0;

    /* Initial scene */
    // create_rock(&world, (Vector3){0, -1, 0}, &assets.rock_model, (Vector3){10, 1, 10});
    // create_button(&world, (Rectangle){20, 20, 160, 40}, "Buy Fish");
    // create_button(&world, (Rectangle){200, 20, 170, 40}, "Remove Fish");
    // create_label(&world, (Vector2){20, 70}, "Coins:", 20, WHITE);
    // create_label(&world, (Vector2){20, 100}, "S: Save   L: Load", 18, GRAY);

    Scheduler update = {0};
    Scheduler render = {0};

    // scheduler_add(&update, "AI", sys_ai);
    // scheduler_add(&update, "Movement", sys_movement);
    // scheduler_add(&update, "Collision", sys_collision);
    // scheduler_add(&update, "UI Input", sys_ui_input);
    // scheduler_add(&update, "Age", sys_age);

    scheduler_add(&render, "Render", sys_render);

    CommandBuffer cmd = {0};
    EventQueue events = {0};

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        /* Hotkeys for save/load */
        // if (IsKeyPressed(KEY_S))
        //     TraceLog(LOG_INFO, "Save disabled (not implemented)");
        // if (IsKeyPressed(KEY_L))
        //     TraceLog(LOG_INFO, "Load disabled (not implemented)");

        event_queue_clear(&events);
        cmd_clear(&cmd);

        /* Update phase */
        scheduler_run(&update, &world, &cmd, &events, dt);

        /* Handle events */
        // for (int i = 0; i < events.count; i++) {
        //     // if (events.events[i].type == EVENT_FISH_BOUGHT) {
        //     //     if (coins >= 10) {
        //     //         coins -= 10;
        //     //         create_fish(&world, 0, (Vector3){0, 0, 0}, (Vector3){1, 0, 0},
        //     //                     &assets.fish_model, (Vector3){1, 1, 1});
        //     //     }
        //     // }
        // }

        /* Apply deferred commands */
        cmd_execute(&cmd, &world);

        /* Render phase */
        BeginDrawing();
        ClearBackground(BLACK);

        systems_set_context((FrameContext){cam});
        scheduler_run(&render, &world, &cmd, &events, dt);

        EndDrawing();
    }

    assets_unload(&assets);
    CloseWindow();
    return 0;
}
