#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "constants.h"
#include "ecs/entity.h"
#include "ecs/components.h"
#include "ecs/sparse_set.h"
#include "game/fish_types.h"

DECLARE_SPARSE_SET(Position,   PositionSet,  MAX_ENTITIES)
DECLARE_SPARSE_SET(Velocity,   VelocitySet,  MAX_ENTITIES)
DECLARE_SPARSE_SET(RenderModel,ModelSet,     MAX_ENTITIES)
DECLARE_SPARSE_SET(Ai,         AiSet,        MAX_ENTITIES)
DECLARE_SPARSE_SET(Collision,  CollisionSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(UiButton,   UiButtonSet,  MAX_ENTITIES)
DECLARE_SPARSE_SET(UiLabel,    UiLabelSet,   MAX_ENTITIES)
DECLARE_SPARSE_SET(FishStats,  FishStatsSet, MAX_ENTITIES)
DECLARE_SPARSE_SET(FishAge,    FishAgeSet, MAX_ENTITIES)

typedef struct {
    uint32_t generations[MAX_ENTITIES];
    bool     alive[MAX_ENTITIES];

    uint32_t next_index;

    uint32_t free_stack[MAX_ENTITIES];
    uint32_t free_count;

    PositionSet   positions;
    VelocitySet   velocities;
    ModelSet      models;
    AiSet         ais;
    CollisionSet  collisions;
    UiButtonSet   ui_buttons;
    UiLabelSet    ui_labels;
    FishTypeTable fish_types;
    FishStatsSet  fish_stats;
    FishAgeSet    fish_ages;
} World;

void   world_init(World* w);
Entity world_new_entity(World* w);
bool   world_is_alive(const World* w, Entity e);
void   world_destroy_entity(World* w, Entity e);
void   world_clear(World* w);
