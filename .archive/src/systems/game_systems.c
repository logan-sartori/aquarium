#include "systems/game_systems.h"
#include "raymath.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FrameContext g_ctx;

void systems_set_context(FrameContext ctx) { g_ctx = ctx; }

void sys_age(World *w, CommandBuffer *cb, EventQueue *eq, float dt) {
    // (void)cb;
    // (void)eq;
    //
    // for (int i = 0; i < w->fish_ages.dense_count; i++) {
    //     int id = w->fish_ages.dense[i];
    //     FishAge *g = &w->fish_ages.data[id];
    //     g->age += dt;
    // }
}

void sys_ai(World *w, CommandBuffer *cb, EventQueue *eq, float dt) {
    // (void)cb;
    // (void)eq;
    // for (int i = 0; i < w->ais.dense_count; i++) {
    //     int id = w->ais.dense[i];
    //     Ai *ai = &w->ais.data[i];
    //     Position *p = PositionSet_get(&w->positions, id);
    //     Velocity *v = VelocitySet_get(&w->velocities, id);
    //
    //     FishStats *st = FishStatsSet_get(&w->fish_stats, id);
    //     if (st->type_id >= (uint8_t)w->fish_types.count)
    //         continue;
    //
    //     FishType *t = &w->fish_types.types[st->type_id];
    //
    //     ai->timer -= dt;
    //     if (ai->timer <= 0.0f) {
    //         float r = t->wander_radius;
    //         float rx = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
    //         float rz = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
    //
    //         ai->target = (Vector3){p->pos.x + rx * r, 0.0f, p->pos.z + rz * r};
    //
    //         ai->timer = t->wander_time;
    //     }
    //
    //     Vector3 dir = Vector3Subtract(ai->target, p->pos);
    //     float len = Vector3Length(dir);
    //     if (len > 0.01f)
    //         dir = Vector3Scale(dir, 1.0f / len);
    //     v->vel = Vector3Scale(dir, t->speed);
    // }
}

void sys_movement(World *w, CommandBuffer *cb, EventQueue *eq, float dt) {
    // (void)cb;
    // (void)eq;
    // for (int i = 0; i < w->velocities.dense_count; i++) {
    //     int id = w->velocities.dense[i];
    //     Position *p = PositionSet_get(&w->positions, id);
    //     Velocity *v = &w->velocities.data[i];
    //     p->pos = Vector3Add(p->pos, Vector3Scale(v->vel, dt));
    // }
}

void sys_collision(World *w, CommandBuffer *cb, EventQueue *eq, float dt) {
    // (void)cb;
    // (void)eq;
    // (void)dt;
    // for (int i = 0; i < w->collisions.dense_count; i++) {
    //     int id = w->collisions.dense[i];
    //     if (!VelocitySet_has(&w->velocities, id))
    //         continue;
    //     Position *p = PositionSet_get(&w->positions, id);
    //     Velocity *v = VelocitySet_get(&w->velocities, id);
    //
    //     const float LIMIT = 10.0f;
    //
    //     if (p->pos.x > LIMIT) {
    //         p->pos.x = LIMIT;
    //         if (v->vel.x > 0)
    //             v->vel.x *= -1.0f;
    //     } else if (p->pos.x < -LIMIT) {
    //         p->pos.x = -LIMIT;
    //         if (v->vel.x < 0)
    //             v->vel.x *= -1.0f;
    //     }
    //
    //     if (p->pos.z > LIMIT) {
    //         p->pos.z = LIMIT;
    //         if (v->vel.z > 0)
    //             v->vel.z *= -1.0f;
    //     } else if (p->pos.z < -LIMIT) {
    //         p->pos.z = -LIMIT;
    //         if (v->vel.z < 0)
    //             v->vel.z *= -1.0f;
    //     }
    // }
}

void sys_ui_input(World *w, CommandBuffer *cb, EventQueue *eq, float dt) {
    // (void)dt;
    //
    // for (int i = 0; i < w->ui_buttons.dense_count; i++) {
    //     UiButton *b = &w->ui_buttons.data[i];
    //     b->clicked = 0;
    //
    //     if (CheckCollisionPointRec(GetMousePosition(), b->rect) &&
    //         IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
    //         b->clicked = 1;
    //
    //         if (strcmp(b->label, "Buy Fish") == 0) {
    //             // event_push(eq, (Event){EVENT_FISH_BOUGHT, 0});
    //             TraceLog(LOG_INFO, "But not implemented");
    //         }
    //
    //         if (strcmp(b->label, "Remove Fish") == 0) {
    //             TraceLog(LOG_INFO, "Remove not implemented");
    //             /* Destroy the first fish we find (first Ai entry). */
    //             // if (w->ais.dense_count > 0) {
    //             //     int fish_id = w->ais.dense[0];
    //             //     Entity e = make_entity((uint32_t)fish_id, w->generations[fish_id]);
    //             //     cmd_destroy_entity(cb, e);
    //             //     event_push(eq, (Event){EVENT_ENTITY_DESTROYED, (uint32_t)fish_id});
    //             // }
    //         }
    //     }
    // }
}

void sys_render(World *w, CommandBuffer *cb, EventQueue *eq, float dt) {
    // (void)cb;
    // (void)eq;
    // (void)dt;
    //
    // /* 3D */
    // BeginMode3D(g_ctx.camera);
    // for (int i = 0; i < w->models.dense_count; i++) {
    //     int id = w->models.dense[i];
    //     Position *p = PositionSet_get(&w->positions, id);
    //     DrawModel(*w->models.data[i].model, p->pos, 1.0f, WHITE);
    // }
    // EndMode3D();

    /* UI labels */
    // for (int i = 0; i < w->ui_labels.dense_count; i++) {
    //     UiLabel *l = &w->ui_labels.data[i];
    //     if (strstr(l->text, "Coins")) {
    //         snprintf(l->text, sizeof(l->text), "Coins: %d", *g_ctx.coins);
    //     }
    //     DrawText(l->text, (int)l->pos.x, (int)l->pos.y, l->font_size, l->color);
    // }

    /* UI buttons */
    // for (int i = 0; i < w->ui_buttons.dense_count; i++) {
    //     UiButton *b = &w->ui_buttons.data[i];
    //     DrawRectangleRec(b->rect, LIGHTGRAY);
    //     DrawText(b->label, (int)b->rect.x + 8, (int)b->rect.y + 8, 20, BLACK);
    // }
}
