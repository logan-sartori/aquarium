#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/game_context.h"
#include "raylib.h"

Entity spawn_fish(World *w, const GameContext *gc, Assets *assets, int type_id, Vector3 pos);

Entity spawn_prop(World *w, const GameContext *gc, Assets *assets, int prop_type_id, Vector3 pos);

void spawn_entities(World *w, const GameContext *gc, Assets *assets);
