#include "game/spawn.h"

Entity spawn_fish(World *w, int type_id, Vector3 pos) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY) return INVALID_ENTITY;

    int id = (int)entity_index(e);
    PositionSet_add(&w->positions, id, (Position){pos});
    ModelSet_add(&w->models, id, (RenderModel){(uint8_t)type_id});
    return e;
}
