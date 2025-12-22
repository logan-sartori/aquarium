/**
 * @file spawn.c
 * @brief Low-level entity spawning functions.
 */

#include "game/spawn.h"
#include "core/assets.h"
#include <stdlib.h>

/**
 * @brief Spawns a fish entity at the specified position.
 *
 * Creates a new fish entity with Position, Velocity, Rotation, Fish, Animation,
 * and RenderModel components. Initializes fish-specific data like state and direction.
 *
 * @param w ECS World to add entity to.
 * @param gc GameContext for fish type data.
 * @param assets Asset system for model loading.
 * @param type_id Index of fish type to spawn.
 * @param pos Initial position.
 * @return New entity ID or INVALID_ENTITY on failure.
 */
Entity spawn_fish(World *w, const GameContext *gc, Assets *assets, int type_id, Vector3 pos) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    if (type_id < 0 || type_id >= gc->fish_types.count)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});
    VelocitySet_add(&w->velocities, id, (Velocity){(Vector3){0, 0, 0}});
    RotationSet_add(&w->rotations, id, (Rotation){0.0f, 0.0f});
    int model_id = gc->fish_types.types[type_id].model_id;
    if (model_id < 0 || !assets_get_model(assets, model_id)) {
        TraceLog(LOG_ERROR, "Failed to spawn fish: invalid or unloaded model for type '%s'",
                 gc->fish_types.types[type_id].name);
        return INVALID_ENTITY;
    }

    FishSet_add(&w->fish, id, (Fish){type_id, FISH_IDLE, 0.0f, (Vector3){0, 0, 1}});

    // Randomize animation start time to prevent synchronization
    float initial_time = 0.0f;
    int anim_count;
    ModelAnimation *animations = assets_get_animations(assets, model_id, &anim_count);
    if (animations && anim_count > 0) {
        ModelAnimation anim = animations[0]; // Assuming anim_index 0
        initial_time = ((float)rand() / RAND_MAX) * anim.frameCount;
    }
    AnimationSet_add(&w->animations, id, (AnimationData){0, initial_time});
    if (model_id < 0 || !assets_get_model(assets, model_id)) {
        TraceLog(LOG_ERROR, "Failed to spawn fish: invalid or unloaded model for type '%s'",
                 gc->fish_types.types[type_id].name);
        return INVALID_ENTITY;
    }

    TraceLog(LOG_INFO, "Spawning fish type '%s' at position (%.2f, %.2f, %.2f)",
             gc->fish_types.types[type_id].name, pos.x, pos.y, pos.z);
    RenderModel rm = {.model_id = model_id, .scale = gc->fish_types.types[type_id].scale};
    ModelSet_add(&w->models, id, rm);

    return e;
}

/**
 * @brief Spawns a prop entity at the specified position.
 */
Entity spawn_prop(World *w, const GameContext *gc, Assets *assets, int prop_type_id, Vector3 pos) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    if (prop_type_id < 0 || prop_type_id >= gc->prop_types.count)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});

    int model_id = gc->prop_types.types[prop_type_id].model_id;
    if (model_id < 0 || !assets_get_model(assets, model_id)) {
        TraceLog(LOG_ERROR, "Failed to spawn prop: invalid or unloaded model for type '%s'",
                 gc->prop_types.types[prop_type_id].name);
        return INVALID_ENTITY;
    }
    ModelSet_add(&w->models, id, (RenderModel){.model_id = model_id, .scale = 1.0f});

    return e;
}

void spawn_entities(World *w, const GameContext *gc, Assets *assets) {
    // Spawn entities directly
    int clownfish_type = fish_type_index_by_name(&gc->fish_types, "clownfish");
    if (clownfish_type >= 0) {
        spawn_fish(w, gc, assets, clownfish_type, (Vector3){-5, 5, 0});
        spawn_fish(w, gc, assets, clownfish_type, (Vector3){5, 5, 0});
    }

    // int rock_type = prop_type_index_by_name(&gc->prop_types, "rock_small");
    // if (rock_type >= 0) {
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-5, 2.5f, 3});
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-5.5, 2.5f, 3});
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-5.5, 2.5f, 5});
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-6, 3.0f, 4});
    // }
}
