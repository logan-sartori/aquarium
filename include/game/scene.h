#pragma once
#include "core/assets.h"
#include "raylib.h"

typedef struct {
    float width;
    float depth;
    float height;

    int ground_model_id;
    Vector3 ground_pos;

    Color water_top;
    Color water_bottom;
    Color fog_color;
} Scene;

void scene_init_default(Scene *s);

void scene_render(const Scene *s, Assets *assets);
