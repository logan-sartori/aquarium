/**
 * @file fish_types.c
 * @brief Implementation of fish type loading and management.
 */

#include "game/fish_types.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Removes trailing whitespace from a string.
 */
static void rtrim(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) {
        s[--n] = '\0';
    }
}

/**
 * @brief Finds fish type index by name.
 */
int fish_type_index_by_name(const FishTypeTable *t, const char *name) {
    for (int i = 0; i < t->count; i++) {
        if (strcmp(t->types[i].name, name) == 0)
            return i;
    }
    return -1;
}

/**
 * @brief Loads fish types from configuration file.
 */
int fish_types_load(FishTypeTable *t, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f)
        return 0;

    t->count = 0;
    char line[512];

    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n')
            continue;
        if (t->count >= MAX_FISH_TYPES)
            break;

        FishType ft = {0};
        char name[32] = {0};
        char model[128] = {0};

        int n = sscanf(line, " %31[^,], %127[^,], %d, %f, %f, %f, %f, %f, %f", name, model,
                       &ft.cost, &ft.speed, &ft.sell_value, &ft.grow_time, &ft.wander_time,
                       &ft.wander_radius, &ft.scale);

        if (n != 9)
            continue;

        rtrim(name);
        rtrim(model);

        strncpy(ft.name, name, sizeof(ft.name) - 1);
        strncpy(ft.model_path, model, sizeof(ft.model_path) - 1);

        t->types[t->count++] = ft;
    }

    fclose(f);
    return 1;
}
