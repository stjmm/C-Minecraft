#pragma once

#include <cglm/cglm.h>

#include "platform.h"

typedef struct {
    vec3 position;
    float pitch;
    float yaw;

    vec3 front;
    vec3 up;
    vec3 right;

    float fov;
    float aspect;
    float near_clip;
    float far_clip;

    mat4 view;
    mat4 projection;
} PerspectiveCamera;

void camera_perspective_init(PerspectiveCamera *cam, vec3 position, float fov_deg, float aspect);
void camera_perspective_update(PerspectiveCamera *cam, Platform *platform);
