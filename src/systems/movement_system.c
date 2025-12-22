#include "systems/movement_system.h"
#include "core/constants.h"
#include "raylib.h"
#include "raymath.h"
#include <string.h>

// Grid cell for spatial partitioning to enable efficient collision detection
// by limiting checks to nearby entities only, preventing performance degradation in dense
// simulations.
typedef struct {
    int entities[GRID_CELL_CAPACITY]; // array of entity IDs in this cell
    int count;                        // number of entities in this cell
} GridCell;

// 3D spatial hash grid to accelerate collision detection from O(n²) complexity
// by only checking entities in the same or adjacent grid cells.
typedef struct {
    GridCell cells[GRID_X][GRID_Y][GRID_Z]; // 3D grid of cells
} CollisionGrid;

// Groups entities into spatial grid cells to enable localized collision processing,
// reducing computational complexity and maintaining real-time performance as entity count grows.
static void populate_collision_grid(CollisionGrid *grid, World *w) {
    // Reset grid state for each frame to prevent stale data from affecting collision detection
    memset(grid, 0, sizeof(CollisionGrid));
    for (int i = 0; i < w->positions.dense_count; i++) {
        int id = w->positions.dense[i];
        Position *p = &w->positions.data[i];

        // Map world positions to grid indices, offsetting negative coordinates to ensure valid
        // array access
        int cx = (int)((p->pos.x + TANK_WIDTH / 2) / GRID_SIZE);
        int cy = (int)(p->pos.y / GRID_SIZE);
        int cz = (int)((p->pos.z + TANK_DEPTH / 2) / GRID_SIZE);
        if (cx >= 0 && cx < GRID_X && cy >= 0 && cy < GRID_Y && cz >= 0 && cz < GRID_Z) {
            GridCell *cell = &grid->cells[cx][cy][cz];
            // Cap cell occupancy to prevent excessive computation in dense areas
            if (cell->count < GRID_CELL_CAPACITY) {
                cell->entities[cell->count++] = id;
            }
        }
    }
}

// Prevents entities within the same grid cell from overlapping by applying separation forces,
// maintaining realistic spacing and preventing visual artifacts in dense simulations.
static void resolve_cell_collisions(CollisionGrid *grid, int cx, int cy, int cz, World *w) {
    GridCell *cell = &grid->cells[cx][cy][cz];
    for (int i = 0; i < cell->count; i++) {
        int id1 = cell->entities[i];
        Position *p1 = PositionSet_try_get(&w->positions, id1);
        RenderModel *rm1 = ModelSet_try_get(&w->models, id1);
        float scale1 = rm1 ? rm1->scale : 1.0f;
        if (!p1)
            continue;
        for (int j = i + 1; j < cell->count;
             j++) { // Only check higher indices to avoid redundant pair evaluations
            int id2 = cell->entities[j];
            Position *p2 = PositionSet_try_get(&w->positions, id2);
            RenderModel *rm2 = ModelSet_try_get(&w->models, id2);
            float scale2 = rm2 ? rm2->scale : 1.0f;
            if (!p2)
                continue;
            Vector3 diff = Vector3Subtract(p1->pos, p2->pos); // vector from p2 to p1
            float dist = Vector3Length(diff);
            float effective_dist = COLLISION_MIN_DISTANCE * (scale1 + scale2) / 2.0f;
            if (dist < effective_dist && dist > 0) {     // if too close but not coincident
                Vector3 normal = Vector3Normalize(diff); // direction to separate along
                float overlap = effective_dist - dist;   // amount of overlap to resolve
                // Move each entity apart by half the overlap in opposite directions
                p1->pos = Vector3Add(p1->pos,
                                     Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                p2->pos = Vector3Subtract(
                    p2->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
            }
        }
    }
}

// Handles collisions between entities across grid cell boundaries by checking adjacent cells,
// ensuring no overlaps are missed while preventing duplicate collision resolution.
static void resolve_adjacent_collisions(CollisionGrid *grid, int cx, int cy, int cz, World *w) {
    GridCell *cell = &grid->cells[cx][cy][cz];
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dz = -1; dz <= 1; dz++) {
                if (dx == 0 && dy == 0 && dz == 0)
                    continue; // skip self

                // Skip lower indices to prevent checking pairs twice
                if (dx < 0 || (dx == 0 && dy < 0) || (dx == 0 && dy == 0 && dz < 0))
                    continue;
                int ax = cx + dx, ay = cy + dy, az = cz + dz;
                if (ax >= 0 && ax < GRID_X && ay >= 0 && ay < GRID_Y && az >= 0 && az < GRID_Z) {
                    GridCell *adj = &grid->cells[ax][ay][az];
                    for (int i = 0; i < cell->count; i++) {
                        int id1 = cell->entities[i];
                        Position *p1 = PositionSet_try_get(&w->positions, id1);
                        RenderModel *rm1 = ModelSet_try_get(&w->models, id1);
                        float scale1 = rm1 ? rm1->scale : 1.0f;
                        if (!p1)
                            continue;
                        for (int j = 0; j < adj->count; j++) {
                            int id2 = adj->entities[j];
                            Position *p2 = PositionSet_try_get(&w->positions, id2);
                            RenderModel *rm2 = ModelSet_try_get(&w->models, id2);
                            float scale2 = rm2 ? rm2->scale : 1.0f;
                            if (!p2)
                                continue;
                            Vector3 diff = Vector3Subtract(p1->pos, p2->pos);
                            float dist = Vector3Length(diff);
                            float effective_dist =
                                COLLISION_MIN_DISTANCE * (scale1 + scale2) / 2.0f;
                            if (dist < effective_dist && dist > 0) {
                                Vector3 normal = Vector3Normalize(diff);
                                float overlap = effective_dist - dist;
                                // Separate overlapping entities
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

// Update positions based on velocities and handle collisions
// ECS system that processes all entities with velocity and position components
/// Updates entity positions and resolves collisions to maintain realistic movement
/// and prevent entities from overlapping or escaping the simulation bounds.
void movement_system(World *w) {
    // Use frame time for consistent physics regardless of frame rate
    float dt = GetFrameTime();
    // Apply velocity changes to positions for smooth, continuous movement
    for (int i = 0; i < w->velocities.dense_count; i++) {
        int id = w->velocities.dense[i];
        Position *pos = PositionSet_try_get(&w->positions, id);
        Velocity *vel = &w->velocities.data[i];
        if (pos) {
            // Integrate velocity over time for accurate position updates
            pos->pos.x += vel->vel.x * dt;
            pos->pos.y += vel->vel.y * dt;
            pos->pos.z += vel->vel.z * dt;

            // Prevent entities from leaving the aquarium volume for contained simulation
            pos->pos.x = Clamp(pos->pos.x, -TANK_WIDTH / 2, TANK_WIDTH / 2);
            pos->pos.y = Clamp(pos->pos.y, 0.0f, TANK_HEIGHT);
            pos->pos.z = Clamp(pos->pos.z, -TANK_DEPTH / 2, TANK_DEPTH / 2);
        }
    }

    // Partition space to enable efficient collision detection in large simulations
    CollisionGrid grid;
    populate_collision_grid(&grid, w);

    // Process all collision pairs to maintain entity separation and realistic spacing
    for (int cx = 0; cx < GRID_X; cx++) {
        for (int cy = 0; cy < GRID_Y; cy++) {
            for (int cz = 0; cz < GRID_Z; cz++) {
                resolve_cell_collisions(&grid, cx, cy, cz, w);
                resolve_adjacent_collisions(&grid, cx, cy, cz, w);
            }
        }
    }

    // Re-clamp positions after collision resolution to ensure containment
    for (int i = 0; i < w->positions.dense_count; i++) {
        Position *pos = &w->positions.data[i];
        pos->pos.x = Clamp(pos->pos.x, -TANK_WIDTH / 2, TANK_WIDTH / 2);
        pos->pos.y = Clamp(pos->pos.y, 0.0f, TANK_HEIGHT);
        pos->pos.z = Clamp(pos->pos.z, -TANK_DEPTH / 2, TANK_DEPTH / 2);
    }
}