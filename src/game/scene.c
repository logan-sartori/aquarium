#include "game/scene.h"

void scene_init_default(Scene *s, Assets *assets) {
    s->width = 50.0f;
    s->depth = 25.0f;
    s->height = 20.0f;

    s->ground_model_id = assets_register_model(assets, "assets/ground_sand.glb");

    s->back_wall_model_id = assets_register_model(assets, "assets/back_wall.glb");

    s->ground_pos = (Vector3){0, 0, 0};
    s->back_wall_pos = (Vector3){0, 10, -20};

    s->water_top = (Color){90, 150, 220, 255};
    s->water_bottom = (Color){20, 40, 90, 255};
    s->fog_color = (Color){80, 120, 180, 255};
}

void scene_render(const Scene *s, Assets *assets) {
    Model *ground = assets_get_model(assets, s->ground_model_id);
    if (ground)
        DrawModel(*ground, s->ground_pos, 1.0f, WHITE);

    Model *back = assets_get_model(assets, s->back_wall_model_id);
    if (back)
        DrawModel(*back, s->back_wall_pos, 1.0f, WHITE);
}
