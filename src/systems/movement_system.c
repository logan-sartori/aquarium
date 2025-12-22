#include "systems/movement_system.h"
#include "core/constants.h"
#include "raylib.h"
#include "raymath.h"
#include <string.h>

typedef struct {
    int entities[20];
    int count;
} GridCell;

typedef struct {
    GridCell cells[GRID_X][GRID_Y][GRID_Z];
} CollisionGrid;

static void populate_collision_grid(CollisionGrid *grid, World *w) {
    memset(grid, 0, sizeof(CollisionGrid));
    for (int i = 0; i < w->positions.dense_count; i++) {
        int id = w->positions.dense[i];
        Position *p = &w->positions.data[i];

        int cx = (int)((p->pos.x + 25.0f) / GRID_SIZE);
        int cy = (int)(p->pos.y / GRID_SIZE);
        int cz = (int)((p->pos.z + 12.5f) / GRID_SIZE);
        if (cx >= 0 && cx < GRID_X && cy >= 0 && cy < GRID_Y && cz >= 0 && cz < GRID_Z) {
            GridCell *cell = &grid->cells[cx][cy][cz];
            if (cell->count < 20) {
                cell->entities[cell->count++] = id;
            }
        }
    }
}

static void resolve_cell_collisions(CollisionGrid *grid, int cx, int cy, int cz, World *w) {
    GridCell *cell = &grid->cells[cx][cy][cz];
    for (int i = 0; i < cell->count; i++) {
        int id1 = cell->entities[i];
        Position *p1 = PositionSet_try_get(&w->positions, id1);
        if (!p1)
            continue;
        for (int j = i + 1; j < cell->count; j++) {
            int id2 = cell->entities[j];
            Position *p2 = PositionSet_try_get(&w->positions, id2);
            if (!p2)
                continue;
            Vector3 diff = Vector3Subtract(p1->pos, p2->pos);
            float dist = Vector3Length(diff);
            if (dist < COLLISION_MIN_DISTANCE && dist > 0) {
                Vector3 normal = Vector3Normalize(diff);
                float overlap = COLLISION_MIN_DISTANCE - dist;
                p1->pos = Vector3Add(p1->pos,
                                     Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                p2->pos = Vector3Subtract(
                    p2->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
            }
        }
    }
}

static void resolve_adjacent_collisions(CollisionGrid *grid, int cx, int cy, int cz, World *w) {
    GridCell *cell = &grid->cells[cx][cy][cz];
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dz = -1; dz <= 1; dz++) {
                if (dx == 0 && dy == 0 && dz == 0)
                    continue;

                if (dx < 0 || (dx == 0 && dy < 0) || (dx == 0 && dy == 0 && dz < 0))
                    continue;
                int ax = cx + dx, ay = cy + dy, az = cz + dz;
                if (ax >= 0 && ax < GRID_X && ay >= 0 && ay < GRID_Y && az >= 0 && az < GRID_Z) {
                    GridCell *adj = &grid->cells[ax][ay][az];
                    for (int i = 0; i < cell->count; i++) {
                        int id1 = cell->entities[i];
                        Position *p1 = PositionSet_try_get(&w->positions, id1);
                        if (!p1)
                            continue;
                        for (int j = 0; j < adj->count; j++) {
                            int id2 = adj->entities[j];
                            Position *p2 = PositionSet_try_get(&w->positions, id2);
                            if (!p2)
                                continue;
                            Vector3 diff = Vector3Subtract(p1->pos, p2->pos);
                            float dist = Vector3Length(diff);
                            if (dist < COLLISION_MIN_DISTANCE && dist > 0) {
                                Vector3 normal = Vector3Normalize(diff);
                                float overlap = COLLISION_MIN_DISTANCE - dist;
                                p1->pos = Vector3Add(
                                    p1->pos,
                                    Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                                p2->pos = Vector3Subtract(
                                    p2->pos,
                                    Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                            }
                        }
                    }
                }
            }
        }
    }
}

void movement_system(World *w) {
    float dt = GetFrameTime();
    for (int i = 0; i < w->velocities.dense_count; i++) {
        int id = w->velocities.dense[i];
        Position *pos = PositionSet_try_get(&w->positions, id);
        Velocity *vel = &w->velocities.data[i];
        if (pos) {
            pos->pos.x += vel->vel.x * dt;
            pos->pos.y += vel->vel.y * dt;
            pos->pos.z += vel->vel.z * dt;

            pos->pos.x = Clamp(pos->pos.x, -25.0f, 25.0f);
            pos->pos.y = Clamp(pos->pos.y, 0.0f, 20.0f);
            pos->pos.z = Clamp(pos->pos.z, -12.5f, 12.5f);
        }
    }

    CollisionGrid grid;
    populate_collision_grid(&grid, w);

    for (int cx = 0; cx < GRID_X; cx++) {
        for (int cy = 0; cy < GRID_Y; cy++) {
            for (int cz = 0; cz < GRID_Z; cz++) {
                resolve_cell_collisions(&grid, cx, cy, cz, w);
                resolve_adjacent_collisions(&grid, cx, cy, cz, w);
            }
        }
    }

    for (int i = 0; i < w->positions.dense_count; i++) {
        Position *pos = &w->positions.data[i];
        pos->pos.x = Clamp(pos->pos.x, -25.0f, 25.0f);
        pos->pos.y = Clamp(pos->pos.y, 0.0f, 20.0f);
        pos->pos.z = Clamp(pos->pos.z, -12.5f, 12.5f);
    }
}