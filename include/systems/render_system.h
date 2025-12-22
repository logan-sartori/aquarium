#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/scene.h"
#include "raylib.h"
#include "systems/lighting_system.h"

typedef struct {
    Camera camera;
    Lighting *lighting;
    Assets *assets;
    Scene *scene;
} FrameContext;

void render_system(World *w, FrameContext ctx);
