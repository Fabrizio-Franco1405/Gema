#include "ui.h"

void DrawPanelCodigo(App& app)
{
    ImGui::Begin("Panel Derecho");

    const float alto = ImGui::GetContentRegionAvail().y - 60.0f;
    ImGui::BeginChild("codigo", ImVec2(0.0f, alto), ImGuiChildFlags_Borders);
    ImFont* mono = GetMonoFont();
    if (mono)
        ImGui::PushFont(mono);
    ImGui::TextUnformatted(app.Codigo().c_str());
    if (mono)
        ImGui::PopFont();
    ImGui::EndChild();

    if (ImGui::Button("Copiar codigo", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f)))
        ImGui::SetClipboardText(app.Codigo().c_str());

    ImGui::End();
}
