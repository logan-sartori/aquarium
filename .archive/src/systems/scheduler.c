#include "systems/scheduler.h"

void scheduler_add(Scheduler *s, const char *name, SystemFn fn) {
    if (s->count >= MAX_SYSTEMS)
        return;
    s->systems[s->count++] = (System){fn, name};
}

void scheduler_run(Scheduler *s, World *w, CommandBuffer *cb, EventQueue *eq, float dt) {
    for (int i = 0; i < s->count; i++) {
        s->systems[i].fn(w, cb, eq, dt);
    }
}
