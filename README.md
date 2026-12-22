# Solar System Exploration 3D

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://isocpp.org/)
[![OpenGL](https://img.shields.io/badge/OpenGL-Fixed%20Pipeline%20%2B%20GLU-green.svg)](https://www.opengl.org/)
[![FreeGLUT](https://img.shields.io/badge/Windowing-FreeGLUT%203.0-orange.svg)](http://freeglut.sourceforge.net/)
[![CMake](https://img.shields.io/badge/Build-CMake%20%7C%20MSVC%20%7C%20GCC-informational.svg)](https://cmake.org/)
[![Tests](https://img.shields.io/badge/Unit%20Tests-30%2F30%20Passing-brightgreen.svg)](tests/test_solar_math.cpp)

An interactive **3D Solar System Simulation and Multi-Planet Exploration Engine** built in **C++20 and OpenGL (FreeGLUT/GLU)** featuring real-time orbital mechanics, all **8 explorable planetary environments**, procedural multi-LOD chunk-streamed terrain, dynamic weather and atmospheric shaders/effects, asteroid belts, meteor showers, planetary impact simulation, and a multi-mode camera system.

![Solar System Space Overview](screenshots/02_solar_system_space.png)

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

**Solar System Exploration 3D** combines a real-time heliocentric orbital simulation with first-person surface and atmospheric exploration across all eight planets of the Solar System. Users can orbit freely in deep space, double-click planets to focus, inspect, or orbit at surface altitude, launch an Earth-bound impact asteroid with dynamic crater formation and explosion particles, trigger meteor showers, or transition smoothly into any of the eight planetary exploration scenes.

---

## Problem Statement & Objectives

Interactive 3D astronomy and planetary visualization tools often separate orbital mechanics from surface-level exploration, or require heavy third-party game engines to render procedural worlds.

This project was built to demonstrate core **Computer Graphics engineering** from first principles using C++ and OpenGL:

1. **Real-Time Orbital Simulation**: Render the Sun, 8 inclined orbiting planets, Earth's Moon and satellites, Saturn's multi-band rings, an 800-body asteroid belt, and dynamic meteor showers at interactive frame rates.
2. **All-Planet Exploration**: Provide distinct, playable 3D environments for all 8 planets—combining chunk-streamed procedural terrain (Mercury, Venus, Earth, Mars) with volumetric/atmospheric flight environments (Jupiter, Saturn, Uranus, Neptune).
3. **Procedural Generation & LOD**: Generate deterministic terrain using Fractional Brownian Motion (FBM), ridge noise, warped FBM, and plateau noise with multi-level Level of Detail (LOD) display lists and camera-driven chunk streaming.
4. **Reproducible Engineering Delivery**: Package the project with portable CMake and Visual Studio builds, self-contained procedural texture assets, automated C++ unit tests, and automated multi-scene rendering verification.

---

## Key Features

### Solar System Simulation (Space Scene)
- Real-time heliocentric planetary orbits with orbital inclination, self-rotation, and configurable time scaling (`+` / `-` / `SPACE`).
- Multi-layer emissive solar corona, Earth's Moon and orbital satellites, and multi-band translucent Saturnian rings.
- **800-body Asteroid Belt** with varied asteroid shapes and batched OpenGL state rendering.
- **Dynamic Meteor Shower** (`T`) with 20-point glowing particle trails and automatic respawning.
- **Earth Impact Asteroid Simulation** (`I`) featuring sphere-collision detection, radial explosion effects, and persistent surface crater rendering.

### All 8 Planet Exploration Modes
| Key | Environment | Type & Key Visual Systems |
|---|---|---|
| `1` | **Mercury Surface** | Chunk-streamed procedural cratered terrain with multi-LOD display lists |
| `2` | **Venus Terrain** | Warped-FBM volcanic highlands, plateaus, lava formations, 4-level LOD streaming |
| `3` | **Earth Terrain** | 3-level LOD terrain, water plane, atmospheric sky, day/night toggle (`R`), toggleable clouds (`1`), rain (`2`), and thunderstorm lightning (`3`) |
| `4` | **Mars Terrain** | Red-planet desert terrain chunks, scattered rocks, volumetric dust-storm clouds, lightning flashes, dust particles |
| `5` | **Jupiter Storm** | Deep gas-giant atmospheric flight with banded storm clouds and swirling particles |
| `6` | **Saturn Ring-Sky** | Pale golden cloud-river atmosphere with a visible planetary ring arc across the sky |
| `7` | **Uranus Haze** | Cyan-blue ice-giant atmospheric haze with drifting ice motes |
| `8` | **Neptune Interior** | Procedural icy terrain with dynamic snowfall (`1,200` snowflakes) and deep-blue fog |

### Multi-Mode Camera & Presentation System
- **5 Space Camera Modes**: Free Orbit, Planet Focus, Inspect, Surface Orbit Explore, and Isolated Planet View (`P`).
- **Smooth First-Person Terrain Camera**: Delta-time-independent WASD flight/movement, smoothed mouse look, scroll altitude control, and terrain height collision clamping.
- **Cinematic Auto-Tour** (`C`): Automated multi-planet presentation mode.
- **HUD & Interactive Overlays**: Start screen, toggleable Controls Panel (`F1` / `?`), real-time Performance HUD (FPS, active scene, loaded chunks, meteor count, time speed), and `F12` framebuffer screenshot capture.

---

## Technology Stack

- **Language**: C++20
- **Graphics API**: OpenGL (Fixed-Function Pipeline, Display Lists, Lighting, Fog, Alpha Blending) + GLU (Quadrics, Mipmaps, Projection/Picking)
- **Windowing & Input**: FreeGLUT 3.0.0
- **Image Loading**: `stb_image.h` (single-header image loader)
- **Build Systems**: CMake (Ninja / MinGW / MSVC) & Visual Studio 2022 (`v143`)
- **Testing**: CTest + Custom C++ Unit Test Suite (`tests/test_solar_math.cpp`) + Automated OpenGL Multi-Scene Harness (`--capture-demo`)

---

## System Architecture

```mermaid
flowchart TD
    A["Application Entry (src/main.cpp)"] --> B["FreeGLUT Event Loop & Input Router"]
    B --> C["Simulation Update (idle)"]
    B --> D["Scene Render Dispatcher (display)"]
    C --> C1["Orbital Mechanics & Impact Physics"]
    C --> C2["Camera Controllers (Space / Terrain / Atmospheric)"]
    C --> C3["Chunk Streaming & Particle Systems"]
    D --> D1["Space Scene (Skybox, Sun, Planets, Belt, Meteors)"]
    D --> D2["Procedural Terrain Scenes (Mercury, Venus, Earth, Mars)"]
    D --> D3["Atmospheric / Interior Scenes (Jupiter, Saturn, Uranus, Neptune)"]
    D --> D4["2D Orthographic Overlays (HUD, Controls, Start Screen, Fades)"]
    E["Core Math & Noise (src/math_utils.h)"] --> C1
    E --> C3
    E --> F["Procedural Texture Generator (tools/generate_textures.cpp)"]
    F --> G["Texture Assets (assets/textures/*.jpg)"]
    G --> D1
    E --> H["C++ Unit Tests (tests/test_solar_math.cpp)"]
```

For full architectural details, see [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

---

## Implementation Highlights & Optimizations

During engineering hardening and optimization, the following improvements were implemented and verified:

1. **Zero Per-Frame Quadric Allocations**: Replaced 10–12 per-frame `gluNewQuadric()` / `gluDeleteQuadric()` heap allocations across Sun, planets, asteroid belt, impact asteroid, selected planet view, and Mars atmosphere with reusable shared quadrics initialized once and freed on exit.
2. **Batched Asteroid Belt State**: Hoisted invariant material, texture binding, and color calls outside the 800-asteroid render loop, eliminating **3,200 redundant OpenGL state calls per frame**.
3. **Mipmapped Texture Pipeline & Self-Contained Assets**: Added `gluBuild2DMipmaps()` with `GL_LINEAR_MIPMAP_LINEAR` filtering and built a deterministic procedural texture generator (`tools/generate_textures.cpp`) supplying all 17 textures in `assets/textures/` with zero missing-asset warnings.
4. **Picking & Resource Safety Fixes**: Fixed `checkPlanetHover()` behind-camera false positives (`winZ` depth range validation + squared distance), registered `glutCloseFunc(cleanupAllGLResources)` for leak-free window-close cleanup, eliminated all 21 unsafe `sprintf` calls in favor of bounded `snprintf`, and resolved all compiler warnings under `-Wall`.
5. **HUD Layout Polish**: Fixed overlapping HUD status indicators on Earth and Mars terrain views and widened Saturn/atmospheric HUD glass panels to prevent text overflow.

---

## Screenshots

All screenshots below were captured directly from the compiled OpenGL executable (`1280×720`) via the built-in `--capture-demo` framebuffer capture harness.

| Solar System Space View | Earth Procedural Terrain |
|---|---|
| ![Solar System Space](screenshots/02_solar_system_space.png) | ![Earth Terrain](screenshots/05_earth_terrain.png) |

| Mars Surface Exploration | Saturn Ring-Sky Exploration |
|---|---|
| ![Mars Terrain](screenshots/06_mars_terrain.png) | ![Saturn Ring-Sky](screenshots/08_saturn_ring_sky.png) |

| Mercury Surface | Venus Volcanic Terrain |
|---|---|
| ![Mercury Surface](screenshots/03_mercury_surface.png) | ![Venus Terrain](screenshots/04_venus_terrain.png) |

| Jupiter Storm | Neptune Icy Interior |
|---|---|
| ![Jupiter Storm](screenshots/07_jupiter_storm.png) | ![Neptune Interior](screenshots/10_neptune_interior.png) |

---

## Verified Performance Benchmarks

Measured across 25 benchmark frames per scene (after 8 warm-up frames) at `1280×720` via `build/SolarSystem.exe --capture-demo screenshots` (full JSON in [screenshots/benchmark.json](screenshots/benchmark.json) and analysis in [reports/PERFORMANCE_REPORT.md](reports/PERFORMANCE_REPORT.md)):

| Scene | Avg Frame Time (ms) | Min Frame Time (ms) | Avg FPS |
|---|---:|---:|---:|
| Start Screen | 4.63 ms | 3.25 ms | 215.8 FPS |
| Solar System Space | 24.11 ms | 17.68 ms | 41.5 FPS |
| Mercury Surface | 13.95 ms | 11.15 ms | 71.7 FPS |
| Venus Terrain | 17.20 ms | 13.08 ms | 58.2 FPS |
| Earth Terrain | 59.70 ms | 44.00 ms | 16.8 FPS |
| Mars Terrain (steady state) | *see note* | 17.21 ms | ~58 FPS steady* |
| Jupiter Storm | 16.95 ms | 14.75 ms | 59.0 FPS |
| Saturn Ring-Sky | 16.50 ms | 14.49 ms | 60.6 FPS |
| Uranus Haze | 15.62 ms | 13.71 ms | 64.0 FPS |
| Neptune Interior | 21.86 ms | 19.63 ms | 45.7 FPS |

> \*Note: During automated capture inside the sandboxed Windows environment, Mars Terrain experienced a single frame stall while streaming 289 chunks (`MT_VIEW_CHUNKS = 8`); steady-state frame rendering was `17.21 ms` (~58 FPS). See [reports/PERFORMANCE_REPORT.md](reports/PERFORMANCE_REPORT.md) for root-cause analysis and optimization roadmap.

---

## Project Structure

```text
Solar-System-OpenGL/
├── CMakeLists.txt                   # Portable CMake build + CTest configuration
├── SolarSystem.vcxproj              # Visual Studio 2022 (v143) project file
├── SolarSystem.vcxproj.filters      # Visual Studio solution filters
├── packages.config                  # FreeGLUT NuGet dependency manifest
├── .gitignore                       # Clean ignore rules for build/IDE/package caches
├── README.md                        # Project documentation
├── src/
│   ├── main.cpp                     # Complete OpenGL 3D engine & all 9 scenes
│   └── math_utils.h                 # Shared math, geometry, collision, and noise library
├── third_party/
│   └── stb/
│       └── stb_image.h              # Single-header image loading library
├── tools/
│   └── generate_textures.cpp        # Procedural texture generator (17 textures)
├── tests/
│   └── test_solar_math.cpp          # C++ unit tests (30 assertions via CTest)
├── assets/
│   └── textures/                    # 17 self-contained planetary, skybox, asteroid & meteor textures
├── screenshots/                     # Real OpenGL captures + benchmark.json
├── docs/
│   ├── ARCHITECTURE.md              # System architecture & rendering pipeline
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

---

## Installation & Setup

### Prerequisites
- **OS**: Windows 10 / 11 (x64)
- **Compiler**: GCC (MSYS2 UCRT64) or Visual Studio 2022 (`v143`, C++20)
- **Build Tool**: CMake 3.16+ (with Ninja or Visual Studio generator)
- **Dependency**: FreeGLUT 3.0.0 (`freeglut.3.0.0.v140` via NuGet or system installation)

### Option 1: Build with CMake (Recommended)

1. Clone the repository:
   ```bash
   git clone https://github.com/ahmedmohamedrefaat1/Solar-System-OpenGL.git
   cd Solar-System-OpenGL
   ```

2. Restore FreeGLUT (if not installed system-wide):
   ```powershell
   New-Item -ItemType Directory -Force -Path "packages\freeglut.3.0.0.v140.1.0.2" | Out-Null
   Invoke-WebRequest -Uri "https://www.nuget.org/api/v2/package/freeglut.3.0.0.v140/1.0.2" -OutFile "packages\freeglut.zip"
   Expand-Archive -Path "packages\freeglut.zip" -DestinationPath "packages\freeglut.3.0.0.v140.1.0.2" -Force
   Remove-Item "packages\freeglut.zip" -Force
   ```

3. Configure, build, and run unit tests:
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
3. Select `Release | x64` and build (`Ctrl+Shift+B`), then run (`F5`).

---

## Usage & Controls

| Key / Input | Action |
|---|---|
| `ENTER` / `SPACE` | Dismiss start screen / Pause or resume orbital simulation |
| `1` – `8` | Enter planet exploration mode (Mercury through Neptune) |
| `W A S D` | Move / fly inside planetary exploration scenes |
| `Mouse Drag` / `Mouse Look` | Orbit camera in space / look around on planetary surfaces |
| `Mouse Wheel` | Zoom in space / adjust altitude on planetary surfaces |
| `Double-Click Planet` | Cycle Focus → Surface Explore → Inspect camera modes |
| `P` | Enter isolated Planet View for hovered/focused planet |
| `C` | Start / stop Cinematic Auto-Tour |
| `T` | Toggle Meteor Shower |
| `I` | Launch Earth Impact Asteroid |
| `O` / `L` / `H` | Toggle Orbit lines / Planet Labels / HUD |
| `+` / `-` | Increase / decrease simulation speed |
| `Earth Mode: 1 / 2 / 3 / R` | Toggle Clouds / Rain / Thunderstorm / Night Mode |
| `F` | Toggle Fullscreen |
| `F1` / `?` | Toggle Controls Panel |
| `F12` | Capture screenshot (`screenshots/capture_<timestamp>.bmp`) |
| `ESC` | Return to Space / Step back camera mode / Exit |

### Automated Verification & Benchmark CLI
Run all 10 scenes automatically, capture real framebuffers, and write frame-time metrics to `benchmark.json`:
```bash
./build/SolarSystem.exe --capture-demo screenshots
```

---

## Testing & Verification

- **Unit Tests (`tests/test_solar_math.cpp`)**: 30 automated C++ assertions covering clamping, interpolation, smoothstep edge cases, 360° angle wrapping, 3D distance, sphere collision detection, vector normalization, 2D chunk key hashing across a `51×51` grid, and procedural noise determinism/continuity. **Result: 30/30 passing via CTest.**
- **Automated OpenGL Scene Verification**: Executed `--capture-demo` across all 10 scenes, confirming all 17 textures load without errors, all 9 3D scenes + Start Screen render cleanly, and `cleanupAllGLResources()` exits cleanly with code `0`.

See [reports/TESTING_REPORT.md](reports/TESTING_REPORT.md) for complete test logs.

---

## Limitations & Future Improvements

- **Legacy Fixed-Function OpenGL**: The engine uses OpenGL compatibility-profile APIs (`glBegin`/`glEnd`, Display Lists, GLU quadrics). Migrating to **OpenGL 3.3+ Core Profile** with VAOs/VBOs, instanced asteroid rendering, and GLSL PBR/atmospheric shaders is the primary architectural next step.
- **Monolithic Rendering File**: While core math/noise utilities are modularized in `src/math_utils.h`, splitting `src/main.cpp` into separate compiled translation units (`Camera`, `Renderer`, `TerrainEngine`, `PlanetScenes`) would further improve maintainability.
- **Mars & Earth Terrain Streaming Budget**: Reducing `MT_VIEW_CHUNKS` from `8` (289 chunks) to `5` (121 chunks) and moving chunk mesh generation onto a background worker thread would eliminate initial streaming stalls and raise Earth Terrain frame rates above 60 FPS.

---

## Author & Attribution

**Ahmed Mohamed Refaat**
- GitHub: [https://github.com/ahmedmohamedrefaat1](https://github.com/ahmedmohamedrefaat1)
- LinkedIn: [https://www.linkedin.com/in/ahmedmohamedrefaat1/](https://www.linkedin.com/in/ahmedmohamedrefaat1/)

*Third-party libraries:*
- **FreeGLUT 3.0.0** (X-Consortium / MIT-style license)
- **stb_image.h** by Sean Barrett (Public Domain / MIT)
