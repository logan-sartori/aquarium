#pragma once
#include "core/constants.h"
#include <stdint.h>

typedef struct {
    char name[32];        // display name of the fish type
    char model_path[128]; // path to the 3D model file
    int model_id;         // loaded model identifier
    float scale;          // rendering scale factor
    int cost;             // purchase cost in game currency
    float speed;          // swimming speed in units per second
    float sell_value;     // resale value
    float grow_time;      // time to grow to full size
    float wander_time;    // average time between direction changes
    float wander_radius;  // radius of wandering area
} FishType;

typedef struct {
    FishType types[MAX_FISH_TYPES]; // array of fish type definitions
    int count;                      // number of loaded fish types
} FishTypeTable;

typedef struct {
    char name[32];        // display name of the prop type
    char model_path[128]; // path to the 3D model file
    int model_id;         // loaded model identifier
    float scale;          // scale factor for rendering
} PropType;

typedef struct {
    PropType types[MAX_PROP_TYPES]; // array of prop type definitions
    int count;                      // number of loaded prop types
} PropTypeTable;

int fish_types_load(FishTypeTable *t, const char *path);

int fish_type_index_by_name(const FishTypeTable *t, const char *name);

int prop_types_load(PropTypeTable *t, const char *path);

int prop_type_index_by_name(const PropTypeTable *t, const char *name);