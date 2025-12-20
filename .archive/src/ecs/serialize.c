#include "ecs/serialize.h"
#include "constants.h"
#include "ecs/ecs.h"
#include "game/fish_types.h"
#include <raylib.h>
#include <stdio.h>

void save_world(const World *w, int coins, const char *path) {
    TraceLog(LOG_INFO, "save_world not implemented yet");
    // FILE *f = fopen(path, "w");
    // if (!f)
    //     return;
    //
    // fprintf(f, "%d\n", coins);
    //
    // // Save fish count (Ai entries)
    // fprintf(f, "%d\n", w->ais.dense_count);
    //
    // for (int i = 0; i < w->ais.dense_count; i++) {
    //     int id = w->ais.dense[i];
    //
    //     const Position *p = PositionSet_try_get_const(&w->positions, id);
    //     const FishStats *st = FishStatsSet_try_get_const(&w->fish_stats, id);
    //     const FishAge *a = FishAgeSet_try_get_const(&w->fish_ages, id);
    //
    //     if (!p || !st || !a)
    //         continue;
    //
    //     if (st->type_id >= (uint8_t)w->fish_types.count)
    //         continue;
    //
    //     const FishType *t = &w->fish_types.types[st->type_id];
    //
    //     // typeName x y z age
    //     fprintf(f, "%s %f %f %f %f\n", t->name, p->pos.x, p->pos.y, p->pos.z, a->age);
    // }
    //
    // fclose(f);
}

void load_world(World *w, int *coins, const char *path, Assets *assets) {
    TraceLog(LOG_INFO, "load_world not implemented yet");
    // FILE *f = fopen(path, "r");
    // if (!f)
    //     return;
    //
    // world_clear(w);
    //
    // // IMPORTANT: ensure fish types are available after clearing
    // if (!fish_types_load(&w->fish_types, FISH_TYPES_PATH)) {
    //     TraceLog(LOG_ERROR, "Failed to load fish types: %s", FISH_TYPES_PATH);
    //     fclose(f);
    //     return;
    // }
    //
    // if (fscanf(f, "%d", coins) != 1) {
    //     fclose(f);
    //     return;
    // }
    //
    // int fish_count = 0;
    // if (fscanf(f, "%d", &fish_count) != 1) {
    //     fclose(f);
    //     return;
    // }
    //
    // for (int i = 0; i < fish_count; i++) {
    //     char type_name[32] = {0};
    //     Vector3 pos = {0};
    //     float age = 0.0f;
    //
    //     if (fscanf(f, "%31s %f %f %f %f", type_name, &pos.x, &pos.y, &pos.z, &age) != 5)
    //         break;
    //
    //     int type_id = fish_type_index_by_name(&w->fish_types, type_name);
    //     if (type_id < 0)
    //         continue;
    //
    //     Entity e = create_fish(w, type_id, pos, (Vector3){1, 0, 0}, &assets->clownfish_model,
    //                            (Vector3){1, 1, 1});
    //
    //     if (e != INVALID_ENTITY) {
    //         int id = (int)entity_index(e);
    //         FishAge *a = FishAgeSet_get(&w->fish_ages, id);
    //         a->age = age;
    //     }
    // }
    //
    // fclose(f);
}
