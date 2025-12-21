/**
 * @file spawn_manager.h
 * @brief High-level entity spawning system.
 *
 * Manages the creation and initial placement of entities in the world,
 * including fish and props according to game configuration.
 */

#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/game_context.h"

/**
 * @brief Spawns initial entities for the game world.
 * @param w Pointer to ECS World
 * @param gc Pointer to GameContext with type definitions
 * @param assets Pointer to Assets system
 */
void spawn_entities(World *w, const GameContext *gc, Assets *assets);