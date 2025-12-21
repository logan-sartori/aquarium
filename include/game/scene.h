/**
 * @file scene.h
 * @brief Aquarium scene definition and rendering.
 *
 * Defines the physical layout and visual appearance of the aquarium environment,
 * including ground, walls, water effects, and fog.
 */

#pragma once
#include "core/assets.h"
#include "raylib.h"

/**
 * @struct Scene
 * @brief Defines the aquarium environment.
 */
typedef struct {
    float width;
    float depth;
    float height;

    int ground_model_id;
    Vector3 ground_pos;

    int back_wall_model_id;
    Vector3 back_wall_pos;

    Color water_top;
    Color water_bottom;
    Color fog_color; /**< Fog color for atmosphere */
} Scene;

/**
 * @brief Initializes scene with default aquarium layout.
 * @param s Pointer to Scene to initialize
 */
void scene_init_default(Scene *s);

/**
 * @brief Renders the scene environment.
 * @param s Pointer to Scene
 * @param assets Pointer to Assets system for model access
 */
void scene_render(const Scene *s, Assets *assets);
