#pragma once
#include "core/assets.h"

typedef struct {
    float width;  // aquarium width in units
    float depth;  // aquarium depth in units
    float height; // aquarium height in units
} Scene;

void scene_init_default(Scene *s);

void scene_render(const Scene *s, Assets *assets);
