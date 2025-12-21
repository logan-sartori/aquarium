/**
 * @file movement_system.c
 * @brief Implementation of physics movement system.
 */

#include "systems/movement_system.h"
#include "raylib.h"
#include "raymath.h"

/**
 * @brief Updates positions of entities with velocity.
 */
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

            // Clamp to tank bounds (scene width 50, depth 25, height 20)
            pos->pos.x = Clamp(pos->pos.x, -25.0f, 25.0f);
            pos->pos.y = Clamp(pos->pos.y, 0.0f, 20.0f);
            pos->pos.z = Clamp(pos->pos.z, -12.5f, 12.5f);
        }
    }
}