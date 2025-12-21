/**
 * @file entity.h
 * @brief Entity management with generational indices for safety.
 *
 * Entities are represented as 32-bit integers combining an index and a generation
 * counter. This prevents accessing stale entity references after deletion.
 */

#pragma once
#include "core/constants.h"
#include <stdint.h>

typedef u32 Entity;                /**< Entity ID combining index and generation */
#define INVALID_ENTITY ((Entity)0) /**< Sentinel value for invalid entities */

/**
 * @brief Creates an entity ID from index and generation.
 * @param index Entity index (0-65535)
 * @param generation Generation counter for safety
 * @return Combined entity ID
 */
static inline Entity make_entity(u32 index, u32 generation) {
    return (generation << 16) | (index & 0xFFFF);
}

/**
 * @brief Extracts the index from an entity ID.
 * @param e Entity ID
 * @return Entity index
 */
static inline u32 entity_index(Entity e) { return e & 0xFFFF; }

/**
 * @brief Extracts the generation from an entity ID.
 * @param e Entity ID
 * @return Generation counter
 */
static inline u32 entity_generation(Entity e) { return e >> 16; }
