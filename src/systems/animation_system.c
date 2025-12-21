/**
 * @file animation_system.c
 * @brief Implementation of the animation system.
 */

#include "systems/animation_system.h"
#include "core/assets.h"
#include <raylib.h>

/**
 * @brief Updates animation state for all animated entities.
 *
 * Advances animation frames for entities with AnimationData components,
 * looping animations as needed.
 *
 * @param w ECS World with animated entities.
 * @param assets Asset system for animation data.
 */
void animation_system(World *w, Assets *assets) {
    for (int i = 0; i < w->animations.dense_count; i++) {
        int id = w->animations.dense[i];
        AnimationData *anim_data = &w->animations.data[i];
        RenderModel *rm = ModelSet_try_get(&w->models, id);
        if (!rm)
            continue;

        int anim_count;
        ModelAnimation *animations = assets_get_animations(assets, rm->model_id, &anim_count);
        if (!animations || anim_data->anim_index >= anim_count)
            continue;

        ModelAnimation anim = animations[anim_data->anim_index];
        UpdateModelAnimation(*assets_get_model(assets, rm->model_id), anim,
                             anim_data->current_time);
        anim_data->current_time += GetFrameTime() * 24.0f; // Assume 24 FPS
        if (anim_data->current_time >= anim.frameCount) {
            anim_data->current_time = 0.0f; // Loop
        }
    }
}