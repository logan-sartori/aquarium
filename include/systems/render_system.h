#pragma once
#include "ecs/world.h"
#include "core/assets.h"
#include "systems/lighting_system.h"
#include "raylib.h"
#include "game/scene.h"

typedef struct {
    Camera camera;
    Lighting *lighting;
    Assets *assets;
    Scene *scene;
} FrameContext;

void render_system(World* w, FrameContext ctx);
