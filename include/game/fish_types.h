/**
 * @file fish_types.h
 * @brief Fish type definitions and management.
 *
 * Defines the properties and behaviors of different fish species in the aquarium.
 * Fish types include visual, economic, and behavioral attributes.
 */

#pragma once
#include "core/constants.h"
#include <stdint.h>

/**
 * @struct FishType
 * @brief Defines properties of a fish species.
 */
typedef struct {
    char name[32];
    char model_path[128];
    int model_id; /**< Registered model ID in assets system */
    float scale;  /**< Rendering scale factor */
    int cost;
    float speed;
    float sell_value; /**< Unused in current implementation */
    float grow_time;  /**< Unused */
    float wander_time;
    float wander_radius;
} FishType;

/**
 * @struct FishTypeTable
 * @brief Collection of all defined fish types.
 */
typedef struct {
    FishType types[MAX_FISH_TYPES];
    int count;
} FishTypeTable;

/**
 * @brief Loads fish types from configuration file.
 * @param t Pointer to FishTypeTable to populate
 * @param path Path to configuration file
 * @return Number of fish types loaded, or negative on error
 */
int fish_types_load(FishTypeTable *t, const char *path);

/**
 * @brief Finds fish type index by name.
 * @param t Pointer to FishTypeTable
 * @param name Name to search for
 * @return Index of fish type, or -1 if not found
 */
int fish_type_index_by_name(const FishTypeTable *t, const char *name);
