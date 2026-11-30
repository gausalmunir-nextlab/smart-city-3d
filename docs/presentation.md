# Smart City 3D Simulation — Presentation Outline (10 slides)

### 1. Project Introduction
- Smart City 3D Simulation: interactive 3D city in C++17 + OpenGL fixed pipeline
- Team names / course / date
- Visual: `screenshots/01_isometric_day.png`

### 2. Problem Statement and Objectives
- Lab exercises usually cover one algorithm at a time; this project combines them in one application
- Objectives: modelling, transformations, animation, traffic logic, camera, lighting, interaction

### 3. Technologies Used
- C++17, OpenGL 1.x fixed pipeline, FreeGLUT, GLU, CMake, MinGW-w64 (MSYS2)
- No game engine, no shaders, no external models — every object is made of primitives

### 4. System Architecture
- 7 modules: core, camera, environment, vehicles, traffic, systems, ui
- Update → render per frame; rendering never changes simulation state
- Visual: module diagram from `architecture.md`

### 5. 3D Environment
- Roads, 4-way intersection, crossings, sidewalks; 14 buildings of 3 types from one reusable class
- Park with fountain, trees, street lights, parking lot, signs
- Visual: `screenshots/04_front_view.png`

### 6. Vehicle Modelling and Animation
- Car built from boxes, custom quads and cylinders
- Waypoint routes with smooth right-turn arcs
- `d = speed × Δt`, wheel angle `θ = d / r` → wheels stop when the car stops

### 7. Traffic Signal Simulation
- FSM: NS GREEN → NS YELLOW → EW GREEN → EW YELLOW
- Stop exactly at the stop line on red; dilemma-zone rule on yellow; safe gap between cars
- Visual: `screenshots/03_top_view_red_light.png`

### 8. Camera and Lighting
- Free camera + Front / Top / Isometric presets, ground and boundary limits
- Directional sun, materials, smooth 2-second day ↔ night transition
- Night: lit windows, 4 GL point lights + light pools, headlight beams
- Visual: `screenshots/02_isometric_night.png`

### 9. Live Demonstration
- Script: start → press 2 (top view, watch a queue form) → T (manual change) → N (night) → 3 → P (pause) → R (reset)

### 10. Conclusion and Future Scope
- All PRD MUST requirements met (14 buildings, 10 cars, signals obeyed, day/night, HUD)
- Next: left turns, pedestrians, textures, ring road, clouds and sun movement
