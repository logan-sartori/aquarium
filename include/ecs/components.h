/**
 * @file components.h
 * @brief Defines the component types used in the ECS architecture.
 *
 * Components are pure data structures attached to entities. Each component
 * represents a specific aspect of an entity's behavior or appearance.
 */

#pragma once
#include "raylib.h"
#include <stdint.h>

/** @brief Position component for entity world coordinates */
typedef struct {
    Vector3 pos;
} Position;

/** @brief Render model component for visual representation */
typedef struct {
    int16_t model_id;
    float scale;
} RenderModel;

/** @brief Velocity component for movement */
typedef struct {
    Vector3 vel;
} Velocity;

/** @brief Rotation component for entity orientation */
typedef struct {
    float yaw;   /**< Horizontal rotation in radians */
    float pitch; /**< Vertical rotation in radians */
} Rotation;

/** @brief Fish behavior states */
typedef enum {
    FISH_IDLE,     /**< Fish is hovering in place */
    FISH_SWIMMING, /**< Fish is actively swimming */
    FISH_EATING,   /**< Fish is consuming food */
    FISH_FLEEING   /**< Fish is avoiding threats or crowding */
} FishState;

/** @brief Fish component identifying fish entities and their type */
typedef struct {
    int type_id;
    FishState state;
    float state_timer;
    Vector3 target_dir;
    bool prefer_school;
    float mode_timer;
} Fish;

/** @brief Food component for edible particles */
typedef struct {
} Food;

/** @brief Animation component for animated models */
typedef struct {
    int anim_index;
    float current_time;
} AnimationData;
