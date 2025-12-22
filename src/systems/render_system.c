#include "systems/render_system.h"
#include "core/constants.h"
#include "game/game_context.h"
#include "raymath.h"
#include <raylib.h>
#include <rlgl.h>
#include <stdio.h>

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

    // Draw fish state lines in debug mode
    if (ctx.show_hitboxes) {
        for (int i = 0; i < w->fish.dense_count; i++) {
            int id = w->fish.dense[i];
            Position *p = PositionSet_try_get(&w->positions, id);
            Fish *f = &w->fish.data[i];
            if (!p || !f) continue;

            if (f->state == FISH_SWIMMING) {
                // Draw line to destination
                Vector3 dest = Vector3Add(p->pos, Vector3Scale(Vector3Normalize(f->target_dir), 5.0f));
                DrawLine3D(p->pos, dest, GREEN);
            }
        }

        // Draw clownfish schooling pair lines
        Vector3 clown_positions[10];
        int clown_count = 0;
        int clownfish_type = fish_type_index_by_name(&ctx.game_context->fish_types, "clownfish");
        if (clownfish_type >= 0) {
            for (int i = 0; i < w->fish.dense_count; i++) {
                int id = w->fish.dense[i];
                Fish *f = &w->fish.data[i];
                if (f->type_id == clownfish_type) {
                    Position *p = PositionSet_try_get(&w->positions, id);
                    if (p && clown_count < 10) {
                        clown_positions[clown_count++] = p->pos;
                    }
                }
            }
            // Draw lines between all pairs (for 2, draws one line)
            for (int i = 0; i < clown_count; i++) {
                for (int j = i + 1; j < clown_count; j++) {
                    DrawLine3D(clown_positions[i], clown_positions[j], RED);
                }
            }
        }
    }

    EndMode3D();

    // Draw fish state text in debug mode
    if (ctx.show_hitboxes) {
        for (int i = 0; i < w->fish.dense_count; i++) {
            int id = w->fish.dense[i];
            Position *p = PositionSet_try_get(&w->positions, id);
            Rotation *r = RotationSet_try_get(&w->rotations, id);
            Fish *f = &w->fish.data[i];
            if (!p || !f) continue;

            // Convert world position to screen coordinates
            Vector2 screen_pos = GetWorldToScreen(p->pos, ctx.camera);
            screen_pos.y -= 60; // Offset higher above the fish

            const char *state_text = (f->state == FISH_IDLE) ? "IDLE" : "SWIMMING";
            DrawText(state_text, (int)screen_pos.x, (int)screen_pos.y, 16, GREEN);

            // Display position data
            char pos_text[64];
            sprintf(pos_text, "POS: %.1f,%.1f,%.1f", p->pos.x, p->pos.y, p->pos.z);
            DrawText(pos_text, (int)screen_pos.x, (int)screen_pos.y + 16, 12, WHITE);

            // Display rotation data if available
            if (r) {
                char rot_text[64];
                sprintf(rot_text, "ROT: Y%.1f P%.1f", r->yaw * RAD2DEG, r->pitch * RAD2DEG);
                DrawText(rot_text, (int)screen_pos.x, (int)screen_pos.y + 28, 12, WHITE);
            }
        }
    }
}
