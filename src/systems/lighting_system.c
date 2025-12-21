/**
 * @file lighting_system.c
 * @brief Implementation of dynamic lighting system.
 */

#include "systems/lighting_system.h"
#include "raymath.h"

/**
 * @brief Initializes the lighting system with default values.
 *
 * Loads the lighting shader, sets up uniform locations, and configures
 * default key and fill lights for underwater ambiance.
 *
 * @param l Pointer to Lighting struct to initialize.
 */
void lighting_init(Lighting *l) {
    l->shader = LoadShader("assets/shaders/lighting.vs", "assets/shaders/lighting.fs");

    l->view_pos_loc = GetShaderLocation(l->shader, "viewPos");

    l->light_dir_0_loc = GetShaderLocation(l->shader, "lightDir0");
    l->light_color_0_loc = GetShaderLocation(l->shader, "lightColor0");
    l->light_intensity_0_loc = GetShaderLocation(l->shader, "lightIntensity0");

    l->light_dir_1_loc = GetShaderLocation(l->shader, "lightDir1");
    l->light_color_1_loc = GetShaderLocation(l->shader, "lightColor1");
    l->light_intensity_1_loc = GetShaderLocation(l->shader, "lightIntensity1");

    l->ambient_loc = GetShaderLocation(l->shader, "ambient");

    // aquarium defaults
    l->key_dir = Vector3Normalize((Vector3){-0.3f, -1.0f, -0.4f});
    l->key_color = (Vector3){1.0f, 1.0f, 1.0f};
    l->key_intensity = 1.0f;

    l->fill_dir = Vector3Normalize((Vector3){1.0f, 0.0f, -0.2f});
    l->fill_color = (Vector3){0.7f, 0.8f, 1.0f};
    l->fill_intensity = 0.3f;

    l->ambient = 0.25f;
}

/**
 * @brief Applies lighting settings to the active shader.
 *
 * Updates shader uniforms with light directions, colors, intensities,
 * and camera view position for dynamic lighting.
 *
 * @param l Lighting configuration.
 * @param cam Active camera for view position.
 */
void lighting_apply(const Lighting *l, Camera cam) {
    SetShaderValue(l->shader, l->view_pos_loc, &cam.position, SHADER_UNIFORM_VEC3);

    SetShaderValue(l->shader, l->light_dir_0_loc, &l->key_dir, SHADER_UNIFORM_VEC3);
    SetShaderValue(l->shader, l->light_color_0_loc, &l->key_color, SHADER_UNIFORM_VEC3);
    SetShaderValue(l->shader, l->light_intensity_0_loc, &l->key_intensity, SHADER_UNIFORM_FLOAT);

    SetShaderValue(l->shader, l->light_dir_1_loc, &l->fill_dir, SHADER_UNIFORM_VEC3);
    SetShaderValue(l->shader, l->light_color_1_loc, &l->fill_color, SHADER_UNIFORM_VEC3);
    SetShaderValue(l->shader, l->light_intensity_1_loc, &l->fill_intensity, SHADER_UNIFORM_FLOAT);

    SetShaderValue(l->shader, l->ambient_loc, &l->ambient, SHADER_UNIFORM_FLOAT);
}
