#pragma once
#include "ecs/world.h"
#include "core/assets.h"

void save_world(const World* w, int coins, const char* path);
void load_world(World* w, int* coins, const char* path, Assets* assets);
