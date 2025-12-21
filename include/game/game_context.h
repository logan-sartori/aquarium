#pragma once
#include "game/fish_types.h"
#include "game/prop_types.h"

typedef struct {
    FishTypeTable fish_types;
    PropTypeTable prop_types;
} GameContext;

void game_context_init(GameContext *gc);