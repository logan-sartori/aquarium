#include "ecs/world.h"
#include "core/constants.h"
#include <string.h>

// Initialize the ECS world with zeroed memory and component storage
// Sets up sparse sets for all component types used in the simulation
void world_init(World *w) {
    memset(w, 0, sizeof(*w)); // clear all world data
    w->next_index = 1;        // start entity indices from 1 (0 is invalid)

    // Initialize all component storage systems
    PositionSet_init(&w->positions);
    ModelSet_init(&w->models);
    VelocitySet_init(&w->velocities);
    RotationSet_init(&w->rotations);
    FishSet_init(&w->fish);

    AnimationSet_init(&w->animations);
}

// Allocate a new entity with a unique index and generation counter
// Returns INVALID_ENTITY if the maximum number of entities is reached
Entity world_new_entity(World *w) {
    if (w->next_index >= MAX_ENTITIES)
        return INVALID_ENTITY; // cannot create more entities

    u32 id = w->next_index++;                   // allocate next available index
    w->alive[id] = true;                        // mark entity as alive
    return make_entity(id, w->generations[id]); // create entity with current generation
}
