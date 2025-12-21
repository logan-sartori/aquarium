/**
 * @file world.c
 * @brief Implementation of the ECS World management.
 */

#include "ecs/world.h"
#include "core/constants.h"
#include "game/prop_types.h"
#include <string.h>

/**
 * @brief Initializes the ECS world.
 */
void world_init(World *w) {
    memset(w, 0, sizeof(*w));
    w->next_index = 1;

    PositionSet_init(&w->positions);
    ModelSet_init(&w->models);
    VelocitySet_init(&w->velocities);
    RotationSet_init(&w->rotations);
    FishSet_init(&w->fish);
    FoodSet_init(&w->foods);
    AnimationSet_init(&w->animations);
}

/**
 * @brief Creates a new entity in the world.
 */
Entity world_new_entity(World *w) {
    if (w->next_index >= MAX_ENTITIES)
        return INVALID_ENTITY;

    u32 id = w->next_index++;
    w->alive[id] = true;
    return make_entity(id, w->generations[id]);
}

void world_destroy_entity(World *w, Entity e) {
    u32 idx = entity_index(e);
    if (!w->alive[idx]) return;
    w->alive[idx] = false;
    // Remove from all sets
    PositionSet_remove(&w->positions, idx);
    ModelSet_remove(&w->models, idx);
    VelocitySet_remove(&w->velocities, idx);
    RotationSet_remove(&w->rotations, idx);
    FishSet_remove(&w->fish, idx);
    FoodSet_remove(&w->foods, idx);
    AnimationSet_remove(&w->animations, idx);
    // Add to free list
    w->free_stack[w->free_count++] = idx;
}
