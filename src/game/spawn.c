#include "game/spawn.h"

Entity spawn_fish(World *w, const GameContext *gc, int type_id, Vector3 pos) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    if (type_id < 0 || type_id >= gc->fish_types.count)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});

    int model_id = gc->fish_types.types[type_id].model_id;
    RenderModel rm = {.model_id = model_id, .scale = gc->fish_types.types[type_id].scale};
    ModelSet_add(&w->models, id, rm);

    return e;
}

Entity spawn_prop(World *w, const GameContext *gc, int prop_type_id, Vector3 pos) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    if (prop_type_id < 0 || prop_type_id >= gc->prop_types.count)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});

    int model_id = gc->prop_types.types[prop_type_id].model_id;
    ModelSet_add(&w->models, id, (RenderModel){.model_id = model_id, .scale = 1.0f});

    return e;
}
