#include <windows.h>

#include "core/WindowConfig.hpp"
#include "app/App.hpp"
#include "ui/ui.h"
#include "ui/Theme.h"
#include "ui/DockLayout.h"
#include "ui/MenuBar.h"
#include "ui/PanelHerramientas.h"
#include "ui/Viewport.h"
#include "ui/PanelCodigo.h"
#include "ui/StatusBar.h"

#include "imgui.h"
#include <GLFW/glfw3.h>
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

static App g_app;
static GLFWwindow* g_window = nullptr;

static void RenderizarVentana()
{
    DrawMenuBar(g_app);
    DrawPanelHerramientas(g_app);
    DrawViewport(g_app);
    DrawPanelCodigo(g_app);
    DrawStatusBar(g_app);
}

static void CerrarVentana()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    DestroyAppWindow(g_window);
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    WindowConfig config;
    config.width = 1280;
    config.height = 800;
    g_window = CreateAppWindow(config);
    if (!g_window)
        return 1;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.IniFilename = "gema.ini";

    ImGui_ImplGlfw_InitForOpenGL(g_window, true);
    ImGui_ImplOpenGL3_Init("#version 130");
    ApplyTheme();

    while (!glfwWindowShouldClose(g_window))
    {
        glfwPollEvents();
        if (g_app.SolicitaSalir())
            glfwSetWindowShouldClose(g_window, true);

        if (glfwGetWindowAttrib(g_window, GLFW_ICONIFIED) != 0)
        {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowViewport(viewport->ID);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGuiWindowFlags host_flags = ImGuiWindowFlags_NoDocking;
        host_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
        host_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
        ImGui::Begin("Ventana Principal", nullptr, host_flags);
        ImGui::PopStyleVar(3);

        ImGuiID dockspace_id = ImGui::GetID("Dock Principal");
        ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f));
        SetupDockLayout();

        RenderizarVentana();

        ImGui::End();

        ImGui::Render();
        int w, h;
        glfwGetFramebufferSize(g_window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.10f, 0.10f, 0.12f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(g_window);
    }

    CerrarVentana();
    return 0;
}
