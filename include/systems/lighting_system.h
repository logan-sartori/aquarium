/**
 * @file lighting_system.h
 * @brief Dynamic lighting system for 3D rendering.
 *
 * Manages shader-based lighting with key and fill lights, ambient lighting,
 * and camera-based view position for realistic aquarium illumination.
 */

#pragma once

#include "raylib.h"

/**
 * @struct Lighting
 * @brief Lighting configuration and shader management.
 */
typedef struct {
    Shader shader;

    // Shader uniform locations
    int view_pos_loc;

    int light_dir_0_loc;
    int light_color_0_loc;
    int light_intensity_0_loc;

    int light_dir_1_loc;
    int light_color_1_loc;
    int light_intensity_1_loc;

    int ambient_loc;

    // Light values
    Vector3 key_dir;
    Vector3 key_color;
    float key_intensity;

    Vector3 fill_dir;
    Vector3 fill_color;
    float fill_intensity;

    float ambient;
} Lighting;

/**
 * @brief Initializes the lighting system with default values.
 * @param l Pointer to Lighting struct to initialize
 */
void lighting_init(Lighting *l);

/**
 * @brief Applies lighting settings to the active shader.
 * @param l Pointer to Lighting configuration
 * @param cam Camera for view position calculation
 */
void lighting_apply(const Lighting *l, Camera cam);
