#include "ui.h"

#include <algorithm>

static const ImU32 COLOR_FONDO    = IM_COL32(26, 26, 32, 255);
static const ImU32 COLOR_CELDA    = IM_COL32(79, 156, 249, 255);
static const ImU32 COLOR_CUADRICULA = IM_COL32(255, 255, 255, 20);
static const ImU32 COLOR_BORDE    = IM_COL32(255, 255, 255, 60);

void DrawViewport(App& app)
{
    ImGui::Begin("Viewport Principal");

    const ImVec2 tam = ImGui::GetContentRegionAvail();
    const ImVec2 lienzo = ImVec2(tam.x - 20.0f, tam.y - 20.0f);
    const Mapa& mapa = app.MapaActual();
    const int filas = mapa.Filas();
    const int columnas = mapa.Columnas();
    const float celda = std::min(lienzo.x / static_cast<float>(columnas), lienzo.y / static_cast<float>(filas));
    const ImVec2 tamTotal = ImVec2(celda * columnas, celda * filas);

    const ImVec2 cursor = ImGui::GetCursorPos();
    ImGui::SetCursorPos(ImVec2(cursor.x + 10.0f, cursor.y + 10.0f));
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    if (ImGui::InvisibleButton("lienzo", tamTotal))
        ImGui::SetWindowFocus();
    const bool activo = ImGui::IsItemActive();

    const bool clic = activo && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
    const bool arrastre = activo && ImGui::IsMouseDown(ImGuiMouseButton_Left) && !clic;
    const bool relleno = app.HerramientaActual() == Herramienta::Relleno;
    const bool aplicar = clic || (arrastre && !relleno);

    if (aplicar)
    {
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const int f = static_cast<int>((mouse.y - pos.y) / celda);
        const int c = static_cast<int>((mouse.x - pos.x) / celda);
        if (f >= 0 && f < filas && c >= 0 && c < columnas)
            app.AplicarHerramienta(f, c);
    }

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(pos, ImVec2(pos.x + tamTotal.x, pos.y + tamTotal.y), COLOR_FONDO);

    for (int f = 0; f < filas; ++f)
        for (int c = 0; c < columnas; ++c)
            if (mapa.Celda(f, c) == 1)
            {
                const ImVec2 p0 = ImVec2(pos.x + c * celda, pos.y + f * celda);
                dl->AddRectFilled(p0, ImVec2(p0.x + celda, p0.y + celda), COLOR_CELDA);
            }

    for (int f = 0; f <= filas; ++f)
        dl->AddLine(ImVec2(pos.x, pos.y + f * celda), ImVec2(pos.x + tamTotal.x, pos.y + f * celda), COLOR_CUADRICULA);
    for (int c = 0; c <= columnas; ++c)
        dl->AddLine(ImVec2(pos.x + c * celda, pos.y), ImVec2(pos.x + c * celda, pos.y + tamTotal.y), COLOR_CUADRICULA);

    dl->AddRect(pos, ImVec2(pos.x + tamTotal.x, pos.y + tamTotal.y), COLOR_BORDE);

    ImGui::End();
}
