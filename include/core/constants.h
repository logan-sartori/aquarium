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
#define FISH_TYPES_PATH "assets/config/fish_types.cfg" /**< Path to fish type configuration file */
#define PROP_TYPES_PATH "assets/config/prop_types.cfg" /**< Path to prop type configuration file */

// =============================================================================
// BEHAVIOR SYSTEM CONSTANTS
// =============================================================================
#define IDLE_DURATION 5.0f // Seconds fish spend idling
#define IDLE_SPEED_MULTIPLIER 0.3f
#define SWIMMING_IDLE_CHANCE 0.005f // 0.5% per frame

// Schooling forces (Reynolds' boids)
#define SCHOOLING_COHESION_WEIGHT 0.3f
#define SCHOOLING_ALIGNMENT_WEIGHT 0.3f
#define SCHOOLING_SEPARATION_WEIGHT 0.3f

// Environmental forces
#define GENERAL_SEPARATION_WEIGHT 1.0f

// Movement and rotation
#define PITCH_LIMIT (PI / 12.0f) // Max tilt angle

// Distances and ranges
#define SEPARATION_DISTANCE 5.0f

// Random movement
#define RANDOM_DIRECTION_SPREAD 2.0f
#define RANDOM_DIRECTION_VERTICAL_SPREAD 0.5f

// =============================================================================
// MOVEMENT SYSTEM CONSTANTS
// =============================================================================
#define TANK_WIDTH 50.0f
#define TANK_DEPTH 25.0f
#define TANK_HEIGHT 20.0f
#define COLLISION_MIN_DISTANCE 2.0f
#define COLLISION_RESOLUTION_FACTOR 1.0f

// Spatial partitioning for collision optimization
#define GRID_SIZE 5.0f
#define GRID_X 10 // (-25 to 25) / 5
#define GRID_Y 4  // (0 to 20) / 5
#define GRID_Z 5  // (-12.5 to 12.5) / 5

// Type aliases for clarity
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
