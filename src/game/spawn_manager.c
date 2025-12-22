#include "game/fish_types.h"
#include "game/spawn.h"

void spawn_entities(World *w, const GameContext *gc, Assets *assets) {

    int clownfish_type = fish_type_index_by_name(&gc->fish_types, "clownfish");
    if (clownfish_type >= 0) {
        spawn_fish(w, gc, assets, clownfish_type, (Vector3){-5, 5, 0});
        spawn_fish(w, gc, assets, clownfish_type, (Vector3){5, 5, 0});
    }
}
