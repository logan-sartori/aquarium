#pragma once
#include <stdint.h>

typedef enum {
    EVENT_NONE = 0,
    EVENT_FISH_BOUGHT,
    EVENT_ENTITY_DESTROYED,
} EventType;

typedef struct {
    EventType type;
    uint32_t  entity_index; /* entity_index(e) if applicable */
} Event;

#define MAX_EVENTS 512

typedef struct {
    Event events[MAX_EVENTS];
    int   count;
} EventQueue;

static inline void event_queue_clear(EventQueue* q) { q->count = 0; }

static inline void event_push(EventQueue* q, Event e) {
    if (q->count < MAX_EVENTS)
        q->events[q->count++] = e;
}
