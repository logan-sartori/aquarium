/**
 * @file world.h
 * @brief ECS World containing all entities and their components.
 *
 * The World manages entity lifecycle and provides storage for all component
 * types. It uses sparse sets for efficient component storage and retrieval.
 */

#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "core/constants.h"
#include "ecs/components.h"
#include "ecs/entity.h"
#include "ecs/sparse_set.h"
#include "game/fish_types.h"
#include "game/prop_types.h"

// Declare sparse sets for each component type
DECLARE_SPARSE_SET(Position, PositionSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(RenderModel, ModelSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(Velocity, VelocitySet, MAX_ENTITIES)
DECLARE_SPARSE_SET(Rotation, RotationSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(Fish, FishSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(Food, FoodSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(AnimationData, AnimationSet, MAX_ENTITIES)

/**
 * @struct World
 * @brief Container for all ECS data.
 *
 * Manages entity IDs, generations, and component storage. Uses a free list
 * for efficient entity reuse.
 */
typedef struct {
    u32 generations[MAX_ENTITIES]; /**< Generation counters for each entity index */
    bool alive[MAX_ENTITIES];

    u32 next_index;
    u32 free_stack[MAX_ENTITIES]; /**< Stack of freed entity indices */
    u32 free_count;               /**< Number of freed indices available */

    PositionSet positions;
    ModelSet models;
    VelocitySet velocities;
    RotationSet rotations;
    FishSet fish;
    FoodSet foods;
    AnimationSet animations;
} World;

/**
 * @brief Initializes the ECS world.
 * @param w Pointer to World struct to initialize
 */
void world_init(World *w);

/**
 * @brief Creates a new entity in the world.
 * @param w Pointer to World struct
 * @return New entity ID
 */
Entity world_new_entity(World *w);
void world_destroy_entity(World *w, Entity e);
