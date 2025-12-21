// scene.h
#pragma once
#include "raylib.h"
#include "core/assets.h"
#include "ecs/world.h"

typedef struct {
    char prop_name[32];
    Vector3 pos;
} SceneProp;

typedef struct {
    char fish_name[32];
    Vector3 pos;
} SceneFish;

typedef struct {
    SceneProp props[16];
    int prop_count;

    SceneFish fish[32];
    int fish_count;

    float width;
    float depth;
    float height;

    int ground_model_id;
    Vector3 ground_pos;

    int back_wall_model_id;
    Vector3 back_wall_pos;

    Color water_top;
    Color water_bottom;
    Color fog_color;


} Scene;

void scene_init_default(Scene *s);
void scene_spawn_entities(const Scene *s, World *w);
void scene_render(const Scene *s, Assets *assets);
