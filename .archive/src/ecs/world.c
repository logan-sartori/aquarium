#include "ecs/world.h"
#include "constants.h"
#include "game/fish_types.h"
#include <raylib.h>

static void remove_all_components(World *w, int id) {
    // if (PositionSet_has(&w->positions, id))
    //     PositionSet_remove(&w->positions, id);
    // if (VelocitySet_has(&w->velocities, id))
    //     VelocitySet_remove(&w->velocities, id);
    // if (ModelSet_has(&w->models, id))
    //     ModelSet_remove(&w->models, id);
    // if (AiSet_has(&w->ais, id))
    //     AiSet_remove(&w->ais, id);
    // if (CollisionSet_has(&w->collisions, id))
    //     CollisionSet_remove(&w->collisions, id);
    // if (UiButtonSet_has(&w->ui_buttons, id))
    //     UiButtonSet_remove(&w->ui_buttons, id);
    // if (UiLabelSet_has(&w->ui_labels, id))
    //     UiLabelSet_remove(&w->ui_labels, id);
}

void world_init(World *w) {
    w->next_index = 1;
    w->free_count = 0;

    for (int i = 0; i < MAX_ENTITIES; i++) {
        w->generations[i] = 0;
        w->alive[i] = false;
    }

    w->fish_types.count = 0;
    if (!fish_types_load(&w->fish_types, FISH_TYPES_PATH)) {
        TraceLog(LOG_ERROR, "Failed to load fish types: %s", FISH_TYPES_PATH);
        w->fish_types.count = 0;
    }

    PositionSet_init(&w->positions);
    VelocitySet_init(&w->velocities);
    ModelSet_init(&w->models);
    AiSet_init(&w->ais);
    CollisionSet_init(&w->collisions);
    UiButtonSet_init(&w->ui_buttons);
    UiLabelSet_init(&w->ui_labels);
    FishStatsSet_init(&w->fish_stats);
    FishAgeSet_init(&w->fish_ages);
}

void world_clear(World *w) {
    /* Keep generations so stale handles remain invalid; reset alive and component sets. */
    for (int i = 0; i < MAX_ENTITIES; i++)
        w->alive[i] = false;

    w->next_index = 1;
    w->free_count = 0;

    PositionSet_init(&w->positions);
    VelocitySet_init(&w->velocities);
    ModelSet_init(&w->models);
    AiSet_init(&w->ais);
    CollisionSet_init(&w->collisions);
    UiButtonSet_init(&w->ui_buttons);
    UiLabelSet_init(&w->ui_labels);
    FishStatsSet_init(&w->fish_stats);
    FishAgeSet_init(&w->fish_ages);
}

Entity world_new_entity(World *w) {
    uint32_t id = 0;

    if (w->free_count > 0) {
        id = w->free_stack[--w->free_count];
    } else {
        if (w->next_index >= MAX_ENTITIES)
            return INVALID_ENTITY;
        id = w->next_index++;
    }

    w->alive[id] = true;
    return make_entity(id, w->generations[id]);
}

bool world_is_alive(const World *w, Entity e) {
    uint32_t id = entity_index(e);
    if (id >= MAX_ENTITIES)
        return false;
    return w->alive[id] && w->generations[id] == entity_generation(e);
}

void world_destroy_entity(World *w, Entity e) {
    int32_t id = entity_index(e);
    if (id >= MAX_ENTITIES)
        return;
    if (!world_is_alive(w, e))
        return;

    remove_all_components(w, (int)id);
    w->alive[id] = false;

    w->generations[id]++;

    if (w->free_count < MAX_ENTITIES)
        w->free_stack[w->free_count++] = id;
}
