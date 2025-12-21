/**
 * @file behavior_system.h
 * @brief AI behavior system for fish entities.
 *
 * Implements fish behavior patterns including wandering, following,
 * and responding to environmental stimuli.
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