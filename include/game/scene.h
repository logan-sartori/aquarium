// scene.h
#pragma once
#include "raylib.h"
#include "core/assets.h"

typedef struct {
    // tank dimensions
    float width;
    float depth;
    float height;

    // ground
    int ground_model_id;
    Vector3 ground_pos;

    // back wall
    int back_wall_model_id;
    Vector3 back_wall_pos;

    // water visuals
    Color water_top;
    Color water_bottom;
    Color fog_color;

} Scene;


void scene_init_default(Scene *s, Assets *assets);
void scene_render(const Scene *s, Assets *assets);
