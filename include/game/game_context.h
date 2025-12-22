#pragma once
#include "game/types.h"

typedef struct {
    FishTypeTable fish_types; // table of all fish type definitions
    PropTypeTable prop_types; // table of all prop type definitions
} GameContext;

void game_context_init(GameContext *gc);