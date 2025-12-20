#include "ecs/command_buffer.h"

void cmd_execute(CommandBuffer *cb, World *w) {
    for (int i = 0; i < cb->count; i++) {
        Command *c = &cb->commands[i];
        if (c->type == CMD_DESTROY_ENTITY) {
            world_destroy_entity(w, c->entity);
        }
    }
    cb->count = 0;
}
