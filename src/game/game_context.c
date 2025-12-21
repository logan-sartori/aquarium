/**
 * @file game_context.c
 * @brief Implementation of game context initialization.
 */

#include "game/game_context.h"

/**
 * @brief Initializes the game context.
 */
void game_context_init(GameContext *gc) {
    fish_types_load(&gc->fish_types, FISH_TYPES_PATH);
    prop_types_load(&gc->prop_types, PROP_TYPES_PATH);
}