#pragma once
#include "raylib.h"
#include <stdint.h>

typedef struct {
    Vector3 pos;
} Position;

typedef struct {
    int16_t model_id;
    float scale;
} RenderModel;

typedef struct {
    Vector3 vel;
} Velocity;

typedef struct {
    float yaw;
    float pitch;
} Rotation;

typedef enum { FISH_IDLE, FISH_SWIMMING } FishState;

typedef struct {
    int type_id;
    FishState state;
    float state_timer;
    Vector3 target_dir;
} Fish;

typedef struct {
    int anim_index;
    float current_time;
} AnimationData;
