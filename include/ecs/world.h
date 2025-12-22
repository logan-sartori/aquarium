#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "core/constants.h"
#include "ecs/components.h"
#include "ecs/entity.h"
#include "ecs/sparse_set.h"

DECLARE_SPARSE_SET(Position, PositionSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(RenderModel, ModelSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(Velocity, VelocitySet, MAX_ENTITIES)
DECLARE_SPARSE_SET(Rotation, RotationSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(Fish, FishSet, MAX_ENTITIES)

DECLARE_SPARSE_SET(AnimationData, AnimationSet, MAX_ENTITIES)

typedef struct {
    u32 generations[MAX_ENTITIES]; // generation counters for entity recycling
    bool alive[MAX_ENTITIES];      // whether each entity index is currently alive

    u32 next_index;               // next available entity index to allocate
    u32 free_stack[MAX_ENTITIES]; // stack of free entity indices
    u32 free_count;               // number of free indices in the stack

    PositionSet positions;  // storage for position components
    ModelSet models;        // storage for render model components
    VelocitySet velocities; // storage for velocity components
    RotationSet rotations;  // storage for rotation components
    FishSet fish;           // storage for fish-specific components

    AnimationSet animations; // storage for animation data components
} World;

void world_init(World *w);

Entity world_new_entity(World *w);
