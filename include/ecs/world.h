#pragma once
#include <stdint.h>
#include <stdbool.h>

#include "core/constants.h"
#include "ecs/entity.h"
#include "ecs/components.h"
#include "ecs/sparse_set.h"
#include "game/fish_types.h"
#include "game/prop_types.h"

DECLARE_SPARSE_SET(Position,     PositionSet,   MAX_ENTITIES)
DECLARE_SPARSE_SET(RenderModel, ModelSet,     MAX_ENTITIES)
DECLARE_SPARSE_SET(Velocity,     VelocitySet,  MAX_ENTITIES)
DECLARE_SPARSE_SET(Fish,         FishSet,      MAX_ENTITIES)
DECLARE_SPARSE_SET(AnimationData, AnimationSet, MAX_ENTITIES)

typedef struct {
    u32 generations[MAX_ENTITIES];
    bool     alive[MAX_ENTITIES];

    u32 next_index;
    u32 free_stack[MAX_ENTITIES];
    u32 free_count;

    PositionSet positions;
    ModelSet    models;
    VelocitySet velocities;
    FishSet     fish;
    AnimationSet animations;
} World;

void   world_init(World* w);
Entity world_new_entity(World* w);
