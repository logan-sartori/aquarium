#pragma once
#include "systems/scheduler.h"
#include "raylib.h"

typedef struct {
    Camera camera;
    int* coins;
    Model* fish_model;
} FrameContext;

/* Set once per frame before running systems that need it. */
void systems_set_context(FrameContext ctx);

void sys_ai(World* w, CommandBuffer* cb, EventQueue* eq, float dt);
void sys_movement(World* w, CommandBuffer* cb, EventQueue* eq, float dt);
void sys_collision(World* w, CommandBuffer* cb, EventQueue* eq, float dt);
void sys_ui_input(World* w, CommandBuffer* cb, EventQueue* eq, float dt);
void sys_render(World* w, CommandBuffer* cb, EventQueue* eq, float dt);
void sys_age(World* w, CommandBuffer* cb, EventQueue* eq, float dt);
