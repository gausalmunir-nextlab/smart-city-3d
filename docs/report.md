# Smart City 3D Simulation — Project Report

*Computer Graphics Laboratory Project · C++17 · OpenGL fixed pipeline · FreeGLUT · GLU*

> Team members, roll numbers and the contribution table go here (PRD 21.1, item 13).

---

## Chapter 1: Introduction

Smart City 3D Simulation is an interactive 3D model of a small modern city. The user can fly a camera around a
four-way signalled intersection surrounded by residential, commercial and office buildings, a park and a parking
lot, while ten cars drive through the city, stop at red lights and queue behind each other. The scene can be
switched between day and night, and the simulation can be paused, resumed and reset.

The project brings together the main topics of an introductory graphics course in one working program:
geometric modelling with primitives, the model-view and projection transformations, depth testing, lighting and
materials, animation driven by elapsed time, and keyboard/mouse interaction.

## Chapter 2: Objectives and Scope

**Objectives** (PRD 1.4): a realistic-looking 3D city; 3D modelling and transformations; animated vehicles with
rotating wheels; traffic signals that vehicles obey; an interactive camera; day and night modes with OpenGL
lighting; keyboard controls; and a modular C++ code base.

**In scope:** ground, roads, intersection, sidewalks, 14 buildings, trees, park, street lights, roadside
objects, 10 cars, a 4-phase traffic controller, camera with presets, day/night lighting, HUD, pause/resume/reset.

**Out of scope:** shaders, physics, pedestrians, weather, audio, real map data.

## Chapter 3: Tools and Technologies

| Component | Choice |
|---|---|
| Language | C++17 |
| Graphics | OpenGL 1.x fixed-function pipeline |
| Windowing / input | FreeGLUT 3 |
| Utilities | GLU (`gluPerspective`, `gluLookAt`, quadrics) |
| Build | CMake 3.16+, Ninja |
| Compiler | MinGW-w64 GCC (MSYS2 UCRT64); MSVC also supported |
| External assets | None — all geometry is built from primitives in code |

## Chapter 4: System Architecture

The program is split into seven modules (core, camera, environment, vehicles, traffic, systems, ui), each with a
header in `include/` and source in `src/`. `Application` is a singleton that owns the camera, the scene, the
simulation, the lighting system, the input manager and the HUD, and forwards GLUT callbacks to them.

Each frame is split into an **update** step and a **render** step. Update advances everything that depends on
time (camera keys, day/night blend, traffic timer, vehicle movement); render only draws. Render functions read
per-frame values such as the night factor from a read-only `FrameState`, so drawing can never change the
simulation. All tunable numbers (sizes, timings, speeds, limits) live in `Config.h`.

Details, diagrams and the frame flow are in [architecture.md](architecture.md).

## Chapter 5: 3D Modelling Techniques

All objects are built from a small set of primitives in `Renderer`: boxes with per-face normals
(`drawCube`, `drawBoxCentered`), GLU spheres, cylinders, cones and disks, and flat quads on the ground plane.

| Object | Construction |
|---|---|
| Building | Body box, plinth, floor bands; window frame + glass + mullion quads on all four faces; door, step and canopy; parapet, roof surface, HVAC unit; water tank on legs (residential); balconies with slab and railings (residential); shop windows, sign band and an 8-stripe tilted awning (commercial); continuous glass bands with mullions, glass lobby and antenna with warning light (office) |
| Car | Lower body box, hood/trunk slabs, a cabin made of custom quads (roof, sloped windshield and rear window, side windows, A/B/C pillars), bumpers, grille, mirrors, headlights, taillights, optional taxi sign; four wheels made of a cylinder tyre plus two crossed spoke boxes so the rotation is visible |
| Tree | Cylinder trunk; three spheres (round style) or three stacked cones (conifer); deterministic colour variation |
| Street light | Base and pole cylinders, horizontal arm, housing box, flattened-sphere bulb |
| Traffic light | Pole, mast arm over the lane, signal head with backplate, three lenses with visors, a second head at pedestrian height |
| Road | Asphalt quads, dashed yellow centre lines, white edge lines, zebra crossings, stop lines, raised sidewalks with curbs and paving joints |
| Park | Lawn, cross paths, ring path, fountain (basin, water disk, column, pulsing spray cone), benches, hedges, flower beds |

`Building` is reusable: one class takes the type, position, size, colour and facing direction, so the 14
buildings in the city are 14 configurations of the same code.

## Chapter 6: OpenGL Transformations and Rendering

- **Model transformations.** Every object is drawn inside `glPushMatrix` / `glPopMatrix` with `glTranslatef`
  (placement), `glRotatef` (building facing, car heading, wheel spin and steering, awning tilt) and `glScalef`
  (tree size, lens and bulb shapes). A car wheel is a chain of four transformations: translate to the wheel
  position → steer about Y → spin about X → rotate the cylinder from +Y to the X axis.
- **Viewing.** `gluLookAt` from the camera position along a yaw/pitch direction. The up vector is computed as
  `right × forward`, so it is never parallel to the view direction, even in the top view.
- **Projection.** `gluPerspective` with a field of view of 20–80° (zoom) and near/far planes of 0.5 / 600. The
  projection is rebuilt on every window resize. The HUD and sky use `glOrtho`.
- **Depth.** Depth testing with a 24-bit buffer and double buffering. Coplanar layers (grass, asphalt,
  markings, sidewalks) are separated by small height offsets to avoid z-fighting.
- **Render order** (PRD 5.4): sky → ground → roads → sidewalks → buildings → trees → street lights → signs →
  traffic lights → vehicles, followed by an additive glow pass (lamp pools, headlight beams) with depth writes off.

## Chapter 7: Vehicle Animation

Cars follow **waypoint routes**: straight routes through the intersection and right-turn routes whose corner is
an 8-segment arc of radius 3. Every frame:

1. The target speed is the cruise speed, reduced so the car can still stop within its *travel limit*
   (`v = sqrt(2 · braking · distance)`).
2. The speed approaches the target with constant acceleration or braking.
3. Distance `d = speed × Δt` is clamped to the travel limit, and the car moves `newPosition = oldPosition +
   direction × d` along the route, crossing waypoints when needed.
4. Wheel rotation increases by `θ = d / r` (converted to degrees), so wheels turn exactly as far as the car
   rolls and stop when the car stops.
5. The car body turns smoothly toward the direction of the current segment; the front wheels show the steering.

All updates use the elapsed time between frames (clamped to 0.1 s), so the animation runs at the same speed at
any frame rate. When a car leaves the city it is moved back to the start of its route once that spot is free.

## Chapter 8: Traffic Management System

The `TrafficController` is a finite state machine with four phases:

```
NS GREEN (10 s) → NS YELLOW (3 s) → EW GREEN (10 s) → EW YELLOW (3 s) → NS GREEN
```

Only the phase is stored; the state of each direction is derived from it, so North-South and East-West cannot be
green at the same time. This was also checked at run time: in every logged test run the program reported
no conflicting green phases.

Each car works out whether it is approaching the intersection (moving along a road axis, within 22 units of its
stop line), which signal controls it, and how far its front bumper is from the stop line:

- **Red:** the travel limit is the distance to the stop line, so the car stops exactly on it.
- **Yellow:** if the car can stop comfortably (distance > max(3, v²/2b)) it stops; otherwise it commits and
  clears the intersection.
- **Green:** no limit.

The limit is also capped by the distance to the nearest car ahead in the same lane minus a safe gap of 6.5
units (centre to centre), which produces natural queues. In an 80-second logged run, 33 stop-line crossings
were recorded and all of them happened on green; queued cars stopped at 12.3, 18.8 and 25.3 units from the
centre — the stop line plus one and two car gaps.

`T` advances the signal manually (always passing through yellow) and `Y` switches between automatic and manual
timing.

## Chapter 9: Camera and Lighting

**Camera.** Free movement with W/A/S/D and the arrow keys, rotation with Q/E or mouse drag, height with
Page Up/Down and zoom with +/− or the mouse wheel. Presets: Front (street level looking north up the main
road), Top (straight down) and Isometric (35.26° elevation from the south-east). Constraints keep the camera at
least 1.5 units above the ground, within ±100 units of the centre, with pitch limited to ±89° and the field of
view to 20–80°. Movement keys are applied every frame with Δt, so navigation speed does not depend on the frame
rate.

**Lighting.** `GL_LIGHT0` is a directional light. The global ambient, the light's ambient, diffuse and
specular colours, the sky gradient and the fog colour are all interpolated by a night factor that moves from 0
to 1 over 2 seconds, giving a smooth day/night transition. At night:

- four street lamps near the intersection become real point lights (`GL_LIGHT1`–`GL_LIGHT4`) with distance
  attenuation, and every lamp gets an emissive bulb and an additive pool of light on the ground;
- about two thirds of the building windows are lit using `GL_EMISSION` (a fixed pattern, so the same windows
  stay lit), shop windows and signs glow, and the office antenna light blinks;
- car headlights and taillights become emissive and project beams on the road; brake lights brighten when a car
  slows down.

Materials use `GL_COLOR_MATERIAL` for ambient and diffuse, with specular and shininess set per surface: glossy
car paint and glass, matte asphalt and grass.

## Chapter 10: Results and Screenshots

| | |
|---|---|
| ![Isometric day](screenshots/01_isometric_day.png) | ![Isometric night](screenshots/02_isometric_night.png) |
| Isometric view, day | Isometric view, night |
| ![Top view](screenshots/03_top_view_red_light.png) | ![Front view](screenshots/04_front_view.png) |
| Top view: East-West green, North-South cars queued at the stop lines | Front view along the main road |
| ![Top night](screenshots/05_top_view_night.png) | |
| Top view at night: lamp light pools and headlight beams | |

On the development machine (Intel UHD Graphics 630) the program runs at 70–100 FPS at 1280×800.

## Chapter 11: Testing and Limitations

Testing followed the PRD test cases (see `tests/manual_test_cases.md`). Besides manual checks, the program has
test options: `--log` prints the signal phase and every car's position, speed and wheel angle twice a second;
`--keys` presses keys at given times through the normal input handler; `--screenshot` saves a frame and exits.
These were used to check stopping at the stop line, queue spacing, wheels not turning while stopped, pause,
reset, manual signal changes, speed control and that conflicting greens never occur.

**Limitations**

- No left turns, so no conflicting-turn logic is needed; every car either goes straight or turns right.
- Cars that leave the city reappear at the start of their route instead of driving around a road loop.
- Fixed-function OpenGL has at most 8 lights, so only 4 street lamps light the scene for real; the others use
  emissive bulbs and additive light pools.
- No shadows or textures; all colour comes from materials and lighting.
- Immediate-mode drawing (`glBegin`/`glEnd`) is simple but not the fastest; it is sufficient for this scene size.

## Chapter 12: Future Improvements

Left turns with a protected phase, pedestrians and pedestrian signals, buses and emergency vehicles, a ring road
so cars can drive in loops, textures (asphalt, facades) with a fallback, drifting clouds and a moving sun,
display lists for static geometry, and simple shadow projection.

## Chapter 13: Conclusion

The project meets the Version 1.0 MUST requirements of the PRD: a complete 3D city, at least five buildings
(14), roads and an intersection, at least three animated cars (10) with distance-based wheel rotation, traffic
signals that the cars obey, camera navigation with front, top and isometric views, day/night modes that switch
the street lights, pause/resume/reset and an informative HUD. It shows how primitives, transformations,
projection, lighting, materials, time-based animation and input handling combine into one interactive
application, and its modular structure leaves room for the improvements listed above.
