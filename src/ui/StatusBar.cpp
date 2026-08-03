#include "ui.h"

void DrawStatusBar(App& app)
{
    ImGui::Begin("Barra de Estado");

    const Mapa& mapa = app.MapaActual();
    ImGui::Text("Filas: %d", mapa.Filas());
    ImGui::Text("Columnas: %d", mapa.Columnas());
    ImGui::Text("Celdas pintadas: %d", app.CeldasPintadas());

    ImGui::SameLine();
    ImGui::Spacing();
    ImGui::SameLine();

    const char* nombre = "Pincel";
    switch (app.HerramientaActual())
    {
    case Herramienta::Goma:   nombre = "Goma";   break;
    case Herramienta::Relleno: nombre = "Relleno"; break;
    default: break;
    }
    ImGui::Text("Herramienta: %s", nombre);

    ImGui::End();
}
