#include "game/scene.h"
#include "game/prop_types.h"
#include "game/spawn.h"
#include <string.h>

static void scene_create_prop(Scene *s, const char *name, Vector3 pos) {
    strncpy(s->props[s->prop_count].prop_name, name, sizeof(s->props[s->prop_count].prop_name) - 1);
    s->props[s->prop_count].pos = pos;
    s->prop_count++;
}

static void scene_create_fish(Scene *s, const char *name, Vector3 pos) {
    strncpy(s->fish[s->fish_count].fish_name, name, sizeof(s->fish[s->fish_count].fish_name) - 1);
    s->fish[s->fish_count].pos = pos;
    s->fish_count++;
}

void scene_init_default(Scene *s) {
    memset(s, 0, sizeof(Scene));

    s->width = 50.0f;
    s->depth = 25.0f;
    s->height = 20.0f;

    s->ground_pos = (Vector3){0, 0, 0};
    s->back_wall_pos = (Vector3){0, 10, -20};

    s->water_top = (Color){90, 150, 220, 255};
    s->water_bottom = (Color){20, 40, 90, 255};
    s->fog_color = (Color){80, 120, 180, 255};

    scene_create_fish(s, "clownfish", (Vector3){0, 5, 0});

    scene_create_prop(s, "rock_small", (Vector3){-5, 2.5f, 3});
    scene_create_prop(s, "rock_small", (Vector3){-5.5, 2.5f, 3});
    scene_create_prop(s, "rock_small", (Vector3){-5.5, 2.5f, 5});
    scene_create_prop(s, "rock_small", (Vector3){-6, 3.0f, 4});
}

void scene_render(const Scene *s, Assets *assets) {
    Model *ground = assets_get_model(assets, s->ground_model_id);
    if (ground)
        DrawModel(*ground, s->ground_pos, .5f, WHITE);
}

void scene_spawn_entities(const Scene *s, World *w) {
    for (int i = 0; i < s->prop_count; i++) {
        int type = prop_type_index_by_name(&w->prop_types, s->props[i].prop_name);

        if (type >= 0) {
            spawn_prop(w, type, s->props[i].pos);
        } else {
            TraceLog(LOG_ERROR, "Unknown prop type '%s'", s->props[i].prop_name);
        }
    }

    for (int i = 0; i < s->fish_count; i++) {
        int type = fish_type_index_by_name(&w->fish_types, s->fish[i].fish_name);

        if (type >= 0) {
            spawn_fish(w, type, s->fish[i].pos);
        } else {
            TraceLog(LOG_ERROR, "Unknown fish type '%s'", s->fish[i].fish_name);
        }
    }
}
