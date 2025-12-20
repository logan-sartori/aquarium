#include "ecs/world.h"
#include "core/constants.h"
#include "game/prop_types.h"
#include <string.h>

void world_init(World *w) {
    memset(w, 0, sizeof(*w));
    w->next_index = 1;

    fish_types_load(&w->fish_types, FISH_TYPES_PATH);
    prop_types_load(&w->prop_types, PROP_TYPES_PATH);

    PositionSet_init(&w->positions);
    ModelSet_init(&w->models);
}

Entity world_new_entity(World *w) {
    if (w->next_index >= MAX_ENTITIES)
        return INVALID_ENTITY;

    u32 id = w->next_index++;
    w->alive[id] = true;
    return make_entity(id, w->generations[id]);
}
