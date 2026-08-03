#include "ui.h"
#include "imgui_freetype.h"

static ImVec4 H(int r, int g, int b, float a = 1.0f)
{
    return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a);
}

static const ImVec4 ACCENT      = H(79, 156, 249);
static const ImVec4 ACCENT_H    = H(110, 180, 255);
static const ImVec4 ACCENT_DARK = H(60, 105, 170);

static ImFont* g_font_mono = nullptr;

ImFont* GetMonoFont()
{
    return g_font_mono;
}

void ApplyTheme()
{
    ImGuiIO& io = ImGui::GetIO();

    io.Fonts->Clear();
    if (!io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeui.ttf", 20.0f))
        io.Fonts->AddFontDefault();
    g_font_mono = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/consola.ttf", 18.0f);
    if (!g_font_mono)
        g_font_mono = io.Fonts->AddFontDefault();

    io.Fonts->SetFontLoader(ImGuiFreeType::GetFontLoader());
    io.Fonts->FontLoaderFlags = ImGuiFreeTypeLoaderFlags_LightHinting;

    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding    = 8.0f;
    s.ChildRounding     = 6.0f;
    s.FrameRounding     = 6.0f;
    s.TabRounding       = 6.0f;
    s.PopupRounding     = 6.0f;
    s.ScrollbarRounding = 6.0f;
    s.GrabRounding      = 6.0f;

    s.WindowBorderSize   = 1.0f;
    s.ChildBorderSize    = 1.0f;
    s.FrameBorderSize    = 0.0f;
    s.TabBorderSize      = 0.0f;
    s.PopupBorderSize    = 1.0f;

    s.WindowPadding    = ImVec2(14.0f, 14.0f);
    s.FramePadding     = ImVec2(10.0f, 6.0f);
    s.ItemSpacing      = ImVec2(10.0f, 8.0f);
    s.ItemInnerSpacing = ImVec2(8.0f, 6.0f);
    s.CellPadding      = ImVec2(8.0f, 6.0f);
    s.ScrollbarSize    = 12.0f;
    s.GrabMinSize      = 10.0f;

    s.WindowMinSize       = ImVec2(280.0f, 60.0f);
    s.WindowTitleAlign    = ImVec2(0.5f, 0.5f);
    s.DockingSeparatorSize = 3.0f;

    ImGuiStyle& colors = ImGui::GetStyle();
    ImGui::StyleColorsDark();

    colors.Colors[ImGuiCol_Text]                  = H(232, 232, 236);
    colors.Colors[ImGuiCol_TextDisabled]          = H(140, 140, 152);
    colors.Colors[ImGuiCol_TextLink]              = ACCENT;
    colors.Colors[ImGuiCol_TextSelectedBg]        = H(79, 156, 249, 80);

    colors.Colors[ImGuiCol_WindowBg]              = H(26, 26, 32);
    colors.Colors[ImGuiCol_ChildBg]               = H(32, 32, 41);
    colors.Colors[ImGuiCol_PopupBg]               = H(29, 29, 37);
    colors.Colors[ImGuiCol_Border]                = H(46, 46, 58);
    colors.Colors[ImGuiCol_BorderShadow]          = H(0, 0, 0, 0);

    colors.Colors[ImGuiCol_FrameBg]               = H(42, 42, 53);
    colors.Colors[ImGuiCol_FrameBgHovered]        = H(52, 52, 64);
    colors.Colors[ImGuiCol_FrameBgActive]         = H(62, 62, 76);
    colors.Colors[ImGuiCol_InputTextCursor]       = ACCENT;

    colors.Colors[ImGuiCol_TitleBg]               = H(30, 30, 38);
    colors.Colors[ImGuiCol_TitleBgActive]         = H(38, 38, 48);
    colors.Colors[ImGuiCol_TitleBgCollapsed]      = H(28, 28, 36);
    colors.Colors[ImGuiCol_MenuBarBg]             = H(30, 30, 38);

    colors.Colors[ImGuiCol_ScrollbarBg]           = H(0, 0, 0, 0);
    colors.Colors[ImGuiCol_ScrollbarGrab]         = H(82, 82, 97);
    colors.Colors[ImGuiCol_ScrollbarGrabHovered]  = H(102, 102, 118);
    colors.Colors[ImGuiCol_ScrollbarGrabActive]   = H(120, 120, 136);

    colors.Colors[ImGuiCol_CheckMark]             = ACCENT;
    colors.Colors[ImGuiCol_CheckboxSelectedBg]    = H(42, 42, 53);
    colors.Colors[ImGuiCol_SliderGrab]            = ACCENT;
    colors.Colors[ImGuiCol_SliderGrabActive]      = ACCENT_H;

    colors.Colors[ImGuiCol_Button]                = ACCENT_DARK;
    colors.Colors[ImGuiCol_ButtonHovered]         = H(74, 120, 188);
    colors.Colors[ImGuiCol_ButtonActive]          = H(50, 90, 150);

    colors.Colors[ImGuiCol_Header]                = H(60, 105, 170, 90);
    colors.Colors[ImGuiCol_HeaderHovered]         = H(74, 120, 188, 120);
    colors.Colors[ImGuiCol_HeaderActive]          = H(50, 90, 150, 140);

    colors.Colors[ImGuiCol_Separator]             = H(52, 52, 64);
    colors.Colors[ImGuiCol_SeparatorHovered]      = ACCENT;
    colors.Colors[ImGuiCol_SeparatorActive]       = ACCENT_H;

    colors.Colors[ImGuiCol_ResizeGrip]            = H(60, 60, 74);
    colors.Colors[ImGuiCol_ResizeGripHovered]     = ACCENT;
    colors.Colors[ImGuiCol_ResizeGripActive]      = ACCENT_H;

    colors.Colors[ImGuiCol_Tab]                   = H(32, 32, 41);
    colors.Colors[ImGuiCol_TabHovered]            = H(70, 112, 170);
    colors.Colors[ImGuiCol_TabSelected]           = ACCENT_DARK;
    colors.Colors[ImGuiCol_TabSelectedOverline]   = ACCENT;
    colors.Colors[ImGuiCol_TabDimmed]             = H(26, 26, 33);
    colors.Colors[ImGuiCol_TabDimmedSelected]     = H(44, 70, 110);
    colors.Colors[ImGuiCol_TabDimmedSelectedOverline] = ACCENT;

    colors.Colors[ImGuiCol_PlotLines]             = ACCENT;
    colors.Colors[ImGuiCol_PlotLinesHovered]      = ACCENT_H;
    colors.Colors[ImGuiCol_PlotHistogram]         = ACCENT;
    colors.Colors[ImGuiCol_PlotHistogramHovered]  = ACCENT_H;

    colors.Colors[ImGuiCol_TableHeaderBg]         = H(38, 38, 48);
    colors.Colors[ImGuiCol_TableBorderStrong]     = H(52, 52, 64);
    colors.Colors[ImGuiCol_TableBorderLight]      = H(44, 44, 56);
    colors.Colors[ImGuiCol_TableRowBg]            = H(0, 0, 0, 0);
    colors.Colors[ImGuiCol_TableRowBgAlt]         = H(255, 255, 255, 10);

    colors.Colors[ImGuiCol_DockingPreview]        = H(79, 156, 249, 160);
    colors.Colors[ImGuiCol_DockingEmptyBg]        = H(0, 0, 0, 0);

    colors.Colors[ImGuiCol_NavCursor]             = ACCENT;
    colors.Colors[ImGuiCol_NavHighlight]          = ACCENT;
    colors.Colors[ImGuiCol_ModalWindowDimBg]      = H(0, 0, 0, 128);
    colors.Colors[ImGuiCol_DragDropTarget]        = ACCENT;
    colors.Colors[ImGuiCol_UnsavedMarker]         = ACCENT;
}
