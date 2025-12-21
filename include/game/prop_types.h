/**
 * @file prop_types.h
 * @brief Prop type definitions for environmental objects.
 *
 * Defines decorative or functional objects that can be placed in the aquarium
 * scene, such as rocks, plants, or decorations.
 */

#pragma once
#include "core/constants.h"

/**
 * @struct PropType
 * @brief Defines properties of a prop object.
 */
typedef struct {
    char name[32];
    char model_path[128];
    int model_id; /**< Set during asset registration */
} PropType;

/**
 * @struct PropTypeTable
 * @brief Collection of all defined prop types.
 */
typedef struct {
    PropType types[MAX_PROP_TYPES];
    int count;
} PropTypeTable;

/**
 * @brief Loads prop types from configuration file.
 * @param t Pointer to PropTypeTable to populate
 * @param path Path to configuration file
 * @return Number of prop types loaded, or negative on error
 */
int prop_types_load(PropTypeTable *t, const char *path);

/**
 * @brief Finds prop type index by name.
 * @param t Pointer to PropTypeTable
 * @param name Name to search for
 * @return Index of prop type, or -1 if not found
 */
int prop_type_index_by_name(const PropTypeTable *t, const char *name);
