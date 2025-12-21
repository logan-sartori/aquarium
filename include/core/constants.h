/**
 * @file constants.h
 * @brief Defines constants and type aliases used throughout the aquarium ECS project.
 *
 * This header provides compile-time constants for entity limits, asset capacities,
 * and configuration file paths. It also defines shorthand type aliases for common
 * unsigned integer types.
 */

#pragma once

#include <stdint.h>

// Entity and asset limits
#define MAX_ENTITIES 512  /**< Maximum number of entities in the ECS world */
#define MAX_FISH_TYPES 16 /**< Maximum number of fish type definitions */
#define MAX_PROP_TYPES 32 /**< Maximum number of prop type definitions */
#define MAX_MODELS 32     /**< Maximum number of loaded 3D models */

// Configuration file paths
#define FISH_TYPES_PATH "assets/fish_types.cfg" /**< Path to fish type configuration file */
#define PROP_TYPES_PATH "assets/prop_types.cfg" /**< Path to prop type configuration file */

// Type aliases for clarity
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
