#pragma once

struct GLFWwindow;

struct WindowConfig
{
    int width = 1280;
    int height = 800;
    int minWidth = 1024;
    int minHeight = 680;
    const char* title = "Gema";
};

GLFWwindow* CreateAppWindow(const WindowConfig& config);
void DestroyAppWindow(GLFWwindow* window);
