/**
 * @file spawn.h
 * @brief Low-level entity spawning functions.
 *
 * Provides functions to create individual fish and prop entities with
 * appropriate components and initial state.
 */

#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/game_context.h"
#include "raylib.h"

/**
 * @brief Spawns a fish entity at the specified position.
 * @param w Pointer to ECS World
 * @param gc Pointer to GameContext
 * @param assets Pointer to Assets system
 * @param type_id Fish type index
 * @param pos Spawn position
 * @return New entity ID
 */
Entity spawn_fish(World *w, const GameContext *gc, Assets *assets, int type_id, Vector3 pos);

/**
 * @brief Spawns a prop entity at the specified position.
 * @param w Pointer to ECS World
 * @param gc Pointer to GameContext
 * @param assets Pointer to Assets system
 * @param type_id Prop type index
 * @param pos Spawn position
 * @return New entity ID
 */
Entity spawn_prop(World *w, const GameContext *gc, Assets *assets, int prop_type_id, Vector3 pos);

/**
 * @brief Spawns initial entities for the game world.
 * @param w Pointer to ECS World
 * @param gc Pointer to GameContext with type definitions
 * @param assets Pointer to Assets system
 */
void spawn_entities(World *w, const GameContext *gc, Assets *assets);
