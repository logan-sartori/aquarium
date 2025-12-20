#include "core/assets.h"

void assets_load(Assets *a) {
    a->clownfish_model = LoadModel("assets/clownfish.glb");
    a->loaded = 1;
}

void assets_unload(Assets *a) {
    if (!a->loaded)
        return;
    UnloadModel(a->clownfish_model);
    a->loaded = 0;
}
