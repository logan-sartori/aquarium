#pragma once
#include "ecs/world.h"
#include "core/assets.h"
#include "systems/lighting_system.h"
#include "raylib.h"

typedef struct {
    Camera camera;
    Lighting *lighting;
    Assets* assets;
} FrameContext;

void render_system(World* w, FrameContext ctx);
