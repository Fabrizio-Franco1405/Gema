#include "WindowConfig.hpp"

#include <GLFW/glfw3.h>
#include <stdio.h>

static void ErrorCallback(int error, const char* description)
{
    fprintf(stderr, "GLFW error %d: %s\n", error, description);
}

GLFWwindow* CreateAppWindow(const WindowConfig& config)
{
    glfwSetErrorCallback(ErrorCallback);
    if (!glfwInit())
        return nullptr;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    int x = (mode->width - config.width) / 2;
    int y = (mode->height - config.height) / 3;

    GLFWwindow* window = glfwCreateWindow(config.width, config.height, config.title, nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return nullptr;
    }
    glfwSetWindowPos(window, x, y);
    glfwSetWindowSizeLimits(window, config.minWidth, config.minHeight, GLFW_DONT_CARE, GLFW_DONT_CARE);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    return window;
}

void DestroyAppWindow(GLFWwindow* window)
{
    glfwDestroyWindow(window);
    glfwTerminate();
}
