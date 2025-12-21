/**
 * @file behavior_system.c
 * @brief Implementation of fish AI behavior system.
 */

#include "systems/behavior_system.h"
#include "raymath.h"
#include <math.h>
#include <stdlib.h>

/**
 * @brief Updates AI behavior for fish entities.
 */
void behavior_system(World *w, const GameContext *gc) {
    float dt = GetFrameTime();

    // Compute schooling data for clownfish (type 0)
    int clownfish_type = 0;
    Vector3 sum_pos = {0};
    Vector3 sum_vel = {0};
    int school_count = 0;
    for (int i = 0; i < w->fish.dense_count; i++) {
        int id = w->fish.dense[i];
        Fish *f = &w->fish.data[i];
        if (f->type_id == clownfish_type) {
            Position *p = PositionSet_try_get(&w->positions, id);
            Velocity *v = VelocitySet_try_get(&w->velocities, id);
            if (p && v) {
                sum_pos = Vector3Add(sum_pos, p->pos);
                sum_vel = Vector3Add(sum_vel, v->vel);
                school_count++;
            }
        }
    }
    Vector3 avg_pos = school_count > 0 ? Vector3Scale(sum_pos, 1.0f / school_count) : (Vector3){0};
    Vector3 avg_vel = school_count > 0 ? Vector3Scale(sum_vel, 1.0f / school_count) : (Vector3){0};
    float avg_vel_len = Vector3Length(avg_vel);
    Vector3 avg_dir = avg_vel_len > 0 ? Vector3Scale(avg_vel, 1.0f / avg_vel_len) : (Vector3){0, 0, 1};

    for (int i = 0; i < w->fish.dense_count; i++) {
        int id = w->fish.dense[i];
        Velocity *vel = VelocitySet_try_get(&w->velocities, id);
        Rotation *rot = RotationSet_try_get(&w->rotations, id);
        Fish *fish = &w->fish.data[i];

        if (!vel || !rot || fish->type_id < 0 || fish->type_id >= gc->fish_types.count)
            continue;

        const FishType *type = &gc->fish_types.types[fish->type_id];
        float speed = type->speed;
        float wander_time = type->wander_time;

        fish->state_timer += dt;

        if (fish->state == FISH_IDLE) {
            // Gentle hovering movement in a stable direction
            vel->vel = Vector3Scale(fish->target_dir, speed * 0.1f);

            // Face the hovering direction
            rot->yaw = atan2f(fish->target_dir.z, -fish->target_dir.x);
            rot->pitch = asinf(Clamp(fish->target_dir.y, -1.0f, 1.0f));
            rot->pitch = Clamp(rot->pitch, -PI / 4.0f, PI / 4.0f);

            // Chance to start swimming
            if (fish->state_timer > 5.0f + ((float)rand() / RAND_MAX) * 10.0f) {
                fish->state = FISH_SWIMMING;
                fish->state_timer = 0.0f;
                // Set random target direction
                fish->target_dir = Vector3Normalize((Vector3){
                    ((float)rand() / RAND_MAX - 0.5f) * 2.0f,
                    ((float)rand() / RAND_MAX - 0.5f) * 0.5f,
                    ((float)rand() / RAND_MAX - 0.5f) * 2.0f
                });
            }
        } else { // FISH_SWIMMING
            Position *p = PositionSet_try_get(&w->positions, id);
            if (!p) continue;

            if (fish->type_id == clownfish_type && school_count > 1) {
                // Schooling behavior
                // Cohesion: move towards center
                Vector3 to_center = Vector3Subtract(avg_pos, p->pos);
                float dist_to_center = Vector3Length(to_center);
                Vector3 cohesion = dist_to_center > 0.1f ? Vector3Scale(Vector3Normalize(to_center), 0.5f) : (Vector3){0};

                // Alignment: match average direction
                Vector3 alignment = Vector3Scale(avg_dir, 0.5f);

                // Separation: avoid close neighbors
                Vector3 separation = {0};
                int sep_count = 0;
                for (int j = 0; j < w->fish.dense_count; j++) {
                    int id2 = w->fish.dense[j];
                    Fish *f2 = &w->fish.data[j];
                    if (f2->type_id == clownfish_type && id != id2) {
                        Position *p2 = PositionSet_try_get(&w->positions, id2);
                        if (p2) {
                            Vector3 diff = Vector3Subtract(p->pos, p2->pos);
                            float dist = Vector3Length(diff);
                            if (dist > 0 && dist < 5.0f) {
                                diff = Vector3Scale(diff, 1.0f / (dist * dist));
                                separation = Vector3Add(separation, diff);
                                sep_count++;
                            }
                        }
                    }
                }
                if (sep_count > 0) {
                    separation = Vector3Scale(separation, 1.0f / sep_count);
                }
                separation = Vector3Scale(separation, 0.3f);

                // Combine forces
                Vector3 total_force = Vector3Add(Vector3Add(cohesion, alignment), separation);
                if (Vector3Length(total_force) > 0) {
                    fish->target_dir = Vector3Normalize(total_force);
                } else {
                    // Fallback to random
                    fish->target_dir = Vector3Normalize((Vector3){
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f,
                        ((float)rand() / RAND_MAX - 0.5f) * 0.5f,
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f
                    });
                }
            } else {
                // Individual behavior
                if (fish->state_timer > wander_time) {
                    fish->state_timer = 0.0f;
                    fish->target_dir = Vector3Normalize((Vector3){
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f,
                        ((float)rand() / RAND_MAX - 0.5f) * 0.5f,
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f
                    });
                }
            }

            // Get current direction from rotation (model faces -x by default)
            Vector3 current_dir = (Vector3){
                -cosf(rot->yaw) * cosf(rot->pitch),
                sinf(rot->pitch),
                sinf(rot->yaw) * cosf(rot->pitch)
            };

            // Interpolate towards target direction
            Vector3 new_dir = Vector3Lerp(current_dir, fish->target_dir, 0.1f);
            new_dir = Vector3Normalize(new_dir);

            // Update rotation
            rot->yaw = atan2f(new_dir.z, -new_dir.x);
            rot->pitch = asinf(Clamp(new_dir.y, -1.0f, 1.0f));
            rot->pitch = Clamp(rot->pitch, -PI / 4.0f, PI / 4.0f); // Limit pitch

            // Set velocity
            vel->vel = Vector3Scale(new_dir, speed);

            // Small chance to idle
            if ((rand() % 1000) < 5) { // 0.5% per frame
                fish->state = FISH_IDLE;
                fish->state_timer = 0.0f;
                // Set a stable hovering direction
                fish->target_dir = Vector3Normalize((Vector3){
                    ((float)rand() / RAND_MAX - 0.5f) * 0.5f,
                    ((float)rand() / RAND_MAX - 0.5f) * 0.2f,
                    ((float)rand() / RAND_MAX - 0.5f) * 0.5f
                });
            }
        }
    }
}