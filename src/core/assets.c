#include "core/assets.h"

void assets_load(Assets* a) {
    a->fish_model = LoadModel("assets/goldfish.obj");
    a->rock_model = LoadModel("assets/rock.obj");
    a->loaded = 1;
}

void assets_unload(Assets* a) {
    if (!a->loaded) return;
    UnloadModel(a->fish_model);
    UnloadModel(a->rock_model);
    a->loaded = 0;
}
