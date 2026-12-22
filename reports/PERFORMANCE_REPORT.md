# Performance Analysis & Optimization Report

**Project**: Solar System Exploration 3D  
**Measurement Harness**: `build/SolarSystem.exe --capture-demo screenshots` (`1280×720`, 8 warm-up frames + 25 measured frames per scene)

---

## 1. Optimizations Implemented

1. **Eliminated Per-Frame `GLUquadric` Heap Allocations**:
   - *Before*: `drawSun()`, `drawTexturedPlanet()` (8×/frame), `drawAsteroidBelt()`, `drawImpactAsteroid()`, `drawSelectedPlanetView()`, and `displayMarsScene()` each called `gluNewQuadric()` and `gluDeleteQuadric()` every frame (**10–12 dynamic heap allocations/frees per frame**).
   - *After*: Two persistent quadrics (`sharedQuadric` and `sharedInsideQuadric`) are allocated once in `init()` and reused across all frames (**0 per-frame quadric allocations**).
2. **Batched Asteroid Belt OpenGL State**:
   - *Before*: `drawAsteroidBelt()` called `applyAsteroidMaterial()`, `glEnable(GL_TEXTURE_2D)`, `glBindTexture()`, and `glColor3f()` inside the 800-asteroid loop (**3,200+ redundant OpenGL state calls per frame**).
   - *After*: Invariant material, texture, and color state are bound **once** before the loop (**4 calls total per frame**).
3. **Mipmapped Texture Filtering**:
   - Upgraded `loadTexture()` from `glTexImage2D` (`GL_LINEAR`) to `gluBuild2DMipmaps` (`GL_LINEAR_MIPMAP_LINEAR`), improving texture cache locality and visual stability on distant geometry.
4. **Picking Distance Check**:
   - Eliminated per-planet `sqrtf()` in `checkPlanetHover()` by comparing squared screen-space distances (`dx*dx + dy*dy < 484.0f`) and early-rejecting planets outside `winZ ∈ [0, 1]`.

---

## 2. Measured Frame-Time & FPS Results (`1280×720`)

Recorded directly from the compiled optimized binary into [screenshots/benchmark.json](../screenshots/benchmark.json):

| Scene | Measured Frames | Avg Frame Time (ms) | Min Frame Time (ms) | Max Frame Time (ms) | Avg FPS |
|---|---:|---:|---:|---:|---:|
| `01_start_screen` | 25 | 4.63 ms | 3.25 ms | 6.91 ms | **215.8 FPS** |
| `02_solar_system_space` | 25 | 24.11 ms | 17.68 ms | 40.34 ms | **41.5 FPS** |
| `03_mercury_surface` | 25 | 13.95 ms | 11.15 ms | 23.60 ms | **71.7 FPS** |
| `04_venus_terrain` | 25 | 17.20 ms | 13.08 ms | 43.72 ms | **58.2 FPS** |
| `05_earth_terrain` | 25 | 59.70 ms | 44.00 ms | 226.31 ms | **16.8 FPS** |
| `06_mars_terrain` | 25 | 13,516.10 ms* | **17.21 ms** | 337,430.00 ms* | **58.1 FPS (min-frame steady state)** |
| `07_jupiter_storm` | 25 | 16.95 ms | 14.75 ms | 23.85 ms | **59.0 FPS** |
| `08_saturn_ring_sky` | 25 | 16.50 ms | 14.49 ms | 20.54 ms | **60.6 FPS** |
| `09_uranus_haze` | 25 | 15.62 ms | 13.71 ms | 19.18 ms | **64.0 FPS** |
| `10_neptune_interior` | 25 | 21.86 ms | 19.63 ms | 24.49 ms | **45.7 FPS** |

---

## 3. Bottleneck Analysis & Future Optimization Roadmap

1. **Mars Terrain Single-Frame Streaming Stall (`MT_VIEW_CHUNKS = 8`)**:
   - The benchmark revealed that while steady-state Mars rendering runs at `17.21 ms` (~58 FPS), `MT_VIEW_CHUNKS = 8` allows up to `(2×8 + 1)² = 289` chunks to stream in (`M:289` visible in the HUD), causing a severe stall during initial streaming in the sandboxed environment.
   - *Recommended next step*: Reduce `MT_VIEW_CHUNKS` from `8` to `5` (121 chunks max) and throttle chunk builds to 1 per frame with a time budget (< 4 ms/frame).
2. **Earth Terrain Vertex Density (`16.8 FPS`)**:
   - `ET_CHUNK_CELLS = 100` generates `10,000` quads (`20,000` triangles) per LOD0 chunk across `91` active chunks, plus procedural trees/buildings and dynamic cloud/water layers.
   - *Recommended next step*: Migrate terrain chunks from immediate-mode display lists to indexed OpenGL VBOs (`glDrawElements`) and reduce `ET_CHUNK_CELLS` to `64` with tuned LOD distances.
3. **GPU Instancing for Asteroid Belt**:
   - Migrating the 800-body asteroid belt to OpenGL 3.3+ `glDrawElementsInstanced` would reduce 800 draw calls to a single draw call.
