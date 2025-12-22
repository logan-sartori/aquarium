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
