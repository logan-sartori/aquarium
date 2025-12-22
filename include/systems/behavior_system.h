/**
 * @file behavior_system.h
 * @brief AI behavior system for fish entities.
 *
 * Implements simple fish behavior with idle hovering and swimming with basic avoidance.
 */

#pragma once
#include "ecs/world.h"
#include "game/game_context.h"

/**
 * @brief Updates AI behavior for fish entities.
 * @param w Pointer to ECS World
 * @param gc Pointer to GameContext for behavior parameters
 */
void behavior_system(World *w, const GameContext *gc);