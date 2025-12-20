#pragma once
#include "ecs/world.h"
#include "ecs/command_buffer.h"
#include "core/event.h"

typedef void (*SystemFn)(World* w, CommandBuffer* cb, EventQueue* eq, float dt);

typedef struct {
    SystemFn fn;
    const char* name;
} System;

#define MAX_SYSTEMS 32

typedef struct {
    System systems[MAX_SYSTEMS];
    int count;
} Scheduler;

void scheduler_add(Scheduler* s, const char* name, SystemFn fn);
void scheduler_run(Scheduler* s, World* w, CommandBuffer* cb, EventQueue* eq, float dt);
