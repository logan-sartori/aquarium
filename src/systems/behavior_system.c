#include "systems/behavior_system.h"
#include "raylib.h"
#include <stdlib.h>

void behavior_system(World *w, const GameContext *gc) {
    static float timer = 0.0f;
    timer += GetFrameTime();

    if (timer > 2.0f) {  // Change direction every 2 seconds
        timer = 0.0f;
        for (int i = 0; i < w->fish.dense_count; i++) {
            int id = w->fish.dense[i];
            Velocity *vel = VelocitySet_try_get(&w->velocities, id);
            Fish *fish = &w->fish.data[i];
            if (vel && fish->type_id >= 0 && fish->type_id < gc->fish_types.count) {
                float speed = gc->fish_types.types[fish->type_id].speed;
                // Random direction
                vel->vel.x = ((float)rand() / RAND_MAX - 0.5f) * 2.0f * speed;
                vel->vel.y = ((float)rand() / RAND_MAX - 0.5f) * 2.0f * speed * 0.5f;  // Less vertical movement
                vel->vel.z = ((float)rand() / RAND_MAX - 0.5f) * 2.0f * speed;
            }
        }
    }
}