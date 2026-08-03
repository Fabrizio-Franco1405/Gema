#include "ui.h"

void DrawMenuBar(App& app)
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("Archivo"))
        {
            if (ImGui::MenuItem("Nuevo", "Ctrl+N"))
                app.Nuevo();
            ImGui::Separator();
            if (ImGui::MenuItem("Salir", "Alt+F4"))
                app.SolicitarSalir();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Editar"))
        {
            if (ImGui::MenuItem("Deshacer", "Ctrl+Z", false, app.PuedeDeshacer()))
                app.Deshacer();
            if (ImGui::MenuItem("Rehacer", "Ctrl+Y", false, app.PuedeRehacer()))
                app.Rehacer();
            ImGui::Separator();
            if (ImGui::MenuItem("Limpiar mapa"))
                app.Limpiar();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Herramientas"))
        {
            if (ImGui::MenuItem("Pincel", "B", app.HerramientaActual() == Herramienta::Pincel))
                app.EstablecerHerramienta(Herramienta::Pincel);
            if (ImGui::MenuItem("Goma", "E", app.HerramientaActual() == Herramienta::Goma))
                app.EstablecerHerramienta(Herramienta::Goma);
            if (ImGui::MenuItem("Relleno", "F", app.HerramientaActual() == Herramienta::Relleno))
                app.EstablecerHerramienta(Herramienta::Relleno);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Ayuda"))
        {
            if (ImGui::MenuItem("Acerca de"))
                ImGui::OpenPopup("Acerca de Gema");
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    if (ImGui::BeginPopupModal("Acerca de Gema", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Gema v0.1.0");
        ImGui::Text("Editor de mapas 2D con generacion de codigo");
        ImGui::Separator();
        ImGui::Text("Autor: Fabrizio Franco");
        ImGui::Text("Todos los derechos reservados.");
        ImGui::Text("Repositorio: disponible proximamente");
        ImGui::Dummy(ImVec2(0.0f, 8.0f));
        if (ImGui::Button("Cerrar", ImVec2(120.0f, 0.0f)))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }

    if (ImGui::BeginPopupModal("Sello de autor", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
        ImGui::Text("Gema");
        ImGui::Separator();
        ImGui::Text("Creado por Fabrizio Franco");
        ImGui::Text("Este sello confirma la autoria de la aplicacion.");
        ImGui::Dummy(ImVec2(0.0f, 8.0f));
        if (ImGui::Button("Cerrar", ImVec2(120.0f, 0.0f)))
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }

    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_N, ImGuiInputFlags_RouteGlobal))
        app.Nuevo();
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_Z, ImGuiInputFlags_RouteGlobal))
        app.Deshacer();
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_Y, ImGuiInputFlags_RouteGlobal))
        app.Rehacer();
    if (ImGui::Shortcut(ImGuiKey_B, ImGuiInputFlags_RouteGlobal))
        app.EstablecerHerramienta(Herramienta::Pincel);
    if (ImGui::Shortcut(ImGuiKey_E, ImGuiInputFlags_RouteGlobal))
        app.EstablecerHerramienta(Herramienta::Goma);
    if (ImGui::Shortcut(ImGuiKey_F, ImGuiInputFlags_RouteGlobal))
        app.EstablecerHerramienta(Herramienta::Relleno);
    if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_G, ImGuiInputFlags_RouteGlobal))
        ImGui::OpenPopup("Sello de autor");
}
