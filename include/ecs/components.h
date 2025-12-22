#pragma once
#include "raylib.h"
#include <stdint.h>

typedef struct {
    Vector3 pos; // position in 3D space
} Position;

typedef struct {
    int16_t model_id; // index of the 3D model to render
    float scale;      // scaling factor for the model
} RenderModel;

typedef struct {
    Vector3 vel; // velocity vector in 3D space
} Velocity;

typedef struct {
    float yaw;   // rotation around the y-axis in radians
    float pitch; // rotation around the x-axis in radians
} Rotation;

typedef enum { FISH_IDLE, FISH_SWIMMING } FishState; // states for fish behavior

typedef struct {
    int type_id;        // index of the fish type
    FishState state;    // current state of the fish
    float state_timer;  // time spent in current state
    Vector3 target_dir; // direction the fish is targeting
} Fish;

typedef struct {
    int anim_index;     // index of the current animation
    float current_time; // time elapsed in the current animation
} AnimationData;
