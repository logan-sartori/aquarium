#pragma once
#include "ecs/world.h"

typedef enum {
    CMD_NONE = 0,
    CMD_DESTROY_ENTITY,
} CommandType;

typedef struct {
    CommandType type;
    Entity      entity;
} Command;

#define MAX_COMMANDS 512

typedef struct {
    Command commands[MAX_COMMANDS];
    int     count;
} CommandBuffer;

static inline void cmd_clear(CommandBuffer* cb) { cb->count = 0; }

static inline void cmd_destroy_entity(CommandBuffer* cb, Entity e) {
    if (cb->count < MAX_COMMANDS)
        cb->commands[cb->count++] = (Command){CMD_DESTROY_ENTITY, e};
}

void cmd_execute(CommandBuffer* cb, World* w);
