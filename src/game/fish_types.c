#include "game/fish_types.h"
#include <stdio.h>
#include <string.h>

int fish_type_index_by_name(const FishTypeTable *t, const char *name) {
    for (int i = 0; i < t->count; i++) {
        if (strcmp(t->types[i].name, name) == 0)
            return i;
    }
    return -1;
}

int fish_types_load(FishTypeTable *t, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f)
        return 0;

    t->count = 0;
    char line[256];

    while (fgets(line, (int)sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n')
            continue;
        if (t->count >= MAX_FISH_TYPES)
            break;

        FishType ft = {0};
        char name[32] = {0};

        /* parse: name, cost, speed, income_amount, income_interval, wander_time */
        int n = sscanf(line, " %31[^,], %d, %f, %d, %f, %f, %f", name, &ft.cost, &ft.speed,
                       &ft.sell_value, &ft.grow_time, &ft.wander_time, &ft.wander_radius);

        if (n != 6)
            continue;

        strncpy(ft.name, name, sizeof(ft.name) - 1);
        t->types[t->count++] = ft;
    }

    fclose(f);
    return 1;
}
