#include "systems/render_system.h"
#include "core/constants.h"
#include "raymath.h"
#include <raylib.h>
#include <rlgl.h>

/// Renders transparent aquarium boundaries to provide visual cues for the tank limits,
/// helping with development and debugging by showing where entities should be contained.
void render_aquarium_boundaries(Assets *assets) {
    (void)assets; // unused for now, but passed for future extensibility with boundary textures

    rlDisableBackfaceCulling();

    rlBegin(RL_TRIANGLES);

    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 40);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 40);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, TANK_DEPTH / 2);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, TANK_HEIGHT, -TANK_DEPTH / 2);
    rlVertex3f(-TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);
    rlVertex3f(TANK_WIDTH / 2, -0.01f, -TANK_DEPTH / 2);

    rlEnd();
    rlEnableBackfaceCulling();
}

/// Renders all visible entities using ECS data, prioritizing performance through distance culling
/// to maintain frame rate in large simulations.
void render_system(World *w, FrameContext ctx) {
    BeginMode3D(ctx.camera);

    // Apply lighting effects to enhance visual realism and depth perception
    if (ctx.lighting) {
        lighting_apply(ctx.lighting, ctx.camera);
    }

    // Draw boundaries first for depth layering and developer visibility
    render_aquarium_boundaries(ctx.assets);

    // Render entities with distance-based culling to optimize performance
    for (int i = 0; i < w->models.dense_count; i++) {
        int id = w->models.dense[i];

        Position *p = PositionSet_try_get(&w->positions, id);
        Rotation *r = RotationSet_try_get(&w->rotations, id);

        RenderModel *rm = &w->models.data[i];

        // Skip entities without position data (invalid state)
        if (!p)
            continue;

        // Cull distant entities to maintain performance in large worlds
        float dist = Vector3Distance(ctx.camera.position, p->pos);
        if (dist > RENDER_DISTANCE_CULL)
            continue;

        // Retrieve model asset, skip if unavailable (graceful degradation)
        Model *m = assets_get_model(ctx.assets, (int)rm->model_id);
        if (!m)
            continue;

        float scale = rm->scale != 0 ? rm->scale : 1.0f;
        if (r) {
            // Handle rotated models by converting Euler angles to axis-angle for proper 3D
            // orientation
            rlDisableBackfaceCulling();

            Quaternion q = QuaternionFromEuler(0.0f, r->yaw, r->pitch);
            Vector3 axis;
            float angle;
            QuaternionToAxisAngle(q, &axis, &angle);
            DrawModelEx(*m, p->pos, axis, angle * RAD2DEG, (Vector3){scale, scale, scale}, WHITE);
            rlEnableBackfaceCulling();
        } else {
            // Simple rendering for non-rotated entities (optimization)
            DrawModel(*m, p->pos, scale, WHITE);
        }
    }

    // Draw collision hitboxes as wireframe spheres if enabled
    if (ctx.show_hitboxes) {
        for (int i = 0; i < w->models.dense_count; i++) {
            int id = w->models.dense[i];
            Position *p = PositionSet_try_get(&w->positions, id);
            RenderModel *rm = &w->models.data[i];
            if (p) {
                float radius = COLLISION_MIN_DISTANCE * rm->scale / 2.0f;
                DrawSphereWires(p->pos, radius, 8, 8, GREEN);
            }
        }
    }

    EndMode3D();
}
