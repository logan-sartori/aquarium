#include "game/spawn.h"

Entity spawn_fish(World *w, int type_id, Vector3 pos) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    if (type_id < 0 || type_id >= w->fish_types.count)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});

    int model_id = w->fish_types.types[type_id].model_id;
    if (model_id < 0) {
        ModelSet_add(&w->models, id, (RenderModel){.model_id = (u8)0xFFFF});
    } else {
        ModelSet_add(&w->models, id, (RenderModel){.model_id = (u8)model_id});
    }

    ModelSet_add(&w->models, id, (RenderModel){(uint8_t)type_id});
    return e;
}

Entity spawn_prop(World *w, int prop_type_id, Vector3 pos) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    if (prop_type_id < 0 || prop_type_id >= w->prop_types.count)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});

    int model_id = w->prop_types.types[prop_type_id].model_id;
    if (model_id < 0)
        return e;

    ModelSet_add(&w->models, id, (RenderModel){.model_id = (uint16_t)model_id});
    return e;
}
