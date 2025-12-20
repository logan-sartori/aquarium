#pragma once
#include "raylib.h"

typedef struct {
    Model clownfish_model;
    int   loaded;
} Assets;

void assets_load(Assets* a);
void assets_unload(Assets* a);
