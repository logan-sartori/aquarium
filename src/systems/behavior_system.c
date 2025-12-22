/**
 * @file behavior_system.c
 * @brief Implementation of fish AI behavior system.
 *
 * This system simulates realistic fish movement and behavior using a combination of
 * state-based AI, steering forces, and environmental interactions. Fish exhibit
 * natural patterns like schooling, idling, feeding, and boundary avoidance.
 *
 * WHY: Real fish don't move randomly; they respond to social cues (schooling),
 * environmental stimuli (food, obstacles), and survival instincts (avoidance).
 * This creates immersive, lifelike aquarium behavior.
 *
 * HOW: Each fish has states (idle/swimming) and behaviors computed via force vectors
 * that are combined and applied to guide movement. Forces include cohesion (group
 * sticking), alignment (matching directions), separation (avoiding crowding),
 * food attraction, collision avoidance, and bounds repulsion.
 */

#include "systems/behavior_system.h"
#include "raymath.h"
#include <math.h>
#include <stdlib.h>

// Helper function to generate a random normalized direction vector
static Vector3 generate_random_direction(float horizontal_spread, float vertical_spread) {
    return Vector3Normalize((Vector3){((float)rand() / RAND_MAX - 0.5f) * horizontal_spread,
                                      ((float)rand() / RAND_MAX - 0.5f) * vertical_spread,
                                      ((float)rand() / RAND_MAX - 0.5f) * horizontal_spread});
}

// Helper function to calculate separation force from nearby entities (excluding food)
static Vector3 calculate_separation_force(World *w, Vector3 pos, int exclude_id, float max_dist) {
    Vector3 separation = {0};
    int count = 0;
    for (int j = 0; j < w->positions.dense_count; j++) {
        int id2 = w->positions.dense[j];
        if (id2 == exclude_id)
            continue;
        // Skip food entities
        if (FoodSet_try_get(&w->foods, id2))
            continue;
        Position *p2 = &w->positions.data[j];
        Vector3 diff = Vector3Subtract(pos, p2->pos);
        float dist = Vector3Length(diff);
        if (dist > 0 && dist < max_dist) {
            // Inverse square law for repulsion
            diff = Vector3Scale(Vector3Normalize(diff), 1.0f / (dist * dist));
            separation = Vector3Add(separation, diff);
            count++;
        }
    }
    if (count > 0) {
        separation = Vector3Scale(separation, 1.0f / count);
    }
    return separation;
}

/**
 * @brief Implementation of fish AI behavior system.
 *
 * This system simulates simple fish movement with idle and swimming behaviors.
 * Fish hover in place or swim with basic avoidance and random direction changes.
 *
 * WHY: Simplified behavior for easier maintenance and clearer simulation.
 *
 * HOW: Fish alternate between idle (hovering) and swimming (moving with forces for
 * separation and bounds avoidance).
 */
void behavior_system(World *w, const GameContext *gc) {
    float dt = GetFrameTime();

    // Compute schooling data for clownfish pairs
    int clownfish_type = fish_type_index_by_name(&gc->fish_types, "clownfish");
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
    Vector3 avg_dir =
        avg_vel_len > 0 ? Vector3Scale(avg_vel, 1.0f / avg_vel_len) : (Vector3){0, 0, 1};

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

        // Fish behavior states: IDLE (hovering), SWIMMING (active movement)
        if (fish->state == FISH_IDLE) {
            // WHY: Hovering conserves energy and mimics natural pauses.
            // HOW: Move slowly in a stable direction with slight random perturbations.
            vel->vel = Vector3Scale(fish->target_dir, speed * IDLE_SPEED_MULTIPLIER);

            // Update rotation to face movement direction
            rot->yaw = atan2f(fish->target_dir.z, -fish->target_dir.x);
            rot->pitch = 0.0f;

            // Transition back to swimming after idle duration
            if (fish->state_timer > IDLE_DURATION) {
                fish->state = FISH_SWIMMING;
                fish->state_timer = 0.0f;
            }
        } else if (fish->state == FISH_SWIMMING) {
            Position *p = PositionSet_try_get(&w->positions, id);
            if (!p)
                continue;

            // General separation from other entities
            Vector3 general_separation =
                calculate_separation_force(w, p->pos, id, SEPARATION_DISTANCE);
            general_separation = Vector3Scale(general_separation, GENERAL_SEPARATION_WEIGHT);

            // Bounds avoidance
            Vector3 bounds_force = {0};
            if (p->pos.x < -20.0f)
                bounds_force.x = 1.0f;
            else if (p->pos.x > 20.0f)
                bounds_force.x = -1.0f;
            if (p->pos.z < -10.0f)
                bounds_force.z = 1.0f;
            else if (p->pos.z > 10.0f)
                bounds_force.z = -1.0f;
            if (p->pos.y < 2.0f)
                bounds_force.y = 1.0f;
            else if (p->pos.y > 18.0f)
                bounds_force.y = -1.0f;
            if (Vector3Length(bounds_force) > 0) {
                bounds_force = Vector3Scale(Vector3Normalize(bounds_force), 0.3f);
            }

            // Periodic random direction changes
            if (fish->state_timer > wander_time) {
                fish->state_timer = 0.0f;
                fish->target_dir = generate_random_direction(RANDOM_DIRECTION_SPREAD,
                                                             RANDOM_DIRECTION_VERTICAL_SPREAD);
            }

            // Schooling for clownfish pairs
            if (fish->type_id == clownfish_type && school_count == 2) {
                // Cohesion: steer towards group center
                Vector3 to_center = Vector3Subtract(avg_pos, p->pos);
                float dist_to_center = Vector3Length(to_center);
                Vector3 cohesion = dist_to_center > 0.1f ? Vector3Scale(Vector3Normalize(to_center),
                                                                        SCHOOLING_COHESION_WEIGHT)
                                                         : (Vector3){0};

                // Alignment: match average group direction
                Vector3 alignment = Vector3Scale(avg_dir, SCHOOLING_ALIGNMENT_WEIGHT);

                // Separation: avoid crowding within the pair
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
                            if (dist > 0 && dist < SEPARATION_DISTANCE) {
                                diff = Vector3Scale(Vector3Normalize(diff), 1.0f / (dist * dist));
                                separation = Vector3Add(separation, diff);
                                sep_count++;
                            }
                        }
                    }
                }
                if (sep_count > 0) {
                    separation = Vector3Scale(separation, 1.0f / sep_count);
                }
                separation = Vector3Scale(separation, SCHOOLING_SEPARATION_WEIGHT);

                // Combine schooling forces with random and environmental
                Vector3 schooling_force = Vector3Add(Vector3Add(cohesion, alignment), separation);
                fish->target_dir = Vector3Normalize(Vector3Add(
                    fish->target_dir,
                    Vector3Add(schooling_force, Vector3Add(general_separation, bounds_force))));
            } else {
                // Individual behavior: blend wandering with environmental forces
                fish->target_dir = Vector3Normalize(
                    Vector3Add(fish->target_dir, Vector3Add(general_separation, bounds_force)));
            }

            // Smooth rotation and movement towards target
            Vector3 clamped_target = fish->target_dir;
            clamped_target.y = Clamp(clamped_target.y, -sinf(PI / 12.0f), sinf(PI / 12.0f));
            clamped_target = Vector3Normalize(clamped_target);

            float target_yaw = atan2f(clamped_target.z, -clamped_target.x);
            float target_pitch = asinf(clamped_target.y);

            float delta_yaw = target_yaw - rot->yaw;
            delta_yaw = fmodf(delta_yaw + PI, 2 * PI) - PI;
            rot->yaw += delta_yaw * 0.1f;
            rot->pitch += (target_pitch - rot->pitch) * 0.1f;

            rot->pitch = Clamp(rot->pitch, -PI / 12.0f, PI / 12.0f);

            Vector3 facing_dir = (Vector3){-cosf(rot->yaw) * cosf(rot->pitch), sinf(rot->pitch),
                                           sinf(rot->yaw) * cosf(rot->pitch)};
            vel->vel = Vector3Scale(facing_dir, speed);

            // Small chance to idle
            if ((float)rand() / RAND_MAX < SWIMMING_IDLE_CHANCE) {
                fish->state = FISH_IDLE;
                fish->state_timer = 0.0f;
                fish->target_dir = generate_random_direction(0.5f, 0.2f);
            }
        }
    }
}