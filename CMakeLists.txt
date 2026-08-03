cmake_minimum_required(VERSION 3.20)
project(Gema LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(freetype CONFIG REQUIRED)

add_executable(Gema WIN32
    main.cpp
    src/core/WindowConfig.cpp
    src/core/Mapa.cpp
    src/core/GeneradorCodigo.cpp
    src/app/App.cpp
    src/ui/Theme.cpp
    src/ui/DockLayout.cpp
    src/ui/MenuBar.cpp
    src/ui/PanelHerramientas.cpp
    src/ui/Viewport.cpp
    src/ui/PanelCodigo.cpp
    src/ui/StatusBar.cpp
)

target_include_directories(Gema PRIVATE src)

target_link_libraries(Gema PRIVATE
    glfw
    OpenGL::GL
    imgui::imgui
    freetype
)
