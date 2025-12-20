#pragma once
#include <stdint.h>
#include <stdbool.h>

#include "constants.h"
#include "ecs/entity.h"
#include "ecs/components.h"
#include "ecs/sparse_set.h"
#include "game/fish_types.h"

DECLARE_SPARSE_SET(Position,    PositionSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(RenderModel, ModelSet,    MAX_ENTITIES)

typedef struct {
    uint32_t generations[MAX_ENTITIES];
    bool     alive[MAX_ENTITIES];

    uint32_t next_index;
    uint32_t free_stack[MAX_ENTITIES];
    uint32_t free_count;

    FishTypeTable fish_types;

    PositionSet positions;
    ModelSet    models;
} World;

void   world_init(World* w);
Entity world_new_entity(World* w);
