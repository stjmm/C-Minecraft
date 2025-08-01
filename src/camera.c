#include <cglm/cglm.h>

#include "camera.h"
#include "cglm/vec3.h"
#include "platform.h"

#define SENSITIVITY 0.1f
#define SPEED 25.0f

void camera_perspective_init(PerspectiveCamera *cam, vec3 position, float fov_deg, float aspect)
{
    glm_vec3_copy(position, cam->position);
    cam->yaw = -90.0f;
    cam->pitch = 0.0f;
    cam->fov = fov_deg;
    cam->aspect = aspect;
    cam->near_clip = 0.1f;
    cam->far_clip = 1000.0f;

    cam->front[0] = 0.0f;
    cam->front[1] = 0.0f;
    cam->front[2] = -1.0f;

    cam->up[0] = 0.0f;
    cam->up[1] = 1.0f;
    cam->up[2] = 0.0f;

    cam->right[0] = 1.0f;
    cam->right[1] = 0.0f;
    cam->right[2] = 0.0f;

    glm_mat4_identity(cam->view);
    glm_perspective(glm_rad(cam->fov), cam->aspect, cam->near_clip, cam->far_clip, cam->projection);
}

static void update_vectors(PerspectiveCamera *cam)
{
    vec3 front;
    front[0] = cosf(glm_rad(cam->yaw)) * cosf(glm_rad(cam->pitch));
    front[1] = sinf(glm_rad(cam->pitch));
    front[2] = sinf(glm_rad(cam->yaw)) * cosf(glm_rad(cam->pitch));
    glm_vec3_normalize_to(front, cam->front);

    glm_vec3_crossn(cam->front, (vec3){0.0f, 1.0f, 0.0f}, cam->right);
    glm_vec3_crossn(cam->right, cam->front, cam->up);
}

void camera_perspective_update(PerspectiveCamera *cam, Platform *platform)
{
    float dt = platform->time.delta;
    float velocity = SPEED * dt;

    if (platform_key_down(platform, GLFW_KEY_W)) {
        glm_vec3_muladds(cam->front, velocity, cam->position);
    }
    if (platform_key_down(platform, GLFW_KEY_S)) {
        vec3 backward;
        glm_vec3_negate_to(cam->front, backward);
        glm_vec3_muladds(backward, velocity, cam->position);
    }
    if (platform_key_down(platform, GLFW_KEY_A)) {
        glm_vec3_muladds(cam->right, -velocity, cam->position);
    }
    if (platform_key_down(platform, GLFW_KEY_D)) {
        glm_vec3_muladds(cam->right, velocity, cam->position);
    }
    if (platform_key_down(platform, GLFW_KEY_SPACE)) {
        cam->position[1] += velocity;
    }
    if (platform_key_down(platform, GLFW_KEY_LEFT_SHIFT)) {
        cam->position[1] -= velocity;
    }

    cam->yaw += platform->input.mouse_dx * SENSITIVITY;
    cam->pitch -= platform->input.mouse_dy * SENSITIVITY;
    if (cam->pitch > 89.0f) cam->pitch = 89.0f;
    if (cam->pitch < -89.0f) cam->pitch = -89.0f;

    update_vectors(cam);

    vec3 center;
    glm_vec3_add(cam->position, cam->front, center);
    glm_lookat(cam->position, center, cam->up, cam->view);

    platform->input.mouse_dx = 0.0;
    platform->input.mouse_dy = 0.0;
}
