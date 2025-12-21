#pragma once
#include "raylib.h"
#include <stdint.h>

typedef struct { Vector3 pos; } Position;
typedef struct { int16_t model_id; float scale; } RenderModel;
typedef struct { Vector3 vel; } Velocity;
typedef struct { int type_id; } Fish;

