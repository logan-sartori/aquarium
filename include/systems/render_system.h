#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "raylib.h"
#include "systems/lighting_system.h"

typedef struct {
    Camera camera;
    Lighting *lighting;
    Assets *assets;
} FrameContext;

void render_system(World *w, FrameContext ctx);
