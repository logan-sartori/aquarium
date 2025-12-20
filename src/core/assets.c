#include "core/assets.h"
#include <string.h>

void assets_load_for_types(Assets *a, const FishTypeTable *types) {
    memset(a, 0, sizeof(*a));
    a->loaded = 1;

    for (int i = 0; i < types->count; i++) {
        a->fish_models[i] = LoadModel(types->types[i].model_path);
        a->fish_loaded[i] = 1;
    }
}

void assets_unload_for_types(Assets *a, const FishTypeTable *types) {
    if (!a->loaded) return;

    for (int i = 0; i < types->count; i++) {
        if (a->fish_loaded[i]) {
            UnloadModel(a->fish_models[i]);
            a->fish_loaded[i] = 0;
        }
    }
    a->loaded = 0;
}
