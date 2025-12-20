#pragma once
#include "raylib.h"
#include "constants.h"
#include "game/fish_types.h"

typedef struct {
    Model fish_models[MAX_FISH_TYPES];
    int   fish_loaded[MAX_FISH_TYPES];
    int   loaded;
} Assets;

void assets_load_for_types(Assets* a, const FishTypeTable* types);
void assets_unload_for_types(Assets* a, const FishTypeTable* types);
