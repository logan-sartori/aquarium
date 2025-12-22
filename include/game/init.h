#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/game_context.h"
#include "game/scene.h"
#include "systems/lighting_system.h"

typedef struct {
    World world;              // ECS world containing all entities and components
    GameContext game_context; // game configuration and type tables
    Assets assets;            // loaded 3D models and textures
    Lighting lighting;        // lighting configuration for rendering
    Scene scene;              // aquarium scene parameters
} GameState;

void init_game(GameState *gs);