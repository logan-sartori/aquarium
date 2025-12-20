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

static void rtrim(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) {
        s[--n] = '\0';
    }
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

        /* name, cost, speed, sell_value, grow_time, wander_time, wander_radius */
        int n = sscanf(line, " %31[^,], %d, %f, %d, %f, %f, %f", name, &ft.cost, &ft.speed,
                       &ft.sell_value, &ft.grow_time, &ft.wander_time, &ft.wander_radius);

        if (n != 7)
            continue;

        rtrim(name);
        strncpy(ft.name, name, sizeof(ft.name) - 1);
        ft.name[sizeof(ft.name) - 1] = '\0';

        t->types[t->count++] = ft;
    }

    fclose(f);
    return 1;
}
