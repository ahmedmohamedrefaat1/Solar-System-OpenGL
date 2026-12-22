# Solar System Exploration 3D

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://isocpp.org/)
[![OpenGL](https://img.shields.io/badge/OpenGL-Fixed%20Pipeline%20%2B%20GLU-green.svg)](https://www.opengl.org/)
[![FreeGLUT](https://img.shields.io/badge/Windowing-FreeGLUT%203.0-orange.svg)](http://freeglut.sourceforge.net/)
[![CMake](https://img.shields.io/badge/Build-CMake%20%7C%20MSVC%20%7C%20GCC-informational.svg)](https://cmake.org/)
[![Tests](https://img.shields.io/badge/Unit%20Tests-30%2F30%20Passing-brightgreen.svg)](tests/test_solar_math.cpp)

An interactive **3D Solar System Simulation and Multi-Planet Exploration Engine** built with **C++20 and OpenGL (FreeGLUT/GLU)**. It features real-time orbital mechanics, all **8 explorable planetary environments**, procedural multi-LOD chunk-streamed terrain, dynamic weather and atmospheric effects, asteroid belts, meteor showers, planetary impact simulation, and a multi-mode camera system.

## 🎥 Project Demo

[![Solar System Exploration 3D](screenshots/02_solar_system_space.png)](https://lnkd.in/p/eHrpV8A8)

**▶️ Watch the full project demonstration on [LinkedIn](https://www.linkedin.com/in/ahmedmohamedrefaat1/)**

**⬇️ [Download Windows Version (v1.0.0)](https://github.com/ahmedmohamedrefaat1/Solar-System-OpenGL/releases/tag/v1.0.0)**

---

## Table of Contents

- [Project Overview](#project-overview)
- [Problem Statement & Objectives](#problem-statement--objectives)
- [Key Features](#key-features)
- [Technology Stack](#technology-stack)
- [System Architecture](#system-architecture)
- [Implementation Highlights & Optimizations](#implementation-highlights--optimizations)
- [Screenshots](#screenshots)
- [Verified Performance Benchmarks](#verified-performance-benchmarks)
- [Project Structure](#project-structure)
- [Installation & Setup](#installation--setup)
- [Usage & Controls](#usage--controls)
- [Testing & Verification](#testing--verification)
- [Limitations & Future Improvements](#limitations--future-improvements)
- [Author & Attribution](#author--attribution)

---

## Project Overview

**Solar System Exploration 3D** combines a real-time heliocentric orbital simulation with first-person surface and atmospheric exploration across all eight planets of the Solar System. Users can move freely through deep space, focus on and inspect planets, explore planetary environments, launch an Earth-bound impact asteroid with crater and explosion effects, trigger meteor showers, and transition between the eight planetary exploration scenes.

## Problem Statement & Objectives

Interactive 3D astronomy and planetary visualization tools often separate orbital mechanics from surface-level exploration, or rely on large third-party game engines to render procedural worlds.

This project demonstrates core **Computer Graphics engineering** using C++ and OpenGL:

1. **Real-Time Orbital Simulation:** Render the Sun, eight orbiting planets, Earth's Moon and satellites, Saturn's rings, an asteroid belt, and dynamic meteor showers.
2. **All-Planet Exploration:** Provide distinct environments for all eight planets, combining chunk-streamed procedural terrain on Mercury, Venus, Earth, and Mars with atmospheric exploration environments on Jupiter, Saturn, Uranus, and Neptune.
3. **Procedural Generation & LOD:** Generate deterministic terrain using Fractional Brownian Motion (FBM), ridge noise, warped FBM, and plateau noise, with multi-level Level of Detail (LOD) and camera-driven chunk streaming.
4. **Reproducible Engineering Delivery:** Include CMake and Visual Studio build configurations, procedural texture assets, automated C++ unit tests, and automated multi-scene rendering verification.

## Key Features

### Solar System Simulation

- Real-time heliocentric planetary orbits with orbital inclination, self-rotation, and configurable time scaling (`+`, `-`, `SPACE`).
- Multi-layer solar corona, Earth's Moon and orbital satellites, and multi-band translucent Saturnian rings.
- **800-body asteroid belt** with varied asteroid shapes and batched OpenGL state rendering.
- **Dynamic meteor shower** (`T`) with glowing particle trails and automatic respawning.
- **Earth impact asteroid simulation** (`I`) featuring sphere-collision detection, radial explosion effects, and persistent surface crater rendering.

### All 8 Planet Exploration Modes

| Key | Environment | Type & Key Visual Systems |
|---|---|---|
| `1` | **Mercury Surface** | Chunk-streamed procedural cratered terrain with multi-LOD display lists |
| `2` | **Venus Terrain** | Warped-FBM volcanic highlands, plateaus, lava formations, and multi-level LOD streaming |
| `3` | **Earth Terrain** | LOD terrain, water plane, atmospheric sky, day/night toggle (`R`), clouds, rain, and thunderstorm effects |
| `4` | **Mars Terrain** | Red-planet desert terrain chunks, scattered rocks, dust-storm clouds, lightning flashes, and dust particles |
| `5` | **Jupiter Storm** | Gas-giant atmospheric flight with banded storm clouds and swirling particles |
| `6` | **Saturn Ring-Sky** | Golden atmospheric environment with a visible planetary ring arc |
| `7` | **Uranus Haze** | Cyan-blue atmospheric haze with drifting ice particles |
| `8` | **Neptune Interior** | Procedural icy terrain, dynamic snowfall, and deep-blue fog |

### Camera & Presentation System

- **Five space camera modes:** Free Orbit, Planet Focus, Inspect, Surface Orbit Explore, and Isolated Planet View (`P`).
- **First-person terrain camera:** Delta-time-independent WASD movement, smoothed mouse look, scroll altitude control, and terrain-height collision clamping.
- **Cinematic auto-tour** (`C`) for automated multi-planet presentation.
- **HUD and overlays:** Start screen, Controls Panel (`F1` / `?`), performance HUD, and `F12` framebuffer screenshot capture.

## Technology Stack

- **Language:** C++20
- **Graphics API:** OpenGL (Fixed-Function Pipeline, Display Lists, Lighting, Fog, Alpha Blending) and GLU
- **Windowing & Input:** FreeGLUT 3.0.0
- **Image Loading:** `stb_image.h`
- **Build Systems:** CMake (Ninja / MinGW / MSVC) and Visual Studio 2022 (`v143`)
- **Testing:** CTest, custom C++ unit tests, and automated OpenGL multi-scene capture (`--capture-demo`)

## System Architecture

```mermaid
flowchart TD
    A["Application Entry (src/main.cpp)"] --> B["FreeGLUT Event Loop & Input Router"]
    B --> C["Simulation Update (idle)"]
    B --> D["Scene Render Dispatcher (display)"]
    C --> C1["Orbital Mechanics & Impact Physics"]
    C --> C2["Camera Controllers (Space / Terrain / Atmospheric)"]
    C --> C3["Chunk Streaming & Particle Systems"]
    D --> D1["Space Scene (Sun, Planets, Belt, Meteors)"]
    D --> D2["Procedural Terrain Scenes (Mercury, Venus, Earth, Mars)"]
    D --> D3["Atmospheric / Interior Scenes (Jupiter, Saturn, Uranus, Neptune)"]
    D --> D4["2D Overlays (HUD, Controls, Start Screen, Fades)"]
    E["Core Math & Noise (src/math_utils.h)"] --> C1
    E --> C3
    E --> F["Procedural Texture Generator (tools/generate_textures.cpp)"]
    F --> G["Texture Assets (assets/textures/*.jpg)"]
    G --> D1
    E --> H["C++ Unit Tests (tests/test_solar_math.cpp)"]
```

For full architectural details, see [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Implementation Highlights & Optimizations

The project documentation reports the following engineering improvements:

1. **Reusable GLU quadrics:** Replaced repeated per-frame quadric creation and deletion with shared quadrics initialized once and released during cleanup.
2. **Batched asteroid rendering state:** Moved invariant material, texture-binding, and color operations outside the asteroid render loop to reduce redundant OpenGL state changes.
3. **Mipmapped texture pipeline:** Added mipmap generation and a procedural texture generator for the project's texture assets.
4. **Picking and resource-safety fixes:** Improved planet-hover depth validation, added window-close resource cleanup, replaced unsafe `sprintf` calls with bounded `snprintf`, and addressed compiler warnings.
5. **HUD layout improvements:** Adjusted overlapping status indicators and atmospheric HUD panels to improve readability.

## Screenshots

See the [`screenshots/`](screenshots/) directory for captured project scenes and visual evidence. The benchmark data is available in [`screenshots/benchmark.json`](screenshots/benchmark.json).

## Verified Performance Benchmarks

The following figures are reported by the project's benchmark run. The capture used 25 benchmark frames per scene after 8 warm-up frames at `1280×720`, through `build/SolarSystem.exe --capture-demo screenshots`.

| Scene | Avg Frame Time (ms) | Min Frame Time (ms) | Avg FPS |
|---|---:|---:|---:|
| Start Screen | 4.63 | 3.25 | 215.8 |
| Solar System Space | 24.11 | 17.68 | 41.5 |
| Mercury Surface | 13.95 | 11.15 | 71.7 |
| Venus Terrain | 17.20 | 13.08 | 58.2 |
| Earth Terrain | 59.70 | 44.00 | 16.8 |
| Mars Terrain (steady state) | — | 17.21 | ~58 |
| Jupiter Storm | 16.95 | 14.75 | 59.0 |
| Saturn Ring-Sky | 16.50 | 14.49 | 60.6 |
| Uranus Haze | 15.62 | 13.71 | 64.0 |
| Neptune Interior | 21.86 | 19.63 | 45.7 |

> **Benchmark note:** The automated Mars capture experienced a frame stall while streaming 289 chunks (`MT_VIEW_CHUNKS = 8`) in the sandboxed Windows environment. The reported steady-state frame time was `17.21 ms` (~58 FPS). Earth Terrain averaged `16.8 FPS` in this benchmark. See [reports/PERFORMANCE_REPORT.md](reports/PERFORMANCE_REPORT.md) for the reported analysis and optimization roadmap.

## Project Structure

```text
Solar-System-OpenGL/
├── CMakeLists.txt
├── SolarSystem.vcxproj
├── SolarSystem.vcxproj.filters
├── packages.config
├── .gitignore
├── README.md
├── src/
│   ├── main.cpp
│   └── math_utils.h
├── third_party/
│   └── stb/
│       └── stb_image.h
├── tools/
│   └── generate_textures.cpp
├── tests/
│   └── test_solar_math.cpp
├── assets/
│   └── textures/
├── screenshots/
├── docs/
│   ├── ARCHITECTURE.md
│   ├── GITHUB_PUBLICATION_PACKAGE.md
│   ├── LINKEDIN_PUBLICATION_PACKAGE.md
│   └── INTERVIEW_READINESS.md
└── reports/
    ├── PROJECT_AUDIT.md
    ├── IMPLEMENTATION_REPORT.md
    ├── TESTING_REPORT.md
    ├── SECURITY_REVIEW.md
    ├── PERFORMANCE_REPORT.md
    └── FINAL_DELIVERY_REPORT.md
```

## Installation & Setup

### Prerequisites

- **OS:** Windows 10 / 11 (x64)
- **Compiler:** GCC (MSYS2 UCRT64) or Visual Studio 2022 (`v143`, C++20)
- **Build Tool:** CMake 3.16+ (with Ninja or Visual Studio generator)
- **Dependency:** FreeGLUT 3.0.0 (via NuGet or system installation)

### Option 1: Build with CMake

1. Clone the repository:

   ```bash
   git clone https://github.com/ahmedmohamedrefaat1/Solar-System-OpenGL.git
   cd Solar-System-OpenGL
   ```

2. Restore FreeGLUT if it is not installed system-wide:

   ```powershell
   New-Item -ItemType Directory -Force -Path "packages\freeglut.3.0.0.v140.1.0.2" | Out-Null
   Invoke-WebRequest -Uri "https://www.nuget.org/api/v2/package/freeglut.3.0.0.v140/1.0.2" -OutFile "packages\freeglut.zip"
   Expand-Archive -Path "packages\freeglut.zip" -DestinationPath "packages\freeglut.3.0.0.v140.1.0.2" -Force
   Remove-Item "packages\freeglut.zip" -Force
   ```

3. Configure, build, and run the unit tests:

   ```bash
   cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ctest --test-dir build --output-on-failure
   ```

4. Run the application:

   ```bash
   ./build/SolarSystem.exe
   ```

### Option 2: Build with Visual Studio 2022

1. Restore the FreeGLUT NuGet package into `packages/freeglut.3.0.0.v140.1.0.2`.
2. Open `SolarSystem.vcxproj` in Visual Studio 2022.
3. Select `Release | x64`, build with `Ctrl+Shift+B`, and run with `F5`.

## Download & Play

1. Open the [v1.0.0 Windows release](https://github.com/ahmedmohamedrefaat1/Solar-System-OpenGL/releases/tag/v1.0.0).
2. Download `Solar-System-Windows-x64.zip` from the release assets.
3. Extract the ZIP archive.
4. Run `$olar$ystem.exe`.
5. Press **ENTER** or **SPACE** to start exploring.

> **Compatibility:** The release is described as a Windows x64 Debug build tested on the developer's machine. Compatibility with a clean Windows installation has not been verified in the supplied project notes.

## Usage & Controls

| Key / Input | Action |
|---|---|
| `ENTER` / `SPACE` | Dismiss start screen / pause or resume orbital simulation |
| `1` – `8` | Enter planet exploration mode (Mercury through Neptune) |
| `W A S D` | Move / fly inside planetary exploration scenes |
| `Mouse Drag` / `Mouse Look` | Orbit camera in space / look around on planetary surfaces |
| `Mouse Wheel` | Zoom in space / adjust altitude on planetary surfaces |
| `Double-Click Planet` | Cycle Focus → Surface Explore → Inspect camera modes |
| `P` | Enter isolated Planet View for hovered/focused planet |
| `C` | Start / stop Cinematic Auto-Tour |
| `T` | Toggle Meteor Shower |
| `I` | Launch Earth Impact Asteroid |
| `O` / `L` / `H` | Toggle orbit lines / planet labels / HUD |
| `+` / `-` | Increase / decrease simulation speed |
| `Earth Mode: 1 / 2 / 3 / R` | Toggle clouds / rain / thunderstorm / night mode |
| `F` | Toggle fullscreen |
| `F1` / `?` | Toggle Controls Panel |
| `F12` | Capture screenshot |
| `ESC` | Return to Space / step back camera mode / exit |

### Automated Verification & Benchmark CLI

Run the automated scene capture and write frame-time metrics to the benchmark output:

```bash
./build/SolarSystem.exe --capture-demo screenshots
```

## Testing & Verification

- **Unit Tests:** The project report records 30 automated C++ assertions covering math utilities, collision detection, vector operations, chunk-key hashing, and procedural-noise behavior, with **30/30 passing via CTest**.
- **Automated Scene Verification:** The project report records automated capture across the scenes, successful texture loading, and clean resource cleanup.

See [reports/TESTING_REPORT.md](reports/TESTING_REPORT.md) for the detailed test report.

## Limitations & Future Improvements

- **Legacy Fixed-Function OpenGL:** The engine uses compatibility-profile APIs such as `glBegin` / `glEnd`, Display Lists, and GLU quadrics. Migrating to **OpenGL 3.3+ Core Profile** with VAOs/VBOs, instanced asteroid rendering, and modern GLSL shaders is a major future improvement.
- **Monolithic Rendering File:** Core math/noise utilities are separated, but splitting `src/main.cpp` into modules such as `Camera`, `Renderer`, `TerrainEngine`, and `PlanetScenes` would improve maintainability.
- **Terrain Streaming Performance:** The benchmark report identifies Earth and Mars terrain streaming as optimization opportunities. Background chunk generation and a reduced visible-chunk budget could help reduce stalls and improve frame rates.



## Author & Contact

**Ahmed Mohamed Refaat** ·
[LinkedIn](https://www.linkedin.com/in/ahmedmohamedrefaat1/) ·
[GitHub](https://github.com/ahmedmohamedrefaat1)


### Third-Party Libraries

- **FreeGLUT 3.0.0** — X-Consortium / MIT-style license (as identified in the project documentation).
- **stb_image.h** — by Sean Barrett (Public Domain / MIT; see the library's included license/terms).
