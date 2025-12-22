#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/game_context.h"
#include "raylib.h"
#include "systems/lighting_system.h"

typedef struct {
    Camera camera;
    Lighting *lighting;
    Assets *assets;
    GameContext *game_context;
    bool show_hitboxes;
} FrameContext;

void render_system(World *w, FrameContext ctx);
