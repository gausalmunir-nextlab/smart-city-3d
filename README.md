# Smart City 3D Simulation

An interactive 3D city built with **C++17**, the **OpenGL fixed-function pipeline**, **FreeGLUT** and **GLU**:
roads with a signalled four-way intersection, 14 buildings, a park, trees, street lights,
10 animated cars that obey the traffic lights, a free camera with presets, day/night lighting and a HUD.

![Isometric day view](docs/screenshots/01_isometric_day.png)
![Isometric night view](docs/screenshots/02_isometric_night.png)

## Features

| Area | What is implemented |
|---|---|
| City | Ground, N–S main road and E–W secondary road (12 units wide), four-way intersection, lane markings, road edges, curbs, sidewalks, zebra crossings, stop lines |
| Buildings | Reusable `Building` class: 8 residential (balconies, water tanks), 4 commercial (storefront, sign, awning), 2 office buildings (glass curtain wall, antenna) |
| Landscape | Park (25 × 20) with fountain, paths, benches, hedges, flower beds; street and yard trees; parking lot with parked cars; bus stop, road signs, hydrants, bins |
| Vehicles | 10 cars on 8 waypoint routes (straight and right turns). Wheels rotate by distance travelled (θ = d / r); front wheels steer; head/tail/brake lights |
| Traffic | 4-phase state machine NS GREEN → NS YELLOW → EW GREEN → EW YELLOW (10/3/10/3 s). Cars stop at the stop line on red, use a dilemma-zone rule on yellow, keep a safe gap to the car ahead |
| Camera | Perspective camera, WASD / arrows / Q-E / mouse drag, zoom with limits, Front / Top / Isometric presets, ground and boundary constraints |
| Lighting | Directional sun/moon, ambient/diffuse/specular, materials; night mode with 2-second smooth transition, lit windows, glowing street lamps (4 real GL point lights + light pools), headlight beams |
| Simulation | Delta-time updates, pause/resume, full reset, vehicle speed control |
| HUD | Orthographic overlay: status, environment, camera, vehicles, signal states with countdown, FPS, controls |

## Controls

| Key | Action |
|---|---|
| W / S | Move camera forward / backward |
| A / D | Move camera left / right |
| Q / E | Rotate camera left / right |
| Arrow keys | Move forward/back, rotate left/right |
| Page Up / Page Down | Raise / lower camera |
| + / − | Zoom in / out (mouse wheel also zooms) |
| Left mouse drag | Look around (yaw / pitch) |
| 1 / 2 / 3 | Front / Top / Isometric view |
| N / M | Night / Day mode |
| P | Pause / Resume |
| R | Reset simulation (vehicles, signals, day mode, camera) |
| T | Change traffic signal manually (advances one phase, always via yellow) |
| Y | Toggle automatic / manual signal timing |
| [ / ] | Decrease / increase vehicle speed (×0.25 … ×3) |
| H | Show / hide HUD |
| F12 | Save a screenshot to `screenshots/` |
| ESC | Exit |

## Building

### Option A — MSYS2 / MinGW-w64 (used for development)

1. Install [MSYS2](https://www.msys2.org/) (or `winget install MSYS2.MSYS2`).
2. In an MSYS2 shell:
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake \
                      mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-freeglut
   ```
3. With `C:\msys64\ucrt64\bin` on `PATH`, from the project folder:
   ```bash
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ./build/SmartCity3D.exe
   ```
   `libfreeglut.dll` is copied next to the executable automatically, and the MinGW runtime (libgcc,
   libstdc++, libwinpthread) is linked statically, so the `build` folder runs without MSYS2 on `PATH`
   and can be zipped and run on another Windows PC.

### Option B — Visual Studio + vcpkg

```bash
vcpkg install freeglut:x64-windows
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

## Test / capture options

The executable accepts a few command-line options used for automated checks and screenshots:

| Option | Meaning |
|---|---|
| `--screenshot <file.bmp>` | Save a frame after `--seconds` and exit |
| `--seconds <s>` | Time before the capture (default 3) |
| `--view 1\|2\|3` | Start in Front / Top / Isometric view |
| `--night` | Start in night mode (no transition) |
| `--log` | Print signal phase and every car's position, speed and wheel angle twice a second |
| `--keys "t@4,r@6"` | Press keys at given times (goes through the normal input handler) |
| `--pause` | Pause the simulation halfway to the capture |
| `--exit-after <s>` | Quit after the given time |

Example: `SmartCity3D.exe --log --keys "t@2,r@5,p@8" --exit-after 10`.

## Project layout

```
include/ and src/
  core/         Application (GLUT lifecycle), Scene (city layout), Renderer (primitives), Config, MathUtils
  camera/       Camera
  environment/  Ground, Road, Building, Tree, Sky, StreetLight, Props (park & roadside objects)
  vehicles/     Vehicle (abstract), Car, VehicleManager, VehicleRoute
  traffic/      TrafficLight, TrafficController
  systems/      Simulation, AnimationSystem, LightingSystem, InputManager
  ui/           HUD
docs/           PRD, architecture, report, presentation outline, screenshots
tests/          manual test cases
```

All tunable values (dimensions, timings, speeds, camera limits) are in
[include/core/Config.h](include/core/Config.h). See [docs/architecture.md](docs/architecture.md) for the design.
