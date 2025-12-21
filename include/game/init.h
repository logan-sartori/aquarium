/**
 * @file init.h
 * @brief Game initialization and main state structure.
 *
 * Defines the main GameState struct containing all subsystems and provides
 * the entry point for initializing the entire game.
 */

#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/game_context.h"
#include "game/scene.h"
#include "systems/lighting_system.h"

/**
 * @struct GameState
 * @brief Main game state containing all subsystems.
 */
typedef struct {
    World world;
    GameContext game_context;
    Assets assets;
    Lighting lighting;
    Scene scene;
} GameState;

/**
 * @brief Initializes all game subsystems.
 * @param gs Pointer to GameState to initialize
 */
void init_game(GameState *gs);