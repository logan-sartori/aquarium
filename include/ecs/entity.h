#pragma once
#include "core/constants.h"
#include <stdint.h>

typedef u32 Entity;
#define INVALID_ENTITY ((Entity)0)

static inline Entity make_entity(u32 index, u32 generation) {
    return (generation << 16) | (index & 0xFFFF);
}

static inline u32 entity_index(Entity e) { return e & 0xFFFF; }

static inline u32 entity_generation(Entity e) { return e >> 16; }
