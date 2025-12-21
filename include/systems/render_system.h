/**
 * @file render_system.h
 * @brief 3D rendering system for drawing entities and scene.
 *
 * Handles rendering of all visual entities using their model and position
 * components, applying lighting and camera transformations.
 */

#pragma once
#include "core/assets.h"
#include "ecs/world.h"
#include "game/scene.h"
#include "raylib.h"
#include "systems/lighting_system.h"

/**
 * @struct FrameContext
 * @brief Rendering context for the current frame.
 */
typedef struct {
    Camera camera;
    Lighting *lighting;
    Assets *assets;
    Scene *scene;
} FrameContext;

/**
 * @brief Renders all visible entities in the world.
 * @param w Pointer to ECS World
 * @param ctx Frame rendering context
 */
void render_system(World *w, FrameContext ctx);
