#include "ecs/serialize.h"
#include "ecs/ecs.h"
#include "ecs/world.h"
#include "game/fish_types.h"
#include <stdio.h>

/* Simple demo serializer:
   - coins
   - fish positions count + positions
   NOTE: we don't persist all components yet; this shows the per-component pattern. */

void save_world(const World *w, int coins, const char *path) {
    FILE *f = fopen(path, "w");
    if (!f)
        return;

    fprintf(f, "%d\n", coins);

    /* Save all entities that have Ai (i.e., our fish) by storing their positions. */
    fprintf(f, "%d\n", w->ais.dense_count);
    for (int i = 0; i < w->ais.dense_count; i++) {
        int id = w->ais.dense[i];
        const Position *p = PositionSet_try_get_const(&w->positions, id);
        const FishStats *st = FishStatsSet_try_get_const(&w->fish_stats, id);
        const FishAge *a = FishAgeSet_try_get_const(&w->fish_ages, id);

        if (!p || !a || !p)
            continue;

        const FishType *t = &w->fish_types.types[st->type_id];
        fprintf(f, "%s %f %f %f %f\n", t->name, p->pos.x, p->pos.y, p->pos.z, a->age);
    }

    fclose(f);
}

void load_world(World *w, int *coins, const char *path, Assets *assets) {
    FILE *f = fopen(path, "r");
    if (!f)
        return;

    world_clear(w);

    fscanf(f, "%d", coins);

    int fish_count = 0;
    fscanf(f, "%d", &fish_count);

    for (int i = 0; i < fish_count; i++) {
        char type_name[32];
        Vector3 pos = {0};
        float age = 0.0f;

        fscanf(f, "%31s %f %f %f %f", type_name, &pos.x, &pos.y, &pos.z, &age);

        int type_id = fish_type_index_by_name(&w->fish_types, type_name);
        if (type_id < 0) {
            continue;
        }

        Entity e = create_fish(w, type_id, pos, (Vector3){1, 0, 0}, &assets->fish_model,
                               (Vector3){1, 1, 1});

        if (e != INVALID_ENTITY) {
            int id = entity_index(e);
            FishAge *a = FishAgeSet_get(&w->fish_ages, id);
            a->age = age;
        }
    }

    fclose(f);
}
