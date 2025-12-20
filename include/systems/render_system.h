#pragma once
#include "ecs/world.h"
#include "core/assets.h"
#include "raylib.h"

typedef struct {
    Camera camera;
    Assets* assets;
} FrameContext;

void render_system(World* w, FrameContext ctx);
