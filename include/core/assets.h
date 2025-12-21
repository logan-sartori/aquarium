#pragma once
#include "game/fish_types.h"
#include "game/prop_types.h"
#include "raylib.h"
#include "constants.h"
#include <stdint.h>

typedef struct {
    Model models[MAX_MODELS];
    bool  loaded[MAX_MODELS];
    char  paths[MAX_MODELS][128];
    int   count;

    ModelAnimation *animations[MAX_MODELS];
    int anim_counts[MAX_MODELS];

    Shader render_shader;
    bool  initialized;
} Assets;

void assets_init(Assets *a);
void assets_destroy(Assets *a);

int assets_register_model(Assets *a, const char* path);
Model *assets_get_model(Assets *a, int model_id);
ModelAnimation *assets_get_animations(Assets *a, int model_id, int *count);

void assets_set_render_shader(Assets *a, Shader shader);
void assets_register_fish_types(Assets *a, FishTypeTable *fish_types);
void assets_register_prop_types(Assets *a, PropTypeTable *prop_types);
