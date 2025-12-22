#include "systems/movement_system.h"
#include "core/constants.h"
#include "raylib.h"
#include "raymath.h"
#include <string.h>

// Grid cell for spatial partitioning to hold up to 20 entities
typedef struct {
    int entities[20]; // array of entity IDs in this cell
    int count;        // number of entities in this cell
} GridCell;

// Collision grid for efficient collision detection using spatial hashing
typedef struct {
    GridCell cells[GRID_X][GRID_Y][GRID_Z]; // 3D grid of cells
} CollisionGrid;

// Populate the collision grid with entities based on their positions
// This spatial partitioning reduces collision checks from O(n^2) to O(n) by grouping nearby
// entities
static void populate_collision_grid(CollisionGrid *grid, World *w) {
    memset(grid, 0, sizeof(CollisionGrid)); // clear the grid for fresh population
    for (int i = 0; i < w->positions.dense_count; i++) {
        int id = w->positions.dense[i];
        Position *p = &w->positions.data[i];

        // Convert world coordinates to grid coordinates with offset for negative values
        int cx = (int)((p->pos.x + 25.0f) / GRID_SIZE);
        int cy = (int)(p->pos.y / GRID_SIZE);
        int cz = (int)((p->pos.z + 12.5f) / GRID_SIZE);
        if (cx >= 0 && cx < GRID_X && cy >= 0 && cy < GRID_Y && cz >= 0 && cz < GRID_Z) {
            GridCell *cell = &grid->cells[cx][cy][cz];
            if (cell->count < 20) { // limit entities per cell to prevent overflow
                cell->entities[cell->count++] = id;
            }
        }
    }
}

// Resolve collisions within a single grid cell by separating overlapping entities
// Uses impulse-based resolution to prevent entities from occupying the same space
static void resolve_cell_collisions(CollisionGrid *grid, int cx, int cy, int cz, World *w) {
    GridCell *cell = &grid->cells[cx][cy][cz];
    for (int i = 0; i < cell->count; i++) {
        int id1 = cell->entities[i];
        Position *p1 = PositionSet_try_get(&w->positions, id1);
        if (!p1)
            continue;
        for (int j = i + 1; j < cell->count; j++) { // check pairs to avoid double processing
            int id2 = cell->entities[j];
            Position *p2 = PositionSet_try_get(&w->positions, id2);
            if (!p2)
                continue;
            Vector3 diff = Vector3Subtract(p1->pos, p2->pos); // vector from p2 to p1
            float dist = Vector3Length(diff);
            if (dist < COLLISION_MIN_DISTANCE && dist > 0) {   // if too close but not coincident
                Vector3 normal = Vector3Normalize(diff);       // direction to separate along
                float overlap = COLLISION_MIN_DISTANCE - dist; // amount of overlap to resolve
                // Move each entity apart by half the overlap in opposite directions
                p1->pos = Vector3Add(p1->pos,
                                     Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
                p2->pos = Vector3Subtract(
                    p2->pos, Vector3Scale(normal, overlap * COLLISION_RESOLUTION_FACTOR));
            }
        }
    }
}

// Resolve collisions between entities in adjacent cells to handle boundary crossings
// Only checks cells in one direction to avoid duplicate checks across the grid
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
void movement_system(World *w) {
    float dt = GetFrameTime(); // get time delta for frame-rate independent movement
    // Integrate velocity into position for all moving entities
    for (int i = 0; i < w->velocities.dense_count; i++) {
        int id = w->velocities.dense[i];
        Position *pos = PositionSet_try_get(&w->positions, id);
        Velocity *vel = &w->velocities.data[i];
        if (pos) {
            // Euler integration: position += velocity * time
            pos->pos.x += vel->vel.x * dt;
            pos->pos.y += vel->vel.y * dt;
            pos->pos.z += vel->vel.z * dt;

            // Clamp positions to aquarium bounds to prevent entities from escaping
            pos->pos.x = Clamp(pos->pos.x, -TANK_WIDTH / 2, TANK_WIDTH / 2);
            pos->pos.y = Clamp(pos->pos.y, 0.0f, TANK_HEIGHT);
            pos->pos.z = Clamp(pos->pos.z, -TANK_DEPTH / 2, TANK_DEPTH / 2);
        }
    }

    // Use spatial partitioning for efficient collision detection
    CollisionGrid grid;
    populate_collision_grid(&grid, w);

    // Resolve collisions within and between adjacent grid cells
    for (int cx = 0; cx < GRID_X; cx++) {
        for (int cy = 0; cy < GRID_Y; cy++) {
            for (int cz = 0; cz < GRID_Z; cz++) {
                resolve_cell_collisions(&grid, cx, cy, cz, w);
                resolve_adjacent_collisions(&grid, cx, cy, cz, w);
            }
        }
    }

    // Final clamping to ensure no entity is outside bounds after collision resolution
    for (int i = 0; i < w->positions.dense_count; i++) {
        Position *pos = &w->positions.data[i];
        pos->pos.x = Clamp(pos->pos.x, -TANK_WIDTH / 2, TANK_WIDTH / 2);
        pos->pos.y = Clamp(pos->pos.y, 0.0f, TANK_HEIGHT);
        pos->pos.z = Clamp(pos->pos.z, -TANK_DEPTH / 2, TANK_DEPTH / 2);
    }
}