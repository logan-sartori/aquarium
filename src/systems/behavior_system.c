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

/**
 * @brief Updates AI behavior for fish entities.
 *
 * Processes each fish entity to determine its next movement based on current state,
 * nearby entities, and environmental factors. Updates target directions, rotations,
 * and velocities for natural locomotion.
 */
void behavior_system(World *w, const GameContext *gc) {
    float dt = GetFrameTime();

    // Compute schooling data for clownfish (type 0)
    // WHY: Schooling fish coordinate movement for safety and efficiency.
    // HOW: Calculate group center and average velocity/direction for cohesion and alignment forces.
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

        // Fish behavior states: IDLE (hovering) and SWIMMING (active movement)
        // WHY: Fish alternate between resting and active phases for realism.
        if (fish->state == FISH_IDLE) {
            // WHY: Hovering conserves energy and mimics natural pauses.
            // HOW: Move slowly in a stable direction with slight random perturbations.
            vel->vel = Vector3Scale(fish->target_dir, speed * 0.1f);

            // Update rotation to face movement direction
            rot->yaw = atan2f(fish->target_dir.z, -fish->target_dir.x);
            rot->pitch = asinf(Clamp(fish->target_dir.y, -1.0f, 1.0f));
            rot->pitch = Clamp(rot->pitch, -PI / 4.0f, PI / 4.0f);

            // Transition to swimming after random time
            if (fish->state_timer > 5.0f + ((float)rand() / RAND_MAX) * 10.0f) {
                fish->state = FISH_SWIMMING;
                fish->state_timer = 0.0f;
                // Initialize with random direction
                fish->target_dir = Vector3Normalize((Vector3){
                    ((float)rand() / RAND_MAX - 0.5f) * 2.0f,
                    ((float)rand() / RAND_MAX - 0.5f) * 0.5f,
                    ((float)rand() / RAND_MAX - 0.5f) * 2.0f
                });
            }
        } else { // FISH_SWIMMING
            Position *p = PositionSet_try_get(&w->positions, id);
            if (!p) continue;

            // General separation from other entities
            Vector3 general_separation = {0};
            int gen_sep_count = 0;
            for (int j = 0; j < w->positions.dense_count; j++) {
                int id2 = w->positions.dense[j];
                if (id == id2) continue;
                Position *p2 = &w->positions.data[j];
                Vector3 diff = Vector3Subtract(p->pos, p2->pos);
                float dist = Vector3Length(diff);
                if (dist > 0 && dist < 5.0f) {
                    diff = Vector3Scale(Vector3Normalize(diff), 1.0f / (dist * dist));
                    general_separation = Vector3Add(general_separation, diff);
                    gen_sep_count++;
                }
            }
            if (gen_sep_count > 0) {
                general_separation = Vector3Scale(general_separation, 1.0f / gen_sep_count);
            }
            general_separation = Vector3Scale(general_separation, 1.0f);

            // Eat food
            for (int k = 0; k < w->foods.dense_count; k++) {
                int food_id = w->foods.dense[k];
                Position *food_pos = PositionSet_try_get(&w->positions, food_id);
                if (food_pos) {
                    Vector3 to_food = Vector3Subtract(food_pos->pos, p->pos);
                    float dist = Vector3Length(to_food);
                    if (dist < 1.0f) { // eat range
                        // Eat: increase scale
                        RenderModel *rm = ModelSet_try_get(&w->models, id);
                        if (rm) rm->scale += 0.05f;
                        // Destroy food
                        world_destroy_entity(w, make_entity(food_id, w->generations[food_id]));
                        break; // eat one per frame
                    }
                }
            }

            // Bounds avoidance
            Vector3 bounds_force = {0};
            if (p->pos.x < -20.0f) bounds_force.x = 1.0f;
            else if (p->pos.x > 20.0f) bounds_force.x = -1.0f;
            if (p->pos.z < -10.0f) bounds_force.z = 1.0f;
            else if (p->pos.z > 10.0f) bounds_force.z = -1.0f;
            if (p->pos.y < 2.0f) bounds_force.y = 1.0f;
            else if (p->pos.y > 18.0f) bounds_force.y = -1.0f;
            if (Vector3Length(bounds_force) > 0) {
                bounds_force = Vector3Scale(Vector3Normalize(bounds_force), 0.3f);
            }

            // Food attraction: Seek nearest food for feeding behavior
            // WHY: Fish are motivated by hunger; this creates dynamic pursuit.
            // HOW: Find closest food within range and generate attraction vector.
            Vector3 food_attraction = {0};
            float min_food_dist = 15.0f; // Maximum seek distance
            for (int k = 0; k < w->foods.dense_count; k++) {
                int food_id = w->foods.dense[k];
                Position *food_pos = PositionSet_try_get(&w->positions, food_id);
                if (food_pos) {
                    Vector3 to_food = Vector3Subtract(food_pos->pos, p->pos);
                    float dist = Vector3Length(to_food);
                    if (dist > 0 && dist < min_food_dist) {
                        min_food_dist = dist;
                        food_attraction = Vector3Normalize(to_food);
                    }
                }
            }
            food_attraction = Vector3Scale(food_attraction, 1.0f); // Strong motivation weight

            // Schooling vs. Individual Behavior
            // WHY: Group fish exhibit coordinated movement; singles wander freely.
            if (fish->type_id == clownfish_type && school_count > 1) {
                // WHY: Boids algorithm-inspired schooling for realistic group dynamics.
                // HOW: Combine steering forces (Reynolds' rules) to guide movement.

                // Cohesion: Steer towards group center to stay together
                Vector3 to_center = Vector3Subtract(avg_pos, p->pos);
                float dist_to_center = Vector3Length(to_center);
                Vector3 cohesion = dist_to_center > 0.1f ? Vector3Scale(Vector3Normalize(to_center), 0.3f) : (Vector3){0};

                // Alignment: Match average group direction for synchronized movement
                Vector3 alignment = Vector3Scale(avg_dir, 0.3f);

                // Separation: Avoid crowding by repelling from nearby fish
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
                                // Inverse square law for stronger repulsion at closer distances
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
                separation = Vector3Scale(separation, 0.3f);

                // Combine all forces: schooling + food + bounds
                Vector3 total_force = Vector3Add(Vector3Add(cohesion, alignment), separation);
                total_force = Vector3Add(total_force, food_attraction);
                total_force = Vector3Add(total_force, bounds_force);
                if (Vector3Length(total_force) > 0) {
                    fish->target_dir = Vector3Normalize(total_force);
                } else {
                    // Fallback if no forces apply
                    fish->target_dir = Vector3Normalize((Vector3){
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f,
                        ((float)rand() / RAND_MAX - 0.5f) * 0.5f,
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f
                    });
                }
            } else {
                // Individual behavior for non-schooling or solo fish
                // WHY: Solo fish explore randomly but still respond to environment.
                // HOW: Periodic random direction changes, blended with avoidance forces.
                if (fish->state_timer > wander_time) {
                    fish->state_timer = 0.0f;
                    fish->target_dir = Vector3Normalize((Vector3){
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f,
                        ((float)rand() / RAND_MAX - 0.5f) * 0.5f,
                        ((float)rand() / RAND_MAX - 0.5f) * 2.0f
                    });
                }
                // Blend wandering with environmental forces
                fish->target_dir = Vector3Normalize(Vector3Add(fish->target_dir, Vector3Add(general_separation, Vector3Add(bounds_force, food_attraction))));
            }

            // Smooth rotation and movement towards target
            // WHY: Fish turn gradually, not instantly, for natural motion.
            // HOW: Interpolate current facing to target direction, then derive velocity.

            // Calculate current facing direction from rotation (adjusted for model orientation)
            Vector3 current_dir = (Vector3){
                -cosf(rot->yaw) * cosf(rot->pitch),
                sinf(rot->pitch),
                sinf(rot->yaw) * cosf(rot->pitch)
            };

            // Smoothly interpolate to target direction
            Vector3 new_dir = Vector3Lerp(current_dir, fish->target_dir, 0.2f);
            new_dir = Vector3Normalize(new_dir);

            // Update rotation to match new direction
            rot->yaw = atan2f(new_dir.z, -new_dir.x);
            rot->pitch = asinf(Clamp(new_dir.y, -1.0f, 1.0f));
            rot->pitch = Clamp(rot->pitch, -PI / 4.0f, PI / 4.0f); // Prevent extreme angles

            // Set velocity based on facing direction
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