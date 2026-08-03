# 🗺️ Gema

<div align="center">
  <br>
  <h1>💎 Gema</h1>
  <p><strong>Editor de mapas 2D basados en cuadrículas con generación de código C++ en tiempo real. Dibuja tus niveles visualmente y exporta la matriz lista para usar en tu juego.</strong></p>
  <p>
    <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat&logo=c%2B%2B" alt="C++17">
    <img src="https://img.shields.io/badge/CMake-3.20+-064F8C?style=flat&logo=cmake" alt="CMake 3.20+">
    <img src="https://img.shields.io/badge/Dear%20ImGui-1.92+-e34f26?style=flat" alt="Dear ImGui 1.92+">
    <img src="https://img.shields.io/badge/OpenGL-3.3-5586A4?style=flat&logo=opengl" alt="OpenGL 3.3">
    <img src="https://img.shields.io/badge/GLFW-3.4+-DF1642?style=flat" alt="GLFW 3.4+">
    <img src="https://img.shields.io/badge/vcpkg-manifest-brightgreen?style=flat" alt="vcpkg">
    <img src="https://img.shields.io/badge/Windows-10%2F11-0078D6?style=flat&logo=windows" alt="Windows 10/11">
  </p>
  <br>
</div>

---

## Indice

- [Descripcion](#descripcion)
- [Caracteristicas](#caracteristicas)
- [Atajos de teclado](#atajos-de-teclado)
- [Requisitos del sistema](#requisitos-del-sistema)
- [Estructura del proyecto](#estructura-del-proyecto)
- [Guia de instalacion](#guia-de-instalacion)
  - [1. Instalar vcpkg](#1-instalar-vcpkg)
  - [2. Instalar Visual Studio](#2-instalar-visual-studio)
  - [3. Clonar el repositorio](#3-clonar-el-repositorio)
  - [4. Configurar CMakePresets.json](#4-configurar-cmakepresetsjson)
  - [5. Generar el proyecto](#5-generar-el-proyecto)
  - [6. Compilar y ejecutar](#6-compilar-y-ejecutar)
- [Flujo de trabajo](#flujo-de-trabajo)
- [Personalizacion](#personalizacion)
- [Licencia](#licencia)

---

## Descripcion

**Gema** es una aplicacion de escritorio nativa, rapida y ligera construida en C++ para disenar **mapas 2D basados en cuadriculas** y exportarlos instantaneamente como **matrices de codigo C++** listas para usar.

Disenada especialmente para facilitar el desarrollo de videojuegos (como _rogue-likes_ o _dungeon crawlers_), Gema elimina la necesidad de escribir matrices manualmente: **dibuja tus niveles de forma visual y obtiene el codigo C++ en tiempo real** mientras pintas.

- **Dibujo continuo** manteniendo presionado el clic del raton, sin hacer clic celda por celda.
- **Generacion de codigo en vivo**: la matriz `const int mapa[f][c] = {...}` se construye al instante.
- **Rendimiento nativo**: compilado directamente a codigo maquina, cero dependencias web o motores pesados.
- **Interfaz acoplable** (_docking_) con tema oscuro personalizado.

---

## Caracteristicas

| Caracteristica | Descripcion |
| -------------- | ----------- |
| 🖌️ **Lienzo interactivo** | Pinta obstaculos y paredes de forma continua arrastrando el raton. |
| 🧽 **Goma y relleno** | Borra celdas o rellena regiones completas con un _flood fill_ eficiente. |
| 📐 **Cuadricula dinamica** | Ajusta filas y columnas (1-64) en tiempo real; el lienzo se adapta al instante. |
| ⚡ **Codigo en vivo** | La matriz C++ se regenera y actualiza automaticamente mientras dibujas. |
| 📋 **Exportacion rapida** | Copia el codigo generado al portapapeles con un solo clic. |
| ↩️ **Deshacer / Rehacer** | Historial de hasta 100 estados con acceso rapido por teclado. |
| 🪟 **Interfaz acoplable** | Paneles redimensionables y acoplables gracias al docking de Dear ImGui. |
| 🌑 **Tema oscuro** | Estilo visual propio con acentos azules y tipografia Segoe UI + Consolas. |
| ⌨️ **Atajos de teclado** | Accesos rapidos globales para herramientas y acciones frecuentes. |

---

## Atajos de teclado

| Accion | Atajo |
| ------ | ----- |
| Nuevo mapa | `Ctrl+N` |
| Deshacer | `Ctrl+Z` |
| Rehacer | `Ctrl+Y` |
| Herramienta **Pincel** | `B` |
| Herramienta **Goma** | `E` |
| Herramienta **Relleno** | `F` |
| Salir de la aplicacion | `Alt+F4` |
| Sello de autor (oculto) | `Ctrl+Shift+G` |

---

## Requisitos del sistema

| Herramienta               | Version minima | Descripcion                                       |
| ------------------------- | -------------- | ------------------------------------------------- |
| **Windows**               | 10 / 11        | Sistema operativo soportado                       |
| **Visual Studio**         | 17.0+          | Compilador MSVC y herramientas de CMake           |
| **CMake**                 | 3.20           | Generador del _build system_                      |
| **vcpkg**                 | _ultimo_       | Gestor de dependencias en C++                     |
| **Git**                   | 2.30+          | Control de versiones y clonado del repositorio    |

> **Nota:** La aplicacion usa `WinMain`, el _subsystem_ `WIN32` y fuentes del sistema Windows (`segoeui.ttf`, `consola.ttf`), por lo que actualmente esta pensada para **Windows** con el compilador **MSVC**.

---

## Estructura del proyecto

```
Gema/
├── .gitignore                  # Archivos que Git debe ignorar
├── CMakeLists.txt              # Configuracion del build con CMake
├── CMakePresets.json           # Presets de compilacion (Debug y Release)
├── main.cpp                    # Punto de entrada WinMain con el loop de Dear ImGui
├── vcpkg.json                  # Dependencias gestionadas por vcpkg
├── vcpkg-configuration.json    # Configuracion del registro de vcpkg
├── src/                        # Codigo fuente de la aplicacion
│   ├── app/
│   │   ├── App.cpp / App.hpp   # Estado de la aplicacion, herramientas y undo/redo
│   ├── core/
│   │   ├── GeneradorCodigo.cpp / .hpp  # Genera la matriz C++ a partir del mapa
│   │   ├── Mapa.cpp / .hpp             # Modelo de datos de la cuadricula
│   │   └── WindowConfig.cpp / .hpp     # Creacion de la ventana GLFW
│   └── ui/
│       ├── DockLayout.cpp / .h         # Distribucion inicial de los paneles
│       ├── MenuBar.cpp / .h            # Menu y atajos globales
│       ├── PanelCodigo.cpp / .h        # Vista del codigo generado
│       ├── PanelHerramientas.cpp / .h  # Herramientas y dimensiones del mapa
│       ├── StatusBar.cpp / .h          # Barra de estado inferior
│       ├── Theme.cpp / .h              # Tema oscuro y fuentes
│       ├── Viewport.cpp / .h           # Lienzo de dibujo interactivo
│       └── ui.h                        # Punto de entrada de la capa de interfaz
├── out/                        # Directorio de salida de la compilacion (ignorado)
└── docs/                       # Documentacion interna del equipo (ignorado)
```

### Descripcion de archivos clave

| Archivo                       | Proposito                                                             |
| ----------------------------- | --------------------------------------------------------------------- |
| `main.cpp`                    | Bucle principal: ventana GLFW, contexto ImGui, _dockspace_ y render.  |
| `CMakeLists.txt`              | Declara el proyecto, busca dependencias y enlaza el ejecutable.       |
| `CMakePresets.json`           | Predefine configuracion Debug/Release con MSVC + Ninja y vcpkg.       |
| `src/app/App.cpp`             | Nucleo de logica: herramientas, historial de deshacer/rehacer, codigo sucio. |
| `src/core/Mapa.cpp`           | Modelo de la cuadricula: pintar, rellenar, redimensionar y limpiar.   |
| `src/core/GeneradorCodigo.cpp`| Convierte el mapa en una matriz C++ con formato legible.              |
| `src/ui/Viewport.cpp`         | Lienzo con renderizado de celdas, cuadricula y captura de entrada.    |
| `src/ui/Theme.cpp`            | Paleta oscura personalizada y carga de fuentes Segoe UI / Consolas.   |
| `vcpkg.json`                  | Dependencias (_glfw3_, _opengl_, _imgui_ con sus _features_).         |

---

## Guia de instalacion

### 1. Instalar vcpkg

Abre una **PowerShell** (o _Command Prompt_) y ejecuta:

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat
```

Agrega `C:\vcpkg` a tu `PATH` de usuario (o de sistema) para poder invocar `vcpkg` desde cualquier terminal:

```powershell
[System.Environment]::SetEnvironmentVariable("Path", $env:Path + ";C:\vcpkg", "User")
```

Verifica que quedo instalado correctamente:

```powershell
vcpkg --version
```

> **Importante:** Anota la ruta completa donde clonaste vcpkg (ej. `C:/vcpkg`). La necesitaras en el paso 4.

---

### 2. Instalar Visual Studio

Descarga e instala [Visual Studio Community](https://visualstudio.microsoft.com/vs/community/) (gratuito).

Durante la instalacion asegurate de incluir:

- **Desarrollo de escritorio con C++** (incluye el compilador MSVC, CMake y Ninja).
- **SDK de Windows 10/11**.

Para verificar que CMake y Ninja estan disponibles:

```powershell
cmake --version
ninja --version
```

---

### 3. Clonar el repositorio

```powershell
git clone https://github.com/tu-usuario/Gema.git
cd Gema
```

> Reemplaza la URL por la de tu repositorio real.

---

### 4. Configurar CMakePresets.json

Abre el archivo `CMakePresets.json` y ajusta la ruta de `CMAKE_TOOLCHAIN_FILE` a la ruta donde instalaste vcpkg:

```json
{
  "version": 3,
  "configurePresets": [
    {
      "name": "vcpkg-x64-debug",
      "displayName": "x64 Debug con vcpkg",
      "generator": "Ninja",
      "binaryDir": "${sourceDir}/out/build/${presetName}",
      "architecture": {
        "value": "x64",
        "strategy": "external"
      },
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Debug",
        "CMAKE_C_COMPILER": "cl.exe",
        "CMAKE_CXX_COMPILER": "cl.exe",
        "CMAKE_TOOLCHAIN_FILE": "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
      }
    }
  ]
}
```

> **Importante:** Usa barras normales `/` o dobles barras invertidas `\\` en la ruta. Las barras simples invertidas `\` causaran errores en JSON.

---

### 5. Generar el proyecto

Estando en la raiz del repositorio, ejecuta:

```powershell
cmake --preset vcpkg-x64-debug
```

Este comando hara lo siguiente:

1. **Ejecuta vcpkg en modo manifest** — lee `vcpkg.json` y descarga/compila automaticamente:
   - `glfw3` (ventanas e _input_).
   - `opengl` (_bindings_ de OpenGL).
   - `imgui` con las _features_ `glfw-binding`, `opengl3-binding`, `docking-experimental` y `freetype`.
2. **Genera los archivos Ninja** dentro de `out/build/vcpkg-x64-debug/`.
3. **Descarga las dependencias una sola vez** — en proximas ejecuciones vcpkg reusara lo que ya tiene en su carpeta `packages`.

Si todo sale bien veras un mensaje como:

```
Preset CMake variables:
  CMAKE_BUILD_TYPE:STRING=Debug
  CMAKE_C_COMPILER:FILEPATH=cl.exe
  CMAKE_CXX_COMPILER:FILEPATH=cl.exe
  CMAKE_TOOLCHAIN_FILE:FILEPATH=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
Configuring done (X.Xs)
```

---

### 6. Compilar y ejecutar

Una vez configurado el proyecto, compilalo con:

```powershell
cmake --build out/build/vcpkg-x64-debug
```

Esto invocara **Ninja** (que viene con Visual Studio) para compilar el codigo y enlazar todas las dependencias. El ejecutable se generara en:

```
out/build/vcpkg-x64-debug/Gema.exe
```

Para ejecutarlo directamente desde la terminal:

```powershell
.\out\build\vcpkg-x64-debug\Gema.exe
```

Para una compilacion optimizada en **Release**, repite los pasos 5 y 6 con el preset `vcpkg-x64-release`.

Deberias ver una ventana con esta disposicion:

```
┌──────────────────────────────────────────────┐
│  Archivo   Editar   Herramientas   Ayuda     │
├──────────────┬──────────────────┬────────────┤
│  Panel       │                  │  Panel     │
│  Izquierdo   │   Viewport       │  Derecho   │
│  ──────────  │   Principal      │  ────────  │
│  Pincel  [B] │   ┌───────────┐  │  Código    │
│  Goma    [E] │   │ █ ░ ░ █ ░ │  │  C++       │
│  Relleno [F] │   │ ░ ░ █ ░ ░ │  │  generado  │
│  Filas / Col │   │ ░ █ ░ ░ █ │  │            │
│  Exportar    │   └───────────┘  │  [Copiar]  │
├──────────────┴──────────────────┴────────────┤
│  Filas: 5 · Columnas: 5 · Celdas: 6 · Pincel │
└──────────────────────────────────────────────┘
```

---

## Flujo de trabajo

```
[cmake --preset vcpkg-x64-debug]  ← vcpkg descarga glfw3, opengl, imgui
     │
     v
[cmake --build out/build/...  ]   ← Ninja compila y enlaza
     │
     v
[Gema.exe]                        ← Dibuja el mapa en el lienzo
     │
     v
[Pincel / Goma / Relleno]         ← La matriz C++ se actualiza en vivo
     │
     v
[Exportar codigo / Copiar]        ← Matriz en el portapapeles, lista para tu juego
```

---

## Personalizacion

### Cambiar el tamano inicial de la ventana

En `main.cpp`, linea 43-44:

```cpp
WindowConfig config;
config.width = 1280;
config.height = 800;
```

### Cambiar el tema de colores

El tema oscuro completo se encuentra en `src/ui/Theme.cpp`. Para ajustar el acento azul, modifica las constantes al inicio del archivo:

```cpp
static const ImVec4 ACCENT      = H(79, 156, 249);
static const ImVec4 ACCENT_H    = H(110, 180, 255);
static const ImVec4 ACCENT_DARK = H(60, 105, 170);
```

### Cambiar las fuentes

En `src/ui/Theme.cpp`, linea 25-27:

```cpp
io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeui.ttf", 20.0f); // Fuente UI
g_font_mono = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/consola.ttf", 18.0f); // Fuente del codigo
```

### Ajustar la distribucion de paneles

En `src/ui/DockLayout.cpp` se definen los porcentajes iniciales de cada panel:

```cpp
ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Left,  0.20f, &panelIzquierdo, &viewportPrincipal);
ImGui::DockBuilderSplitNode(viewportPrincipal, ImGuiDir_Right, 0.30f, &panelDerecho, &viewportPrincipal);
ImGui::DockBuilderSplitNode(viewportPrincipal, ImGuiDir_Down,  0.08f, &barraEstado, &viewportPrincipal);
```

### Agregar mas dependencias con vcpkg

Edita `vcpkg.json`:

```json
{
  "dependencies": [
    "glfw3",
    "opengl",
    {
      "name": "imgui",
      "features": ["glfw-binding", "opengl3-binding", "docking-experimental", "freetype"]
    },
    "fmt",
    "spdlog"
  ]
}
```

Luego vuelve a ejecutar `cmake --preset ...` y vcpkg las descargara automaticamente.

---

## Licencia

Este proyecto se distribuye bajo la licencia **MIT**. Consulta el archivo `LICENSE` para mas detalles.

---

<div align="center">
  <sub>Hecho con ❤️ por <strong>Fabrizio Franco</strong> usando <a href="https://github.com/ocornut/imgui">Dear ImGui</a>, <a href="https://www.glfw.org/">GLFW</a> y <a href="https://www.opengl.org/">OpenGL</a>.</sub>
</div>
