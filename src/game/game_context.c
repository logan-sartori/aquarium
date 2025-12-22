#include "game/game_context.h"

void game_context_init(GameContext *gc) {
    fish_types_load(&gc->fish_types, FISH_TYPES_PATH);
    prop_types_load(&gc->prop_types, PROP_TYPES_PATH);
}