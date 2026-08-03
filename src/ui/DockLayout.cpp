#include "ui.h"
#include "imgui_internal.h"

static void OcultarPestana(ImGuiID node_id)
{
    ImGuiDockNode* node = ImGui::DockBuilderGetNode(node_id);
    if (node)
        node->LocalFlags |= ImGuiDockNodeFlags_HiddenTabBar;
}

void SetupDockLayout()
{
    static bool layout_built = false;
    if (layout_built)
        return;
    layout_built = true;

    ImGuiID dockspace_id = ImGui::GetID("Dock Principal");
    ImGui::DockBuilderRemoveNode(dockspace_id);
    ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(dockspace_id, ImGui::GetMainViewport()->WorkSize);

    ImGuiID panelIzquierdo, viewportPrincipal, panelDerecho, barraEstado;

    ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Left, 0.20f, &panelIzquierdo, &viewportPrincipal);
    ImGui::DockBuilderSplitNode(viewportPrincipal, ImGuiDir_Right, 0.30f, &panelDerecho, &viewportPrincipal);
    ImGui::DockBuilderSplitNode(viewportPrincipal, ImGuiDir_Down, 0.08f, &barraEstado, &viewportPrincipal);

    ImGui::DockBuilderDockWindow("Panel Izquierdo", panelIzquierdo);
    ImGui::DockBuilderDockWindow("Viewport Principal", viewportPrincipal);
    ImGui::DockBuilderDockWindow("Panel Derecho", panelDerecho);
    ImGui::DockBuilderDockWindow("Barra de Estado", barraEstado);

    ImGui::DockBuilderFinish(dockspace_id);

    OcultarPestana(panelIzquierdo);
    OcultarPestana(viewportPrincipal);
    OcultarPestana(panelDerecho);
    OcultarPestana(barraEstado);
}
