# System Architecture — Solar System Exploration 3D

## 1. High-Level Overview

Solar System Exploration 3D is a real-time C++20 / OpenGL desktop graphics application built around a deterministic simulation loop and a 9-scene rendering state machine driven by FreeGLUT callbacks.

```mermaid
flowchart LR
    subgraph Input["Input Layer (FreeGLUT Callbacks)"]
        KB["keyboard / keyboardUp / special"]
        MS["mouse / motion / passiveMotion"]
        RS["reshape / close"]
    end

    subgraph Core["Simulation & Math Core"]
        IDLE["idle() Delta-Time Loop"]
        MATH["src/math_utils.h (FBM, Ridge, Warped Noise, Collision)"]
        CAM["Camera State Machine (Space + 8 Planet Cameras)"]
        PHYS["Orbital Mechanics, Meteors & Impact Physics"]
    end

    subgraph Render["OpenGL Rendering Engine"]
        DISP["display() Scene Dispatcher"]
        SPACE["SCENE_SPACE (Skybox, Sun, Planets, 800 Asteroids)"]
        TERR["Procedural Terrain Scenes (Mercury, Venus, Earth, Mars)"]
        ATMO["Atmospheric/Interior Scenes (Jupiter, Saturn, Uranus, Neptune)"]
        HUD["2D Orthographic Overlays (HUD, Controls, Vignette, Fades)"]
    end

    Input --> Core
    MATH --> Core
    Core --> DISP
    DISP --> SPACE
    DISP --> TERR
    DISP --> ATMO
    DISP --> HUD
```

## 2. Scene State Machine

The renderer manages 9 distinct 3D environments via `enum RenderScene` and `applyRenderSceneState(RenderScene)`:

| Scene Enum | Rendering Strategy | Lighting / Fog |
|---|---|---|
| `SCENE_SPACE` | Skybox + Emissive Sun + Textured GLU Spheres + 800-Asteroid Belt + Meteor Trails | Point light at origin (`GL_LIGHT0`), no fog |
| `SCENE_MERCURY` | Chunk-streamed cratered terrain (`MC_LOD_COUNT` display lists) | Directional sunlight, no fog |
| `SCENE_VENUS` | 4-level LOD warped-FBM volcanic terrain + lava + plateaus | Directional light + thick orange atmospheric fog |
| `SCENE_EARTH` | 3-level LOD terrain (`ET_CHUNK_CELLS=100`) + water + clouds + rain/thunder | Directional sun + day/night mode + exponential fog |
| `SCENE_MARS` | 4-level LOD desert chunks + scattered rocks + volumetric dust clouds + lightning | Dual-light (`GL_LIGHT0` + `GL_LIGHT1`) + `GL_EXP2` dust fog |
| `SCENE_JUPITER` | Layered swirling storm bands + atmospheric particle field | Atmospheric lighting + dense storm fog |
| `SCENE_SATURN` | Golden cloud rivers + skyward translucent ring arc + motes | Warm atmospheric lighting + golden fog |
| `SCENE_URANUS` | Ice-giant cyan haze layers + drifting ice particles | Cool atmospheric lighting + cyan fog |
| `SCENE_NEPTUNE` | Procedural icy terrain grid (`110×110`) + 1,200 animated snowflakes | Deep-blue lighting + cold atmospheric fog |

Scene transitions are handled via a non-blocking alpha fade (`transActive`, `transAlpha`, `transPastMid`) that blocks conflicting keyboard input during transitions and lazily builds terrain chunks at the midpoint of the fade.

## 3. Procedural Terrain & Chunk Streaming Pipeline

Mercury, Venus, Earth, and Mars share a deterministic spatial-hashing chunk streaming architecture:

1. **Spatial Keying**: Chunk coordinates `(cx, cz)` are packed into a 64-bit integer via `makeChunkKey(cx, cz)` and tracked in an `std::unordered_set<long long>` for $O(1)$ existence checks.
2. **Height Synthesis**: World coordinates `(wx, wz)` are evaluated using deterministic hash-based value noise (`noiseHash`, `smoothedNoise`), multi-octave `fbmNoise`, `ridgeNoise`, `warpedFBM`, and `plateauNoise` in `src/math_utils.h`.
3. **Multi-LOD Display Lists**: Each chunk pre-compiles multiple OpenGL display lists (`glGenLists`) at progressively coarser grid steps (e.g., Earth LOD steps `{1, 5, 20}`), selecting the LOD dynamically per frame based on Euclidean camera distance and forward-vector frustum culling (`dot < -0.3f`).
4. **Streaming & Eviction**: Out-of-range chunks have their OpenGL display lists explicitly deleted (`glDeleteLists`) and heap memory freed before removal from `active*Chunks`.

## 4. Camera Architecture

The application implements five Space camera modes (`CAMERA_FREE`, `CAMERA_FOCUS`, `CAMERA_INSPECT`, `CAMERA_EXPLORE`, `CAMERA_PLANET_VIEW`) plus dedicated first-person exploration cameras for terrestrial and atmospheric worlds. All cameras use exponential smoothing (`1 - exp(-k * dt)`) and 4-sample moving-average mouse smoothing for frame-rate-independent responsiveness.

## 5. Asset & Resource Lifecycle

- **Texture Resolution**: `loadTexture()` searches `assets/textures/<filename>` first, falling back to `<filename>` in the working directory, and builds full mipmap pyramids (`gluBuild2DMipmaps`, `GL_LINEAR_MIPMAP_LINEAR`).
- **Shared Quadrics**: Two persistent `GLUquadric*` handles (`sharedQuadric` and `sharedInsideQuadric`) are allocated once in `init()` and reused across all spheres and atmospheric domes.
- **Deterministic Cleanup**: `cleanupAllGLResources()` releases all terrain chunk display lists, primitive display lists, textures, and quadrics, and is invoked both on `ESC` exit and via `glutCloseFunc(cleanupAllGLResources)` on OS window close.
