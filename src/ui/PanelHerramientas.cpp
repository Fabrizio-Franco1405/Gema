#include "ui.h"

#include <algorithm>

static void BotonHerramienta(App& app, Herramienta herramienta, const char* etiqueta, const char* tecla)
{
    const bool activa = app.HerramientaActual() == herramienta;
    if (activa)
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    if (ImGui::Button(etiqueta, ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
        app.EstablecerHerramienta(herramienta);
    if (activa)
        ImGui::PopStyleColor();
    if (tecla)
        ImGui::TextDisabled("%s", tecla);
}

void DrawPanelHerramientas(App& app)
{
    ImGui::Begin("Panel Izquierdo");

    ImGui::Text("Herramientas");
    BotonHerramienta(app, Herramienta::Pincel, "Pincel", "[B]");
    BotonHerramienta(app, Herramienta::Goma, "Goma", "[E]");
    BotonHerramienta(app, Herramienta::Relleno, "Relleno", "[F]");

    ImGui::Separator();

    int filas = app.MapaActual().Filas();
    int columnas = app.MapaActual().Columnas();
    bool cambiar = false;
    cambiar |= ImGui::SliderInt("Filas", &filas, 1, 64);
    cambiar |= ImGui::SliderInt("Columnas", &columnas, 1, 64);
    if (cambiar)
        app.Redimensionar(filas, columnas);

    ImGui::Separator();

    if (ImGui::Button("Nuevo mapa", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
        app.Nuevo();
    if (ImGui::Button("Limpiar", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
        app.Limpiar();

    ImGui::Separator();

    if (ImGui::Button("Exportar codigo", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
        ImGui::SetClipboardText(app.Codigo().c_str());

    ImGui::Separator();

    ImGui::Text("Deshacer: Ctrl+Z");
    ImGui::Text("Rehacer: Ctrl+Y");

    ImGui::End();
}
