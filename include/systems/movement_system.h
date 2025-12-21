/**
 * @file movement_system.h
 * @brief Physics movement system for entity positioning.
 *
 * Updates entity positions based on velocity components, handling
 * basic kinematic movement and position integration.
 */

#pragma once
#include "ecs/world.h"

/**
 * @brief Updates positions of entities with velocity.
 * @param w Pointer to ECS World
 */
void movement_system(World *w);