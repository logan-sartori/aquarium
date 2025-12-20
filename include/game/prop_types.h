#pragma once
#include "core/constants.h"

typedef struct {
    char name[32];
    char model_path[128];

    int  model_id; // index into Assets.models[] (set during asset registration)
} PropType;

typedef struct {
    PropType types[MAX_PROP_TYPES];
    int      count;
} PropTypeTable;

int prop_types_load(PropTypeTable* t, const char* path);
int prop_type_index_by_name(const PropTypeTable* t, const char* name);

