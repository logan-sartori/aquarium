#pragma once
#include "raylib.h"
#include <stdint.h>

typedef struct { Vector3 pos; } Position;
typedef struct { Vector3 vel; } Velocity;
typedef struct { Model* model; } RenderModel;
typedef struct { Vector3 target; float timer; } Ai;
typedef struct { Vector3 size; } Collision;
typedef struct { uint8_t type_id; } FishStats;
typedef struct { float age; } FishAge;

typedef struct {
    Rectangle rect;
    char label[64];
    int clicked;
} UiButton;

typedef struct {
    Vector2 pos;
    char text[64];
    int font_size;
    Color color;
} UiLabel;
