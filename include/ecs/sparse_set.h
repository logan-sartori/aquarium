/**
 * @file sparse_set.h
 * @brief Sparse set data structure for efficient ECS component storage.
 *
 * A sparse set provides O(1) insertion, deletion, and lookup operations.
 * It uses a sparse array for indirect indexing and a dense array for
 * contiguous storage of component data. This is ideal for ECS where
 * entities have optional components.
 */

#pragma once
#include <assert.h>

/**
 * @def DECLARE_SPARSE_SET(T, NAME, MAX)
 * @brief Macro to declare a sparse set type for storing components.
 *
 * Creates a sparse set struct and associated functions for managing
 * component data. The sparse set ensures fast operations by maintaining
 * both sparse and dense representations.
 *
 * @param T Component type to store
 * @param NAME Name for the sparse set type and functions
 * @param MAX Maximum number of entities
 */
#define DECLARE_SPARSE_SET(T, NAME, MAX)                                                           \
    /** Sparse set struct for type T */                                                            \
    typedef struct {                                                                               \
        int dense_count; /**< Number of elements in dense array */                                 \
        int dense[MAX];  /**< Dense array of entity indices */                                     \
        T data[MAX];     /**< Dense array of component data */                                     \
        int sparse[MAX]; /**< Sparse array for index lookup */                                     \
    } NAME;                                                                                        \
                                                                                                   \
    /** Initializes the sparse set */                                                              \
    static inline void NAME##_init(NAME *s) {                                                      \
        s->dense_count = 0;                                                                        \
        for (int i = 0; i < MAX; i++)                                                              \
            s->sparse[i] = -1;                                                                     \
    }                                                                                              \
                                                                                                   \
    /** Checks if entity has this component */                                                     \
    static inline int NAME##_has(const NAME *s, int e) {                                           \
        if (e < 0 || e >= MAX)                                                                     \
            return 0;                                                                              \
        int i = s->sparse[e];                                                                      \
        return i >= 0 && i < s->dense_count && s->dense[i] == e;                                   \
    }                                                                                              \
                                                                                                   \
    /** Tries to get component pointer, returns NULL if not found */                               \
    static inline T *NAME##_try_get(NAME *s, int e) {                                              \
        return NAME##_has(s, e) ? &s->data[s->sparse[e]] : 0;                                      \
    }                                                                                              \
                                                                                                   \
    /** Gets component pointer (asserts entity has component) */                                   \
    static inline T *NAME##_get(NAME *s, int e) {                                                  \
        assert(NAME##_has(s, e));                                                                  \
        return &s->data[s->sparse[e]];                                                             \
    }                                                                                              \
                                                                                                   \
    /** Adds component to entity */                                                                \
    static inline void NAME##_add(NAME *s, int e, T v) {                                           \
        assert(e >= 0 && e < MAX);                                                                 \
        assert(!NAME##_has(s, e));                                                                 \
                                                                                                   \
        int i = s->dense_count++;                                                                  \
        s->dense[i] = e;                                                                           \
        s->data[i] = v;                                                                            \
        s->sparse[e] = i;                                                                          \
    }                                                                                              \
                                                                                                   \
    /** Removes component from entity */                                                           \
    static inline void NAME##_remove(NAME *s, int e) {                                             \
        assert(e >= 0 && e < MAX);                                                                 \
        assert(NAME##_has(s, e));                                                                  \
                                                                                                   \
        int i = s->sparse[e];                                                                      \
        int last = --s->dense_count;                                                               \
                                                                                                   \
        if (i != last) {                                                                           \
            s->dense[i] = s->dense[last];                                                          \
            s->data[i] = s->data[last];                                                            \
            s->sparse[s->dense[i]] = i;                                                            \
        }                                                                                          \
                                                                                                   \
        s->sparse[e] = -1;                                                                         \
    }
