/**
 * @file init.c
 * @brief Game initialization implementation.
 *
 * Handles setup of the ECS world, asset loading, game context, lighting,
 * and initial entity spawning.
 */

#include "game/init.h"
#include "game/spawn_manager.h"

/**
 * @brief Initializes all game subsystems.
 *
 * Sets up the ECS world, loads fish/prop types and assets, initializes
 * lighting, and spawns initial entities.
 *
 * @param gs Pointer to GameState to initialize.
 */
void init_game(GameState *gs) {
    world_init(&gs->world);
    game_context_init(&gs->game_context);
    assets_init(&gs->assets);
    lighting_init(&gs->lighting);
    assets_set_render_shader(&gs->assets, gs->lighting.shader);

    assets_register_fish_types(&gs->assets, &gs->game_context.fish_types);
    // assets_register_prop_types(&gs->assets, &gs->game_context.prop_types);

    scene_init_default(&gs->scene);
    // gs->scene.ground_model_id = assets_register_model(&gs->assets, "assets/ground_sand.glb");

    spawn_entities(&gs->world, &gs->game_context, &gs->assets);
}
