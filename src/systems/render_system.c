#include "systems/render_system.h"

void render_system(World *w, FrameContext ctx) {
    BeginMode3D(ctx.camera);

    for (int i = 0; i < w->models.dense_count; i++) {
        int id = w->models.dense[i];
        Position *p = PositionSet_try_get(&w->positions, id);
        RenderModel *rm = &w->models.data[i];

        if (!p) continue;
        if (!ctx.assets->fish_loaded[rm->type_id]) continue;

        DrawModel(ctx.assets->fish_models[rm->type_id], p->pos, 1.0f, WHITE);
    }

    EndMode3D();
}
