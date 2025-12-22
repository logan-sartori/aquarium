#pragma once
#include "core/constants.h"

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

int prop_types_load(PropTypeTable *t, const char *path);

int prop_type_index_by_name(const PropTypeTable *t, const char *name);
