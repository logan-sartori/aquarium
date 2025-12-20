#pragma once
#include <assert.h>

/*
Sparse set for entity indices in [0, MAX).
Dense arrays are packed; sparse maps entity index -> dense index (or -1).
*/

#define DECLARE_SPARSE_SET(T, NAME, MAX)                            \
typedef struct {                                                    \
    int dense_count;                                                \
    int dense[MAX];                                                 \
    T   data[MAX];                                                  \
    int sparse[MAX];                                                \
} NAME;                                                             \
                                                                    \
static inline void NAME##_init(NAME* s) {                           \
    s->dense_count = 0;                                             \
    for (int i = 0; i < MAX; i++) s->sparse[i] = -1;                \
}                                                                   \
                                                                    \
static inline int NAME##_has(const NAME* s, int e) {                \
    if (e < 0 || e >= MAX) return 0;                                \
    int i = s->sparse[e];                                           \
    return i >= 0 && i < s->dense_count && s->dense[i] == e;        \
}                                                                   \
                                                                    \
static inline T* NAME##_try_get(NAME* s, int e) {                   \
    return NAME##_has(s, e) ? &s->data[s->sparse[e]] : 0;           \
}                                                                   \
                                                                    \
static inline const T* NAME##_try_get_const(const NAME* s, int e) { \
    return NAME##_has(s, e) ? &s->data[s->sparse[e]] : 0;           \
}                                                                   \
                                                                    \
static inline T* NAME##_get(NAME* s, int e) {                       \
    assert(NAME##_has(s, e));                                       \
    return &s->data[s->sparse[e]];                                  \
}                                                                   \
                                                                    \
static inline void NAME##_add(NAME* s, int e, T v) {                \
    assert(e >= 0 && e < MAX);                                      \
    assert(!NAME##_has(s, e));                                      \
    int i = s->dense_count++;                                       \
    s->dense[i] = e;                                                \
    s->data[i] = v;                                                 \
    s->sparse[e] = i;                                               \
}                                                                   \
                                                                    \
static inline void NAME##_remove(NAME* s, int e) {                  \
    assert(e >= 0 && e < MAX);                                      \
    assert(NAME##_has(s, e));                                       \
    int i = s->sparse[e];                                           \
    int last = --s->dense_count;                                    \
    if (i != last) {                                                \
        s->dense[i] = s->dense[last];                               \
        s->data[i]  = s->data[last];                                \
        s->sparse[s->dense[i]] = i;                                 \
    }                                                               \
    s->sparse[e] = -1;                                              \
}
