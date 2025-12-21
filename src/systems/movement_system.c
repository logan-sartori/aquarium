#include "systems/movement_system.h"
#include "raylib.h"

void movement_system(World *w) {
    float dt = GetFrameTime();
    for (int i = 0; i < w->velocities.dense_count; i++) {
        int id = w->velocities.dense[i];
        Position *pos = PositionSet_try_get(&w->positions, id);
        Velocity *vel = &w->velocities.data[i];
        if (pos) {
            pos->pos.x += vel->vel.x * dt;
            pos->pos.y += vel->vel.y * dt;
            pos->pos.z += vel->vel.z * dt;
        }
    }
}