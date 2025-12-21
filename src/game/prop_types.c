/**
 * @file prop_types.c
 * @brief Implementation of prop type loading and management.
 */

#include "game/prop_types.h"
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
 * @brief Finds prop type index by name.
 */
int prop_type_index_by_name(const PropTypeTable *t, const char *name) {
    for (int i = 0; i < t->count; i++) {
        if (strcmp(t->types[i].name, name) == 0)
            return i;
    }
    return -1;
}

/**
 * @brief Loads prop types from configuration file.
 */
int prop_types_load(PropTypeTable *t, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f)
        return 0;

    t->count = 0;
    char line[512];

    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#' || line[0] == '\n')
            continue;
        if (t->count >= MAX_PROP_TYPES)
            break;

        PropType pt = {0};
        char name[32] = {0};
        char model[128] = {0};

        // format: name, model_path
        int n = sscanf(line, " %31[^,], %127[^,\n]", name, model);
        if (n != 2)
            continue;

        rtrim(name);
        rtrim(model);

        strncpy(pt.name, name, sizeof(pt.name) - 1);
        strncpy(pt.model_path, model, sizeof(pt.model_path) - 1);
        pt.model_id = -1;

        t->types[t->count++] = pt;
    }

    fclose(f);
    return 1;
}
