/**
 * @file animation_system.h
 * @brief Animation system for updating model animations.
 *
 * Processes entities with AnimationData components to advance animation
 * frames based on time and update model bone transforms.
 */

#pragma once
#include "core/assets.h"
#include "ecs/world.h"

/**
 * @brief Updates animation state for all animated entities.
 * @param w Pointer to ECS World
 * @param assets Pointer to Assets system for animation data
 */
void animation_system(World *w, Assets *assets);