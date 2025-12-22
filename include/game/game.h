#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/game_context.h"
#include "systems/lighting_system.h"

typedef struct {
    World world;                    // ECS world containing all entities and components
    GameContext game_context;       // game configuration and type tables
    Assets assets;                  // loaded 3D models and textures
    Lighting lighting;              // lighting configuration for rendering
    RenderTexture2D render_texture; // low-res render texture for PS1-style upscaling
    bool ps1_effect_enabled;        // toggle for PS1-style rendering effect
} GameState;

void init_game(GameState *gs);