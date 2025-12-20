#pragma once
#include "ecs/world.h"

Entity create_fish(World* w, int type_id, Vector3 pos, Vector3 vel, Model* model, Vector3 size);
Entity create_rock(World* w, Vector3 pos, Model* model, Vector3 size);
Entity create_button(World* w, Rectangle rect, const char* label);
Entity create_label(World* w, Vector2 pos, const char* text, int font_size, Color color);
