#pragma once
#include "ecs/world.h"
#include "game/game_context.h"
#include "core/assets.h"

void spawn_entities(World *w, const GameContext *gc, Assets *assets);