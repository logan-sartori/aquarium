#pragma once

#include "raylib.h"

typedef struct {
    Shader shader;

    // uniform locations
    int view_pos_loc;

    int light_dir_0_loc;
    int light_color_0_loc;
    int light_intensity_0_loc;

    int light_dir_1_loc;
    int light_color_1_loc;
    int light_intensity_1_loc;

    int ambient_loc;

    // values
    Vector3 key_dir;
    Vector3 key_color;
    float   key_intensity;

    Vector3 fill_dir;
    Vector3 fill_color;
    float   fill_intensity;

    float ambient;
} Lighting;

void lighting_init(Lighting *l);
void lighting_apply(const Lighting *l, Camera cam);
