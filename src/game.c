#include <glad/glad.h>

#include "game.h"
#include "assets.h"
#include "camera.h"
#include "world.h"

World world;

static void update_camera_uniforms(PerspectiveCamera *cam);

void game_init(Game *game, Platform *platform)
{
    game->platform = platform;

    assets_init();

    camera_perspective_init(&game->perspective_cam, (vec3){0.0f, 80.0f, 0.0f}, 70.0f, (float)platform->window.width / platform->window.height);

    world_init(&world);
    world_generate_chunks(&world, (ivec2){0, 0}, 10);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
}

void game_update(Game *game)
{
    camera_perspective_update(&game->perspective_cam, game->platform);
    update_camera_uniforms(&game->perspective_cam);

    if (platform_key_down(game->platform, GLFW_KEY_ESCAPE)) {
        glfwSetWindowShouldClose(game->platform->window.handle, GLFW_TRUE);
    }
    if (platform_key_down(game->platform, GLFW_KEY_F3)) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
}

void game_render(Game *game)
{
    glClearColor(0.67f, 0.84f, 0.90f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    world_render(&world);
}

static void update_camera_uniforms(PerspectiveCamera *cam)
{
    Shader *shader = assets_get_shader(SHADER_CHUNK);
    shader_use(shader);

    mat4 view;
    mat4 proj;
    glm_mat4_copy(cam->view, view);
    glm_mat4_copy(cam->projection, proj);

    shader_set_mat4(shader, "u_view", view);
    shader_set_mat4(shader, "u_proj", proj);
}

