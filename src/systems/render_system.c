#include "systems/render_system.h"
#include "game/scene.h"
#include "raymath.h"
#include <raylib.h>
#include <rlgl.h>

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

        RenderModel *rm = &w->models.data[i];

        if (!p)
            continue;

        float dist = Vector3Distance(ctx.camera.position, p->pos);
        if (dist > 60.0f)
            continue;

        Model *m = assets_get_model(ctx.assets, (int)rm->model_id);
        if (!m)
            continue;

        float scale = rm->scale != 0 ? rm->scale : 1.0f;
        if (r) {

            rlDisableBackfaceCulling();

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
