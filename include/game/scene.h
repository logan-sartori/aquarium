#pragma once
#include "core/assets.h"
#include "raylib.h"

typedef struct {
    float width;  // aquarium width in units
    float depth;  // aquarium depth in units
    float height; // aquarium height in units

    int ground_model_id; // model ID for the ground/sand
    Vector3 ground_pos;  // position of the ground model

    Color water_top;    // color of water at the surface
    Color water_bottom; // color of water at the bottom
    Color fog_color;    // fog color for depth effect
} Scene;

void scene_init_default(Scene *s);

void scene_render(const Scene *s, Assets *assets);
