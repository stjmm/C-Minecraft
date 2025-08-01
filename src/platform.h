#pragma once

#include <stdbool.h>

#include <GLFW/glfw3.h>

typedef struct {
    GLFWwindow *handle;
    int width, height;
    int fb_width, fb_height;
    const char *title;
} Window;

typedef struct {
    int keys[GLFW_KEY_LAST + 1];
    int buttons[GLFW_MOUSE_BUTTON_LAST + 1];
    double mouse_x, mouse_y;
    double mouse_dx, mouse_dy;
    double last_mouse_dx, last_mouse_dy;
} Input;

typedef struct {
    double now;
    double delta;
    double last;
} Time;

typedef struct {
    Window window;
    Input input;
    Time time;
} Platform;

void platform_init(Platform *platform, int width, int height, const char *title);
void platform_destroy(Platform *platform);

void platform_poll_events(Platform *platform);
void platform_swap_buffers(Platform *platform);

bool platform_should_close(Platform *platform);
bool platform_key_down(Platform *platform, int key);
bool platform_button_down(Platform *platform, int button);
