#include "game/types.h"
#include <stdio.h>
#include <string.h>

static void rtrim(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) {
        s[--n] = '\0';
    }
}

/// Looks up fish type by name to enable string-based configuration
/// and make spawning code more readable and maintainable.
int fish_type_index_by_name(const FishTypeTable *t, const char *name) {
    for (int i = 0; i < t->count; i++) {
        if (strcmp(t->types[i].name, name) == 0)
            return i;
    }
    return -1;
}

/// Loads fish type definitions from CSV file to enable data-driven configuration
/// without hardcoding values, allowing easy modification and extension of fish behaviors.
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

/// Finds prop type by name for consistent string-based prop spawning
/// and configuration across the codebase.
int prop_type_index_by_name(const PropTypeTable *t, const char *name) {
    for (int i = 0; i < t->count; i++) {
        if (strcmp(t->types[i].name, name) == 0)
            return i;
    }
    return -1;
}

/// Parses prop type configurations from external file to keep environmental
/// objects configurable and separate from code, enabling easy scene customization.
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
        float scale = 1.0f;

        int n = sscanf(line, " %31[^,], %127[^,], %f", name, model, &scale);
        if (n < 2)
            continue;

        rtrim(name);
        rtrim(model);

        strncpy(pt.name, name, sizeof(pt.name) - 1);
        strncpy(pt.model_path, model, sizeof(pt.model_path) - 1);
        pt.model_id = -1;
        pt.scale = scale;

        t->types[t->count++] = pt;
    }

    fclose(f);
    return 1;
}