/**
 * @file render_system.c
 * @brief Implementation of 3D rendering system.
 */

#include "systems/render_system.h"
#include "game/scene.h"
#include "raymath.h"
#include <raylib.h>
#include <rlgl.h>

/**
 * @brief Renders all visible entities in the world.
 *
 * Draws models for entities with RenderModel components, applying rotations
 * for fish and handling backface culling for proper appearance.
 *
 * @param w ECS World with entities to render.
 * @param ctx Frame context with camera, assets, lighting.
 */
void render_system(World *w, FrameContext ctx) {
    BeginMode3D(ctx.camera);

    if (ctx.lighting) {
        lighting_apply(ctx.lighting, ctx.camera);
    }

    scene_render(ctx.scene, ctx.assets);

    for (int i = 0; i < w->models.dense_count; i++) {
        int id = w->models.dense[i];

        Position *p = PositionSet_try_get(&w->positions, id);
        Rotation *r = RotationSet_try_get(&w->rotations, id);
        // TODO get age from age ecs system for scale

        RenderModel *rm = &w->models.data[i];

        if (!p)
            continue;

        // Frustum culling: skip entities far from camera
        float dist = Vector3Distance(ctx.camera.position, p->pos);
        if (dist > 60.0f)
            continue;

        Model *m = assets_get_model(ctx.assets, (int)rm->model_id);
        if (!m)
            continue;

        float scale = rm->scale != 0 ? rm->scale : 1.0f;
        if (r) {
            // Disable backface culling for fish to prevent fins disappearing
            rlDisableBackfaceCulling();
            // Use quaternion for yaw and roll rotation
            Quaternion q = QuaternionFromEuler(0.0f, r->yaw, r->pitch);
            Vector3 axis;
            float angle;
            QuaternionToAxisAngle(q, &axis, &angle);
            DrawModelEx(*m, p->pos, axis, angle * RAD2DEG, (Vector3){scale, scale, scale}, WHITE);
            rlEnableBackfaceCulling();
        } else {
            DrawModel(*m, p->pos, scale, WHITE);
        }
    }

    EndMode3D();
}
