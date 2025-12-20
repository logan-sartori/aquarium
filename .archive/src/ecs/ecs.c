#include "ecs/ecs.h"
#include "ecs/entity.h"
#include <string.h>

Entity create_fish(World *w, int type_id, Vector3 pos, Vector3 vel, Model *model, Vector3 size) {
    if (type_id < 0 || type_id >= w->fish_types.count)
        return INVALID_ENTITY;

    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});
    VelocitySet_add(&w->velocities, id, (Velocity){vel});
    ModelSet_add(&w->models, id, (RenderModel){model});
    AiSet_add(&w->ais, id, (Ai){pos, 0.0f});
    CollisionSet_add(&w->collisions, id, (Collision){size});
    FishStatsSet_add(&w->fish_stats, id, (FishStats){(uint8_t)type_id});
    FishAgeSet_add(&w->fish_ages, id, (FishAge){0.0f});

    return e;
}

Entity create_rock(World *w, Vector3 pos, Model *model, Vector3 size) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    int id = (int)entity_index(e);

    PositionSet_add(&w->positions, id, (Position){pos});
    ModelSet_add(&w->models, id, (RenderModel){model});
    CollisionSet_add(&w->collisions, id, (Collision){size});

    return e;
}

Entity create_button(World *w, Rectangle rect, const char *label) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    UiButton b = {rect, {0}, 0};
    strncpy(b.label, label, sizeof(b.label) - 1);
    b.label[sizeof(b.label) - 1] = '\0';
    UiButtonSet_add(&w->ui_buttons, (int)entity_index(e), b);

    return e;
}

Entity create_label(World *w, Vector2 pos, const char *text, int font_size, Color color) {
    Entity e = world_new_entity(w);
    if (e == INVALID_ENTITY)
        return INVALID_ENTITY;

    UiLabel l = {pos, {0}, font_size, color};
    strncpy(l.text, text, sizeof(l.text) - 1);
    l.text[sizeof(l.text) - 1] = '\0';
    UiLabelSet_add(&w->ui_labels, (int)entity_index(e), l);

    return e;
}
