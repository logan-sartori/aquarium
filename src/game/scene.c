/**
 * @file scene.c
 * @brief Implementation of aquarium scene management.
 */

#include "game/scene.h"
#include <rlgl.h>
#include <string.h>

/**
 * @brief Initializes scene with default aquarium layout.
 */
void scene_init_default(Scene *s) {
    memset(s, 0, sizeof(Scene));

    s->width = 50.0f;
    s->depth = 25.0f;
    s->height = 20.0f;

    s->ground_model_id = -1; // Invalid model ID
    s->ground_pos = (Vector3){0, 0, 0};

    s->water_top = (Color){90, 150, 220, 255};
    s->water_bottom = (Color){20, 40, 90, 255};
    s->fog_color = (Color){80, 120, 180, 255};
}

/**
 * @brief Renders the scene environment, including bounding planes.
 * @param s Pointer to scene data.
 * @param assets Pointer to asset manager.
 */
void scene_render(const Scene *s, Assets *assets) {
    // Draw semi-transparent bounding planes first to avoid depth issues with ground
    // Skips front plane (z=12.5) to prevent view obstruction
    rlDisableBackfaceCulling(); // Render both sides of transparent planes

    rlBegin(RL_TRIANGLES);

    // Bottom plane (y=-0.01)
    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);

    // Top plane (y=20)
    rlColor4ub(0, 0, 0, 40);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);

    // Left plane (x=-25)
    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, 12.5f);

    // Right plane (x=25)
    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);

    // Back plane (z=-12.5)
    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);

    // Top plane (y=20)
    rlColor4ub(0, 0, 0, 40);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);

    // Left plane (x=-25)
    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, 12.5f);

    // Right plane (x=25) - higher opacity, reversed winding
    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);

    // Back plane (z=-12.5), adjusted winding
    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);

    rlEnd();
    rlEnableBackfaceCulling();

    Model *ground = assets_get_model(assets, s->ground_model_id);
    if (ground)
        DrawModel(*ground, s->ground_pos, .5f, WHITE);
}
