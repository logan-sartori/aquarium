/**
 * @file assets.c
 * @brief Implementation of the asset management system.
 */

#include "core/assets.h"
#include "raylib.h"
#include <string.h>

/**
 * @brief Initializes the assets system.
 *
 * Zeros out the Assets struct and marks it as initialized.
 *
 * @param a Pointer to Assets to initialize.
 */
void assets_init(Assets *a) {
    memset(a, 0, sizeof(*a));
    a->initialized = true;
}

/**
 * @brief Cleans up and destroys all loaded assets.
 */
void assets_destroy(Assets *a) {
    if (!a || !a->initialized)
        return;

    for (int i = 0; i < a->count; i++) {
        if (a->loaded[i]) {
            UnloadModel(a->models[i]);
            if (a->animations[i]) {
                UnloadModelAnimations(a->animations[i], a->anim_counts[i]);
            }
            a->loaded[i] = false;
        }
    }

    a->count = 0;
    a->initialized = false;
}

/**
 * @brief Finds existing model by file path for deduplication.
 */
static int assets_find_model_by_path(const Assets *a, const char *path) {
    for (int i = 0; i < a->count; i++) {
        if (strcmp(a->paths[i], path) == 0)
            return i;
    }
    return -1;
}

/**
 * @brief Registers a new 3D model from file path.
 */
int assets_register_model(Assets *a, const char *path) {
    if (!a || !a->initialized || !path || !path[0])
        return -1;

    int existing = assets_find_model_by_path(a, path);
    if (existing >= 0)
        return existing;

    if (a->count >= MAX_MODELS) {
        TraceLog(LOG_FATAL, "assets_register_model: MAX_MODELS reached (%d)\n", MAX_MODELS);
        return -1;
    }

    int id = a->count++;

    // store path for future dedup
    strncpy(a->paths[id], path, sizeof(a->paths[id]) - 1);
    a->paths[id][sizeof(a->paths[id]) - 1] = '\0';

    // load model
    if (!FileExists(path)) {
        TraceLog(LOG_ERROR, "Missing model file: %s", path);
        return -1;
    }
    a->models[id] = LoadModel(path);

    // Load animations if available
    a->anim_counts[id] = 0;
    a->animations[id] = LoadModelAnimations(path, &a->anim_counts[id]);

    if (a->render_shader.id != 0) {
        for (int i = 0; i < a->models[id].materialCount; i++) {
            a->models[id].materials[i].shader = a->render_shader;
        }
    }

    a->loaded[id] = true;

    return id;
}

/**
 * @brief Retrieves a pointer to a registered model.
 */
Model *assets_get_model(Assets *a, int model_id) {
    if (!a || !a->initialized)
        return NULL;
    if (model_id < 0 || model_id >= a->count)
        return NULL;
    if (!a->loaded[model_id])
        return NULL;
    return &a->models[model_id];
}

/**
 * @brief Retrieves animations for a model.
 */
ModelAnimation *assets_get_animations(Assets *a, int model_id, int *count) {
    if (!a || !a->initialized || model_id < 0 || model_id >= a->count || !a->loaded[model_id]) {
        *count = 0;
        return NULL;
    }
    *count = a->anim_counts[model_id];
    return a->animations[model_id];
}

/**
 * @brief Sets the global rendering shader.
 */
void assets_set_render_shader(Assets *a, Shader shader) {
    if (!a || !a->initialized)
        return;

    a->render_shader = shader;

    // Apply shader to all loaded models
    for (int i = 0; i < a->count; i++) {
        if (a->loaded[i]) {
            for (int j = 0; j < a->models[i].materialCount; j++) {
                a->models[i].materials[j].shader = shader;
            }
        }
    }
}

/**
 * @brief Registers fish type data with the assets system.
 */
void assets_register_fish_types(Assets *a, FishTypeTable *fish_types) {
    for (int i = 0; i < fish_types->count; i++) {
        int id = assets_register_model(a, fish_types->types[i].model_path);
        fish_types->types[i].model_id = id;

        if (id < 0) {
            TraceLog(LOG_ERROR, "Failed to register model for fish type '%s' path '%s'",
                     fish_types->types[i].name, fish_types->types[i].model_path);
        }
    }
}

/**
 * @brief Registers prop type data with the assets system.
 */
void assets_register_prop_types(Assets *a, PropTypeTable *prop_types) {
    for (int i = 0; i < prop_types->count; i++) {
        int id = assets_register_model(a, prop_types->types[i].model_path);
        prop_types->types[i].model_id = id;

        if (id < 0) {
            TraceLog(LOG_ERROR, "Failed to register prop model '%s' path '%s'",
                     prop_types->types[i].name, prop_types->types[i].model_path);
        }
    }
}
