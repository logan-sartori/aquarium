/**
 * @file game_context.h
 * @brief Global game state and configuration data.
 *
 * Contains tables of fish and prop types that define the game's content.
 */

#pragma once
#include "game/fish_types.h"
#include "game/prop_types.h"

/**
 * @struct GameContext
 * @brief Container for game configuration data.
 */
typedef struct {
    FishTypeTable fish_types;
    PropTypeTable prop_types;
} GameContext;

/**
 * @brief Initializes the game context.
 * @param gc Pointer to GameContext to initialize
 */
void game_context_init(GameContext *gc);