#include "game/scene.h"
#include <rlgl.h>
#include <string.h>

void scene_init_default(Scene *s) {
    memset(s, 0, sizeof(Scene));

    s->width = 50.0f;
    s->depth = 25.0f;
    s->height = 20.0f;
}

void scene_render(const Scene *s, Assets *assets) {

    rlDisableBackfaceCulling();

    rlBegin(RL_TRIANGLES);

    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);

    rlColor4ub(0, 0, 0, 40);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, 12.5f);

    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);

    rlColor4ub(0, 0, 0, 40);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, 12.5f);
    rlVertex3f(-25.0f, -0.01f, 12.5f);

    rlColor4ub(0, 0, 0, 60);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, 12.5f);
    rlVertex3f(25.0f, 20.0f, 12.5f);

    rlColor4ub(0, 0, 0, 50);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, 20.0f, -12.5f);
    rlVertex3f(-25.0f, -0.01f, -12.5f);
    rlVertex3f(25.0f, -0.01f, -12.5f);

    rlEnd();
    rlEnableBackfaceCulling();
}
