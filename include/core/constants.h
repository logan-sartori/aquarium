#pragma once

#include <stdint.h>

#define MAX_ENTITIES 512

#define MAX_FISH_TYPES 16

#define MAX_PROP_TYPES 32
#define MAX_MODELS 32

#define FISH_TYPES_PATH "assets/config/fish_types.cfg"
#define PROP_TYPES_PATH "assets/config/prop_types.cfg"

#define IDLE_DURATION 5.0f
#define IDLE_SPEED_MULTIPLIER 0.3f
#define SWIMMING_IDLE_CHANCE 0.005f

#define SCHOOLING_COHESION_WEIGHT 0.3f
#define SCHOOLING_ALIGNMENT_WEIGHT 0.3f
#define SCHOOLING_SEPARATION_WEIGHT 0.3f

#define GENERAL_SEPARATION_WEIGHT 1.0f

#define PITCH_LIMIT (PI / 12.0f)

#define SEPARATION_DISTANCE 5.0f

#define RANDOM_DIRECTION_SPREAD 2.0f
#define RANDOM_DIRECTION_VERTICAL_SPREAD 0.5f

#define TANK_WIDTH 50.0f

#define TANK_DEPTH 25.0f

#define TANK_HEIGHT 20.0f
#define COLLISION_MIN_DISTANCE 2.0f

#define COLLISION_RESOLUTION_FACTOR 1.0f

#define GRID_SIZE 5.0f

#define GRID_X 10

#define GRID_Y 4

#define GRID_Z 5

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
