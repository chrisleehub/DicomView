# DICOM Viewer

A medical DICOM viewer application for viewing, analyzing, and working with DICOM images and studies. Built with C++, Qt, VTK, DCMTK, and GDCM.

## Version

**1.0.0**

## Features

- View 2D and 3D DICOM images
- Volume rendering and MPR (Multi-Planar Reconstruction)
- DICOM network support (query/retrieve, C-STORE, etc.)
- Support for presentation states and structured reporting
- PDF export extension
- Threaded background loading via ThreadWeaver

## Tech Stack

| Component      | Purpose |
|----------------|---------|
| **C++**        | Core application (C++11) |
| **Qt 5**       | GUI, widgets, build (qmake) |
| **VTK 8.1**    | 2D/3D rendering, volume visualization |
| **DCMTK**      | DICOM network, image I/O, presentation state |
| **GDCM**       | DICOM I/O, JPEG/JPEG2000, DICOM dictionary |
| **ThreadWeaver** | Background and threaded tasks |
| **EasyLogging++** | Logging |

Optional: CUDA (Linux), ECM (extra CMake modules).

## Prerequisites

- **Qt 5** (e.g. 5.13 or later), with `qmake` in your `PATH`
- **C++ compiler**: MSVC (Windows, e.g. toolset v143), GCC, or Clang
- **Prebuilt dependencies** under `dependency/`:
  - `dependency/VTK` — VTK 8.1 built with Qt and OpenGL2
  - `dependency/DCMTK`
  - `dependency/GDCM` (gdcm-3.0)
  - `dependency/ThreadWeaver` (KF5)

On Windows you also need: Windows SDK and OpenGL support (e.g. GLEW static).

## Build

1. **Set dependency path** (optional; default is `../../dependency` relative to the project root):

   **Windows (Command Prompt):**
   ```cmd
   set DEPENDS_INSTALL_PREFIX=C:\path\to\dependency
   ```

   **Linux / macOS:**
   ```bash
   export DEPENDS_INSTALL_PREFIX=/path/to/dependency
   ```

2. **Generate and build with qmake:**

   ```bash
   qmake dicomviewer.pro
   ```

   - **Windows (MSVC):** Open the generated `.sln` in Visual Studio, or run `nmake` / `jom` from a developer command prompt.
   - **Linux / macOS:**
     ```bash
     make -j
     ```

3. **Output:** The main executable is written to the configured output directory (e.g. `bin/`). You get `dicomviewer` (or `dicomviewer.exe` on Windows); with the lite build you get `dicomviewer_lite`.

### Optional build configuration

- **Lite version:** Add `CONFIG+=lite_version` when running qmake.
- **CE marking:** Add `CONFIG+=ce_marking` when running qmake.

## Project layout

| Directory       | Description |
|----------------|-------------|
| `src/`         | Application source: main, core, extensions, third-party libraries |
| `src/main/`    | Main application entry and shell |
| `src/core/`    | Core services and shared logic |
| `src/extensions/` | Extensions (2D viewer, 3D viewer, MPR, PDF, etc.) |
| `dependency/`  | Prebuilt VTK, DCMTK, GDCM, ThreadWeaver (not in repo) |
| `resource/`    | Images and other resources |
| `tests/`       | Automated tests |

## License

See the project or repository for license terms.
