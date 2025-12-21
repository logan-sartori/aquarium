/**
 * @file movement_system.c
 * @brief Implementation of physics movement and collision system.
 *
 * Handles kinematic movement integration and resolves collisions to prevent
 * entities from overlapping. Ensures realistic positioning within the simulation.
 *
 * WHY: Entities must move smoothly and realistically without passing through
 * each other or the environment. Collision resolution maintains spatial integrity.
 *
 * HOW: Integrate velocity into position, clamp to bounds, then check/resolve
 * pairwise overlaps using simple sphere-based separation.
 */

#include "systems/movement_system.h"
#include "raylib.h"
#include "raymath.h"

/**
 * @brief Updates positions and resolves collisions for movable entities.
 *
 * Applies velocity-based movement, enforces boundary constraints, and prevents
 * entity overlap through post-movement collision resolution.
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

    // Collision resolution: prevent overlapping entities
    // WHY: Hard collisions ensure fish and props don't clip through each other,
    // maintaining visual and logical separation. Food is excluded to allow eating.
    // HOW: Post-movement pairwise checks; if entities overlap (distance < min_dist),
    // separate them equally along the collision normal.
    float min_dist = COLLISION_MIN_DISTANCE;
    for (int i = 0; i < w->positions.dense_count; i++) {
        int id1 = w->positions.dense[i];
        Position *p1 = &w->positions.data[i];
        // Skip collision for food entities
        if (FoodSet_try_get(&w->foods, id1))
            continue;

        for (int j = i + 1; j < w->positions.dense_count; j++) {
            int id2 = w->positions.dense[j];
            Position *p2 = &w->positions.data[j];
            // Skip collision for food entities
            if (FoodSet_try_get(&w->foods, id2))
                continue;

            Vector3 diff = Vector3Subtract(p1->pos, p2->pos);
            float dist = Vector3Length(diff);
            if (dist < min_dist && dist > 0) {
                Vector3 normal = Vector3Normalize(diff);
                float overlap = min_dist - dist;
                // Separate by half the overlap each to share the correction
                p1->pos = Vector3Add(p1->pos,
                                     Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                p2->pos = Vector3Subtract(
                    p2->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
            }
        }
    }

    // Update food floating motion
    for (int i = 0; i < w->foods.dense_count; i++) {
        int id = w->foods.dense[i];
        Velocity *vel = VelocitySet_try_get(&w->velocities, id);
        if (vel) {
            // Gentle floating: oscillate y velocity
            vel->vel.y = 0.1f + sinf(GetTime() * 2.0f) * 0.05f;
        }
    }

    // Re-clamp after collision resolution
    for (int i = 0; i < w->positions.dense_count; i++) {
        Position *pos = &w->positions.data[i];
        pos->pos.x = Clamp(pos->pos.x, -25.0f, 25.0f);
        pos->pos.y = Clamp(pos->pos.y, 0.0f, 20.0f);
        pos->pos.z = Clamp(pos->pos.z, -12.5f, 12.5f);
    }
}