#include "systems/render_system.h"
#include "game/scene.h"
#include <raylib.h>

void render_system(World *w, FrameContext ctx) {
    BeginMode3D(ctx.camera);

    if (ctx.lighting) {
        lighting_apply(ctx.lighting, ctx.camera);
    }

    scene_render(ctx.scene, ctx.assets);

    for (int i = 0; i < w->models.dense_count; i++) {
        int id = w->models.dense[i];

        Position *p = PositionSet_try_get(&w->positions, id);
        // TODO get age from age ecs system for scale

        RenderModel *rm = &w->models.data[i];

        if (!p)
            continue;

        Model *m = assets_get_model(ctx.assets, (int)rm->model_id);
        if (!m)
            continue;

        DrawModel(*m, p->pos, rm->scale != 0 ? rm->scale : 1.0f, WHITE);
    }

    EndMode3D();
}
