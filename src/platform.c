#include <glad/glad.h>

#include "platform.h"
#include "GLFW/glfw3.h"
#include "util/util.h"

static void error_callback(int code, const char *desc)
{
    LOG_ERROR("GLFW error %d: %s\n", code, desc);
}

static void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    Platform *platform = glfwGetWindowUserPointer(window);
    platform->window.fb_width = width;
    platform->window.fb_height = height;
    glViewport(0, 0, width, height);
}

static void key_callback(GLFWwindow *window, int key, int scancode, int action, int mode)
{
    Platform *platform = glfwGetWindowUserPointer(window);
    if (key >= 0 && key <= GLFW_KEY_LAST) {
        platform->input.keys[key] = action;
    }
}

static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    Platform *platform = glfwGetWindowUserPointer(window);
    if (button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST) {
        platform->input.buttons[button] = action;
    }
}

static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    Platform *platform = glfwGetWindowUserPointer(window);

    static bool first_mouse = true;
    if (first_mouse) {
        platform->input.mouse_x = xpos;
        platform->input.mouse_y = ypos;
        platform->input.mouse_dx = 0.0;
        platform->input.mouse_dy = 0.0;
        first_mouse = false;
        return;
    }

    platform->input.mouse_dx = xpos - platform->input.mouse_x;
    platform->input.mouse_dy = ypos - platform->input.mouse_y;
    platform->input.mouse_x = xpos;
    platform->input.mouse_y = ypos;
}

static bool first_mouse = true;

void platform_init(Platform *platform, int width, int height, const char *title)
{
    glfwSetErrorCallback(error_callback);

    if (!glfwInit())
        ERROR_EXIT("Failed to initialize GLFW.\n");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    platform->window.handle = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!platform->window.handle) {
        glfwTerminate();
        ERROR_EXIT("Failed to create GLFW window.\n");
    }

    glfwSetWindowUserPointer(platform->window.handle, platform);
    glfwMakeContextCurrent(platform->window.handle);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        ERROR_EXIT("Failed to initalize GLAD.\n");

    glfwGetFramebufferSize(platform->window.handle, &platform->window.fb_width, &platform->window.fb_height);
    framebuffer_size_callback(platform->window.handle, platform->window.fb_width, platform->window.fb_height);

    platform->window.width = width;
    platform->window.height = height;
    platform->window.title = title;

    platform->input = (Input){0};
    glfwGetCursorPos(platform->window.handle, &platform->input.mouse_x, &platform->input.mouse_y);
    glfwSetInputMode(platform->window.handle, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    platform->time.now = glfwGetTime();
    platform->time.last = platform->time.now;
    platform->time.delta = 0;

    glfwSetFramebufferSizeCallback(platform->window.handle, framebuffer_size_callback);
    glfwSetKeyCallback(platform->window.handle, key_callback);
    glfwSetMouseButtonCallback(platform->window.handle, mouse_button_callback);
    glfwSetCursorPosCallback(platform->window.handle, cursor_position_callback);

    LOG_INFO("Platform initialized. OpenGL: %s / %s", glGetString(GL_VENDOR), glGetString(GL_VERSION));
}

void platform_destroy(Platform *platform)
{
    glfwDestroyWindow(platform->window.handle);
    glfwTerminate();
}

void platform_poll_events(Platform* platform)
{
    glfwPollEvents();

    platform->time.now = glfwGetTime();
    platform->time.delta = platform->time.now - platform->time.last;
    platform->time.last = platform->time.now;

    platform->input.last_mouse_dx = platform->input.mouse_dx;
    platform->input.last_mouse_dy = platform->input.mouse_dy;
}

void platform_swap_buffers(Platform *platform)
{
    glfwSwapBuffers(platform->window.handle);
}

bool platform_should_close(Platform* platform)
{
    return glfwWindowShouldClose(platform->window.handle);
}

bool platform_key_down(Platform* platform, int key)
{
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return platform->input.keys[key] == GLFW_PRESS;
}

bool platform_button_down(Platform* platform, int button)
{
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false;
    return platform->input.buttons[button] == GLFW_PRESS;
}
