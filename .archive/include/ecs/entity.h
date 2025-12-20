#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef uint32_t Entity;
#define INVALID_ENTITY ((Entity)0)

static inline Entity make_entity(uint32_t index, uint32_t generation) {
    return (generation << 16) | (index & 0xFFFF);
}

static inline uint32_t entity_index(Entity e) { return e & 0xFFFF; }
static inline uint32_t entity_generation(Entity e) { return e >> 16; }
