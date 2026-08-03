#pragma once

#include "imgui.h"
#include "app/App.hpp"

void ApplyTheme();
ImFont* GetMonoFont();
void SetupDockLayout();
void DrawMenuBar(App& app);
void DrawPanelHerramientas(App& app);
void DrawViewport(App& app);
void DrawPanelCodigo(App& app);
void DrawStatusBar(App& app);
