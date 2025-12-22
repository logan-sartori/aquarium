#include "systems/behavior_system.h"
#include "core/constants.h"
#include "raymath.h"
#include <math.h>
#include <stdlib.h>

// Generate a random normalized direction vector with specified horizontal and vertical spreads
// Used for wandering behavior to create natural-looking movement patterns
static Vector3 generate_random_direction(float horizontal_spread, float vertical_spread) {
    return Vector3Normalize((Vector3){((float)rand() / RAND_MAX - 0.5f) * horizontal_spread,
                                      ((float)rand() / RAND_MAX - 0.5f) * vertical_spread,
                                      ((float)rand() / RAND_MAX - 0.5f) * horizontal_spread});
}

// Calculate separation force to prevent crowding by pushing away from nearby entities
// Uses inverse square law to create stronger repulsion at closer distances
static Vector3 calculate_separation_force(World *w, Vector3 pos, int exclude_id, float max_dist) {
    Vector3 separation = {0}; // accumulated separation vector
    int count = 0;            // number of neighbors affecting separation
    for (int j = 0; j < w->positions.dense_count; j++) {
        int id2 = w->positions.dense[j];
        if (id2 == exclude_id) // don't separate from self
            continue;

        Position *p2 = &w->positions.data[j];
        Vector3 diff = Vector3Subtract(pos, p2->pos); // vector from neighbor to self
        float dist = Vector3Length(diff);
        if (dist > 0 && dist < max_dist) { // within separation range
            // Apply inverse square force: stronger when closer
            diff = Vector3Scale(Vector3Normalize(diff), 1.0f / (dist * dist));
            separation = Vector3Add(separation, diff);
            count++;
        }
    }
    if (count > 0) {
        separation = Vector3Scale(separation, 1.0f / count); // average the forces
    }
    return separation;
}

// Update fish behaviors including wandering, separation, and schooling
// Processes all fish entities to simulate realistic aquatic movement patterns
void behavior_system(World *w, const GameContext *gc) {
    float dt = GetFrameTime(); // time delta for frame-rate independent updates

    // Calculate schooling metrics for clownfish: average position and direction
    int clownfish_type = fish_type_index_by_name(&gc->fish_types, "clownfish");
    Vector3 sum_pos = {0}; // sum of positions for averaging
    Vector3 sum_vel = {0}; // sum of velocities for averaging
    int school_count = 0;  // number of clownfish in school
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
    // Compute average position and direction for schooling behavior
    Vector3 avg_pos = school_count > 0 ? Vector3Scale(sum_pos, 1.0f / school_count) : (Vector3){0};
    Vector3 avg_vel = school_count > 0 ? Vector3Scale(sum_vel, 1.0f / school_count) : (Vector3){0};
    float avg_vel_len = Vector3Length(avg_vel);
    Vector3 avg_dir = // normalized average direction, default forward if no movement
        avg_vel_len > 0 ? Vector3Scale(avg_vel, 1.0f / avg_vel_len) : (Vector3){0, 0, 1};

    // Process each fish's behavior based on its current state
    for (int i = 0; i < w->fish.dense_count; i++) {
        int id = w->fish.dense[i];
        Velocity *vel = VelocitySet_try_get(&w->velocities, id);
        Rotation *rot = RotationSet_try_get(&w->rotations, id);
        Fish *fish = &w->fish.data[i];

        if (!vel || !rot || fish->type_id < 0 || fish->type_id >= gc->fish_types.count)
            continue; // skip invalid fish

        const FishType *type = &gc->fish_types.types[fish->type_id];
        float speed = type->speed;             // base swimming speed
        float wander_time = type->wander_time; // how often to change direction

        fish->state_timer += dt; // advance state timer

        if (fish->state == FISH_IDLE) {
            // Idle state: slow drifting with occasional direction changes
            // Fish move slowly in a fixed direction, simulating resting behavior
            vel->vel = Vector3Scale(fish->target_dir, speed * IDLE_SPEED_MULTIPLIER);

            // Set rotation to face the target direction
            rot->yaw = atan2f(fish->target_dir.z, -fish->target_dir.x);
            rot->pitch = 0.0f; // keep level when idle

            // Transition to swimming after idle duration
            if (fish->state_timer > IDLE_DURATION) {
                fish->state = FISH_SWIMMING;
                fish->state_timer = 0.0f;
            }
        } else if (fish->state == FISH_SWIMMING) {
            // Swimming state: active movement with steering behaviors
            Position *p = PositionSet_try_get(&w->positions, id);
            if (!p)
                continue;

            // Calculate separation force to avoid other entities
            Vector3 general_separation =
                calculate_separation_force(w, p->pos, id, SEPARATION_DISTANCE);
            general_separation = Vector3Scale(general_separation, GENERAL_SEPARATION_WEIGHT);

            // Calculate boundary avoidance force to keep fish within aquarium
            Vector3 bounds_force = {0};
            if (p->pos.x < -(TANK_WIDTH / 2 - BOUNDS_INNER_MARGIN))
                bounds_force.x = 1.0f; // push right
            else if (p->pos.x > (TANK_WIDTH / 2 - BOUNDS_INNER_MARGIN))
                bounds_force.x = -1.0f; // push left
            if (p->pos.z < -(TANK_DEPTH / 2 - BOUNDS_INNER_MARGIN))
                bounds_force.z = 1.0f; // push forward
            else if (p->pos.z > (TANK_DEPTH / 2 - BOUNDS_INNER_MARGIN))
                bounds_force.z = -1.0f; // push back
            if (p->pos.y < BOUNDS_INNER_MARGIN)
                bounds_force.y = 1.0f; // push up
            else if (p->pos.y > (TANK_HEIGHT - BOUNDS_INNER_MARGIN))
                bounds_force.y = -1.0f; // push down
            if (Vector3Length(bounds_force) > 0) {
                bounds_force = Vector3Scale(Vector3Normalize(bounds_force),
                                            BOUNDS_FORCE_SCALE); // normalize and scale
            }

            // Periodically change target direction for natural wandering behavior
            if (fish->state_timer > wander_time) {
                fish->state_timer = 0.0f;
                fish->target_dir = generate_random_direction(RANDOM_DIRECTION_SPREAD,
                                                             RANDOM_DIRECTION_VERTICAL_SPREAD);
            }

            // Apply schooling behavior for clownfish when there are exactly two in the tank
            if (fish->type_id == clownfish_type && school_count == 2) {
                // Cohesion: steer towards center of mass of schoolmates
                Vector3 to_center = Vector3Subtract(avg_pos, p->pos);
                float dist_to_center = Vector3Length(to_center);
                Vector3 cohesion = dist_to_center > 0.1f ? Vector3Scale(Vector3Normalize(to_center),
                                                                        SCHOOLING_COHESION_WEIGHT)
                                                         : (Vector3){0};

                // Alignment: steer towards average heading of schoolmates
                Vector3 alignment = Vector3Scale(avg_dir, SCHOOLING_ALIGNMENT_WEIGHT);

                // Separation: steer away from nearby schoolmates to avoid crowding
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

                // Combine schooling forces with other steering forces
                Vector3 schooling_force = Vector3Add(Vector3Add(cohesion, alignment), separation);
                fish->target_dir = Vector3Normalize(Vector3Add(
                    fish->target_dir,
                    Vector3Add(schooling_force, Vector3Add(general_separation, bounds_force))));
            } else {
                // Non-schooling fish only use separation and boundary avoidance
                fish->target_dir = Vector3Normalize(
                    Vector3Add(fish->target_dir, Vector3Add(general_separation, bounds_force)));
            }

            // Clamp vertical movement to prevent unrealistic steep angles
            Vector3 clamped_target = fish->target_dir;
            clamped_target.y = Clamp(clamped_target.y, -sinf(PI / 12.0f), sinf(PI / 12.0f));
            clamped_target = Vector3Normalize(clamped_target);

            // Calculate target rotation angles from target direction
            float target_yaw = atan2f(clamped_target.z, -clamped_target.x);
            float target_pitch = asinf(clamped_target.y);

            // Smoothly interpolate rotation towards target with angular damping
            float delta_yaw = target_yaw - rot->yaw;
            delta_yaw = fmodf(delta_yaw + PI, 2 * PI) - PI; // normalize angle difference
            rot->yaw += delta_yaw * TURN_RATE; // partial turn per frame for smooth movement
            rot->pitch += (target_pitch - rot->pitch) * TURN_RATE;

            rot->pitch = Clamp(rot->pitch, -PI / 12.0f, PI / 12.0f); // limit pitch range

            // Convert rotation to facing direction vector
            Vector3 facing_dir = (Vector3){-cosf(rot->yaw) * cosf(rot->pitch), sinf(rot->pitch),
                                           sinf(rot->yaw) * cosf(rot->pitch)};
            vel->vel = Vector3Scale(facing_dir, speed); // set velocity along facing direction

            // Random chance to enter idle state during swimming
            if ((float)rand() / RAND_MAX < SWIMMING_IDLE_CHANCE) {
                fish->state = FISH_IDLE;
                fish->state_timer = 0.0f;
                fish->target_dir = generate_random_direction(0.5f, 0.2f); // new idle direction
            }
        }
    }
}