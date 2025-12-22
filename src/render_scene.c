#include "game/game.h"
#include "raylib.h"
#include "systems/render_system.h"
#include <stdio.h>

/// Manages the high-level rendering pipeline, including conditional PS1-style upscaling
/// and debug overlays. This decouples rendering logic from main.c's input/simulation loop,
/// allowing the rendering mode to be toggled without affecting core game logic.
void render_scene(GameState *gs, FrameContext ctx, bool show_stats) {
    if (gs->ps1_effect_enabled) {
        // Render to low-resolution texture for PS1-style effect
        BeginTextureMode(gs->render_texture);
        ClearBackground(BACKGROUND_COLOR);

        render_system(&gs->world, ctx);

        EndTextureMode();

        // Draw the upscaled texture to screen
        BeginDrawing();
        ClearBackground(BACKGROUND_COLOR);

        DrawTexturePro(gs->render_texture.texture,
                       (Rectangle){0, 0, RENDER_TEXTURE_WIDTH, -RENDER_TEXTURE_HEIGHT},
                       (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()}, (Vector2){0, 0}, 0,
                       WHITE);
    } else {
        // Render directly to screen without PS1 effect
        BeginDrawing();
        ClearBackground(BACKGROUND_COLOR);

        render_system(&gs->world, ctx);
    }

    // Draw debug text over fish if enabled
    if (show_stats) {
        for (int i = 0; i < gs->world.fish.dense_count; i++) {
            int id = gs->world.fish.dense[i];
            Position *p = PositionSet_try_get(&gs->world.positions, id);
            Rotation *r = RotationSet_try_get(&gs->world.rotations, id);
            Fish *f = &gs->world.fish.data[i];
            if (!p || !f)
                continue;

            // Convert world position to screen coordinates
            Vector2 screen_pos = GetWorldToScreen(p->pos, ctx.camera);
            screen_pos.y -= DEBUG_TEXT_OFFSET_Y; // Offset higher above the fish

            const char *state_text = (f->state == FISH_IDLE) ? "IDLE" : "SWIMMING";
            DrawText(state_text, (int)screen_pos.x, (int)screen_pos.y, 16, GREEN);

            // Display position data
            char pos_text[64];
            sprintf(pos_text, "POS: %.1f,%.1f,%.1f", p->pos.x, p->pos.y, p->pos.z);
            DrawText(pos_text, (int)screen_pos.x, (int)screen_pos.y + 16, 12, WHITE);

            // Display rotation data if available
            if (r) {
                char rot_text[64];
                sprintf(rot_text, "ROT: Y%.1f P%.1f", r->yaw * RAD2DEG, r->pitch * RAD2DEG);
                DrawText(rot_text, (int)screen_pos.x, (int)screen_pos.y + 28, 12, WHITE);
            }
        }
    }

    if (show_stats) {
        DrawRectangle(DEBUG_RECT_X, DEBUG_RECT_Y, DEBUG_RECT_WIDTH, DEBUG_RECT_HEIGHT,
                      Fade(BLACK, 0.7f));
        DrawText(TextFormat("FPS: %d", GetFPS()), DEBUG_TEXT_START_X, DEBUG_TEXT_START_Y, 20,
                 WHITE);
        DrawText(TextFormat("Entities: %d", gs->world.positions.dense_count), DEBUG_TEXT_START_X,
                 DEBUG_TEXT_START_Y + DEBUG_TEXT_SPACING, 20, WHITE);
        DrawText(TextFormat("Fish: %d", gs->world.fish.dense_count), DEBUG_TEXT_START_X,
                 DEBUG_TEXT_START_Y + 2 * DEBUG_TEXT_SPACING, 20, WHITE);
        DrawText(TextFormat("Models: %d", gs->world.models.dense_count), DEBUG_TEXT_START_X,
                 DEBUG_TEXT_START_Y + 3 * DEBUG_TEXT_SPACING, 20, WHITE);
        DrawText(TextFormat("PS1 Effect: %s", gs->ps1_effect_enabled ? "ON" : "OFF"),
                 DEBUG_TEXT_START_X, DEBUG_TEXT_START_Y + 4 * DEBUG_TEXT_SPACING, 16, WHITE);
        DrawText("Press F1 to hide debug, T to toggle PS1", DEBUG_TEXT_START_X,
                 DEBUG_TEXT_START_Y + 5 * DEBUG_TEXT_SPACING - 4, 16, GRAY);
    }

    EndDrawing();
}