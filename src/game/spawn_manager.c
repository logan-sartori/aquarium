/**
 * @file spawn_manager.c
 * @brief High-level entity spawning logic.
 */

#include "game/spawn_manager.h"
#include "game/fish_types.h"
#include "game/prop_types.h"
#include "game/spawn.h"

/**
 * @brief Spawns initial entities for the game world.
 */
void spawn_entities(World *w, const GameContext *gc, Assets *assets) {
    // Spawn entities directly
    int clownfish_type = fish_type_index_by_name(&gc->fish_types, "clownfish");
    if (clownfish_type >= 0) {
        spawn_fish(w, gc, assets, clownfish_type, (Vector3){-5, 5, 0});
        spawn_fish(w, gc, assets, clownfish_type, (Vector3){5, 5, 0});
    }

    // Spawn some food
    // spawn_food(w, assets, (Vector3){0, 10, 0});
    // spawn_food(w, assets, (Vector3){-3, 8, 2});
    // spawn_food(w, assets, (Vector3){3, 12, -2});

    // int rock_type = prop_type_index_by_name(&gc->prop_types, "rock_small");
    // if (rock_type >= 0) {
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-5, 2.5f, 3});
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-5.5, 2.5f, 3});
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-5.5, 2.5f, 5});
    //     spawn_prop(w, gc, assets, rock_type, (Vector3){-6, 3.0f, 4});
    // }
}
