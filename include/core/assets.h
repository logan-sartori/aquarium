/**
 * @file assets.h
 * @brief Asset management system for loading and accessing 3D models, animations, and shaders.
 *
 * This module provides a centralized way to manage game assets including models,
 * animations, and shaders. It handles loading from disk, caching, and provides
 * access functions for other systems to retrieve assets by ID.
 */

#pragma once
#include "constants.h"
#include "game/fish_types.h"
#include "game/prop_types.h"
#include "raylib.h"
#include <stdint.h>

/**
 * @struct Assets
 * @brief Container for all game assets.
 *
 * Manages 3D models, their animations, and rendering shaders. Provides
 * registration and retrieval functions for asset management.
 */
typedef struct {
    Model models[MAX_MODELS];    /**< Array of loaded 3D models */
    bool loaded[MAX_MODELS];     /**< Tracks which models are loaded */
    char paths[MAX_MODELS][128]; /**< File paths for each model */
    int count;                   /**< Number of registered models */

    ModelAnimation *animations[MAX_MODELS]; /**< Animation data for each model */
    int anim_counts[MAX_MODELS];            /**< Number of animations per model */

    Shader render_shader; /**< Global rendering shader */
    bool initialized;
} Assets;

/**
 * @brief Initializes the assets system.
 * @param a Pointer to Assets struct to initialize
 */
void assets_init(Assets *a);

/**
 * @brief Cleans up and destroys all loaded assets.
 * @param a Pointer to Assets struct to destroy
 */
void assets_destroy(Assets *a);

/**
 * @brief Registers a new 3D model from file path.
 * @param a Pointer to Assets struct
 * @param path File path to the model file
 * @return Model ID for later retrieval, or -1 on failure
 */
int assets_register_model(Assets *a, const char *path);

/**
 * @brief Retrieves a pointer to a registered model.
 * @param a Pointer to Assets struct
 * @param model_id ID of the model to retrieve
 * @return Pointer to Model, or NULL if invalid ID or not loaded
 */
Model *assets_get_model(Assets *a, int model_id);

/**
 * @brief Retrieves animations for a model.
 * @param a Pointer to Assets struct
 * @param model_id ID of the model
 * @param count Output parameter for number of animations
 * @return Pointer to animation array, or NULL if no animations
 */
ModelAnimation *assets_get_animations(Assets *a, int model_id, int *count);

/**
 * @brief Sets the global rendering shader.
 * @param a Pointer to Assets struct
 * @param shader Shader to use for rendering
 */
void assets_set_render_shader(Assets *a, Shader shader);

/**
 * @brief Registers fish type data with the assets system.
 * @param a Pointer to Assets struct
 * @param fish_types Pointer to fish type table
 */
void assets_register_fish_types(Assets *a, FishTypeTable *fish_types);

/**
 * @brief Registers prop type data with the assets system.
 * @param a Pointer to Assets struct
 * @param prop_types Pointer to prop type table
 */
void assets_register_prop_types(Assets *a, PropTypeTable *prop_types);
