#pragma once
#include "ecs/world.h"
#include "raylib.h"

Entity spawn_fish(World* w, int type_id, Vector3 pos);
Entity spawn_prop(World* w, int type_id, Vector3 pos);
