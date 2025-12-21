#pragma once
#include <stdint.h>
#include "core/constants.h"

typedef struct {
    char  name[32];
    char  model_path[128];
    int   model_id;
    float scale;
    int   cost;
    float speed;
    int   sell_value;
    float grow_time;
    float wander_time;
    float wander_radius;
} FishType;

typedef struct {
    FishType types[MAX_FISH_TYPES];
    int      count;
} FishTypeTable;

int fish_types_load(FishTypeTable* t, const char* path);
int fish_type_index_by_name(const FishTypeTable* t, const char* name);
