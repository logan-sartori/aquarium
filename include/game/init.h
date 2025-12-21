#pragma once
#include "ecs/world.h"
#include "game/game_context.h"
#include "core/assets.h"
#include "systems/lighting_system.h"
#include "game/scene.h"

typedef struct {
    World world;
    GameContext game_context;
    Assets assets;
    Lighting lighting;
    Scene scene;
} GameState;

void init_game(GameState *gs);