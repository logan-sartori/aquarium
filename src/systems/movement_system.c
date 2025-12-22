/**
 * @file movement_system.c
 * @brief Implementation of physics movement and collision system.
 *
 * Handles kinematic movement integration and resolves collisions to prevent
 * entities from overlapping. Ensures realistic positioning within the simulation.
 *
 * WHY: Entities must move smoothly and realistically without passing through
 * each other or the environment. Collision resolution maintains spatial integrity.
 *
 * HOW: Integrate velocity into position, clamp to bounds, then check/resolve
 * pairwise overlaps using simple sphere-based separation.
 */

#include "systems/movement_system.h"
#include "core/constants.h"
#include "raylib.h"
#include "raymath.h"
#include <string.h> // for memset

/**
 * @brief Cell structure for spatial partitioning grid.
 * Holds up to 20 entity IDs per cell for collision checks.
 */
typedef struct {
    int entities[20]; /**< Array of entity IDs in this cell */
    int count;        /**< Number of entities in this cell */
} GridCell;

/**
 * @brief 3D grid for spatial partitioning of collision entities.
 * Divides the tank into cells to optimize collision detection.
 */
typedef struct {
    GridCell cells[GRID_X][GRID_Y][GRID_Z]; /**< 3D array of grid cells */
} CollisionGrid;

/**
 * @brief Populates the collision grid with movable entities.
 * @param grid Pointer to the collision grid to populate.
 * @param w Pointer to the ECS world.
 */
static void populate_collision_grid(CollisionGrid *grid, World *w) {
    memset(grid, 0, sizeof(CollisionGrid));
    for (int i = 0; i < w->positions.dense_count; i++) {
        int id = w->positions.dense[i];
        Position *p = &w->positions.data[i];
        // Skip food for collision
        if (FoodSet_try_get(&w->foods, id)) continue;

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

/**
 * @brief Resolves collisions within a single grid cell.
 * @param grid Pointer to the collision grid.
 * @param cx X index of the cell.
 * @param cy Y index of the cell.
 * @param cz Z index of the cell.
 * @param w Pointer to the ECS world.
 */
static void resolve_cell_collisions(CollisionGrid *grid, int cx, int cy, int cz, World *w) {
    GridCell *cell = &grid->cells[cx][cy][cz];
    for (int i = 0; i < cell->count; i++) {
        int id1 = cell->entities[i];
        Position *p1 = PositionSet_try_get(&w->positions, id1);
        if (!p1) continue;
        for (int j = i + 1; j < cell->count; j++) {
            int id2 = cell->entities[j];
            Position *p2 = PositionSet_try_get(&w->positions, id2);
            if (!p2) continue;
            Vector3 diff = Vector3Subtract(p1->pos, p2->pos);
            float dist = Vector3Length(diff);
            if (dist < COLLISION_MIN_DISTANCE && dist > 0) {
                Vector3 normal = Vector3Normalize(diff);
                float overlap = COLLISION_MIN_DISTANCE - dist;
                p1->pos = Vector3Add(p1->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                p2->pos = Vector3Subtract(p2->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
            }
        }
    }
}

/**
 * @brief Resolves collisions between a cell and its adjacent cells.
 * Only checks adjacent cells with higher indices to avoid duplicate checks.
 * @param grid Pointer to the collision grid.
 * @param cx X index of the current cell.
 * @param cy Y index of the current cell.
 * @param cz Z index of the current cell.
 * @param w Pointer to the ECS world.
 */
static void resolve_adjacent_collisions(CollisionGrid *grid, int cx, int cy, int cz, World *w) {
    GridCell *cell = &grid->cells[cx][cy][cz];
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dz = -1; dz <= 1; dz++) {
                if (dx == 0 && dy == 0 && dz == 0) continue;
                // Only check adjacent cells with higher indices to avoid duplicates
                if (dx < 0 || (dx == 0 && dy < 0) || (dx == 0 && dy == 0 && dz < 0)) continue;
                int ax = cx + dx, ay = cy + dy, az = cz + dz;
                if (ax >= 0 && ax < GRID_X && ay >= 0 && ay < GRID_Y && az >= 0 && az < GRID_Z) {
                    GridCell *adj = &grid->cells[ax][ay][az];
                    for (int i = 0; i < cell->count; i++) {
                        int id1 = cell->entities[i];
                        Position *p1 = PositionSet_try_get(&w->positions, id1);
                        if (!p1) continue;
                        for (int j = 0; j < adj->count; j++) {
                            int id2 = adj->entities[j];
                            Position *p2 = PositionSet_try_get(&w->positions, id2);
                            if (!p2) continue;
                            Vector3 diff = Vector3Subtract(p1->pos, p2->pos);
                            float dist = Vector3Length(diff);
                            if (dist < COLLISION_MIN_DISTANCE && dist > 0) {
                                Vector3 normal = Vector3Normalize(diff);
                                float overlap = COLLISION_MIN_DISTANCE - dist;
                                p1->pos = Vector3Add(p1->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                                p2->pos = Vector3Subtract(p2->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                            }
                        }
                    }
                }
            }
        }
    }
}

/**
 * @brief Updates positions and resolves collisions for movable entities.
 *
 * Applies velocity-based movement, enforces boundary constraints, and prevents
 * entity overlap through post-movement collision resolution.
 */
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

            // Clamp to tank bounds (scene width 50, depth 25, height 20)
            pos->pos.x = Clamp(pos->pos.x, -25.0f, 25.0f);
            pos->pos.y = Clamp(pos->pos.y, 0.0f, 20.0f);
            pos->pos.z = Clamp(pos->pos.z, -12.5f, 12.5f);
        }
    }

    // Collision resolution using spatial grid
    // WHY: Reduces O(n^2) collision checks to localized grid-based checks for better performance.
    // HOW: Populate grid with entities, then check collisions within cells and between adjacent cells.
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

    // Update food floating motion
    for (int i = 0; i < w->foods.dense_count; i++) {
        int id = w->foods.dense[i];
        Velocity *vel = VelocitySet_try_get(&w->velocities, id);
        if (vel) {
            // Gentle floating: oscillate y velocity
            vel->vel.y = 0.1f + sinf(GetTime() * 2.0f) * 0.05f;
        }
    }

    // Re-clamp after collision resolution
    for (int i = 0; i < w->positions.dense_count; i++) {
        Position *pos = &w->positions.data[i];
        pos->pos.x = Clamp(pos->pos.x, -25.0f, 25.0f);
        pos->pos.y = Clamp(pos->pos.y, 0.0f, 20.0f);
        pos->pos.z = Clamp(pos->pos.z, -12.5f, 12.5f);
    }
}