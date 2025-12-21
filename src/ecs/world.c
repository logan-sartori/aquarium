/**
 * @file world.c
 * @brief Implementation of the ECS World management.
 */

#include "ecs/world.h"
#include "core/constants.h"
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
 *
 * Allocates a new entity ID, marks it alive, and assigns a generation counter.
 *
 * @param w ECS World.
 * @return New entity ID or INVALID_ENTITY if limit reached.
 */
Entity world_new_entity(World *w) {
    if (w->next_index >= MAX_ENTITIES)
        return INVALID_ENTITY;

    u32 id = w->next_index++;
    w->alive[id] = true;
    return make_entity(id, w->generations[id]);
}

/**
 * @brief Destroys an entity and cleans up its components.
 *
 * Marks the entity as dead, removes it from all component sets (if present),
 * and adds the ID to the free pool for reuse.
 *
 * @param w ECS World.
 * @param e Entity to destroy.
 */
void world_destroy_entity(World *w, Entity e) {
    u32 idx = entity_index(e);
    if (!w->alive[idx])
        return;
    w->alive[idx] = false;
    // Remove from all sets (only if the entity has the component)
    if (PositionSet_try_get(&w->positions, idx))
        PositionSet_remove(&w->positions, idx);
    if (ModelSet_try_get(&w->models, idx))
        ModelSet_remove(&w->models, idx);
    if (VelocitySet_try_get(&w->velocities, idx))
        VelocitySet_remove(&w->velocities, idx);
    if (RotationSet_try_get(&w->rotations, idx))
        RotationSet_remove(&w->rotations, idx);
    if (FishSet_try_get(&w->fish, idx))
        FishSet_remove(&w->fish, idx);
    if (FoodSet_try_get(&w->foods, idx))
        FoodSet_remove(&w->foods, idx);
    if (AnimationSet_try_get(&w->animations, idx))
        AnimationSet_remove(&w->animations, idx);
    // Add to free list
    w->free_stack[w->free_count++] = idx;
}
