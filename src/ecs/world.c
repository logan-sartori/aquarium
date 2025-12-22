#include "ecs/world.h"
#include "core/constants.h"
#include <string.h>

/// Sets up the ECS world structure to enable efficient component-based entity management,
/// initializing all storage systems for the simulation's data requirements.
void world_init(World *w) {
    // Zero out memory to ensure clean initial state and prevent undefined behavior
    memset(w, 0, sizeof(*w));
    // Reserve index 0 as invalid to catch uninitialized entity errors
    w->next_index = 1;

    // Prepare sparse sets for each component type to support the ECS data model
    PositionSet_init(&w->positions);
    ModelSet_init(&w->models);
    VelocitySet_init(&w->velocities);
    RotationSet_init(&w->rotations);
    FishSet_init(&w->fish);
    AnimationSet_init(&w->animations);
}

/// Creates a new entity with generational indexing to safely reuse IDs
/// after deletion, preventing stale references in long-running simulations.
Entity world_new_entity(World *w) {
    // Enforce entity limit to prevent memory exhaustion and maintain performance
    if (w->next_index >= MAX_ENTITIES)
        return INVALID_ENTITY;

    // Assign next available ID and increment counter for future allocations
    u32 id = w->next_index++;
    // Track entity liveness for validation and cleanup
    w->alive[id] = true;
    // Include generation in entity handle to detect use-after-free
    return make_entity(id, w->generations[id]);
}
