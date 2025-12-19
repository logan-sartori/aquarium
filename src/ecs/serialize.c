#include "ecs/serialize.h"
#include "ecs/ecs.h"
#include <stdio.h>

/* Simple demo serializer:
   - coins
   - fish positions count + positions
   NOTE: we don't persist all components yet; this shows the per-component pattern. */

void save_world(const World* w, int coins, const char* path) {
    FILE* f = fopen(path, "w");
    if (!f) return;

    fprintf(f, "%d\n", coins);

    /* Save all entities that have Ai (i.e., our fish) by storing their positions. */
    fprintf(f, "%d\n", w->ais.dense_count);
    for (int i = 0; i < w->ais.dense_count; i++) {
        int id = w->ais.dense[i];
        const Position* p = PositionSet_try_get_const(&w->positions, id);
        if (!p) { fprintf(f, "0 0 0\n"); continue; }
        fprintf(f, "%f %f %f\n", p->pos.x, p->pos.y, p->pos.z);
    }

    fclose(f);
}

void load_world(World* w, int* coins, const char* path, Assets* assets) {
    FILE* f = fopen(path, "r");
    if (!f) return;

    world_clear(w);

    fscanf(f, "%d", coins);

    int fish_count = 0;
    fscanf(f, "%d", &fish_count);

    for (int i = 0; i < fish_count; i++) {
        Vector3 pos = {0};
        fscanf(f, "%f %f %f", &pos.x, &pos.y, &pos.z);
        create_fish(w, pos, (Vector3){1,0,0}, &assets->fish_model, (Vector3){1,1,1});
    }

    fclose(f);
}
