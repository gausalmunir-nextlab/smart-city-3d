# Architecture — Smart City 3D Simulation

## 1. Coordinate system

- X = east (+) / west (−), Y = up, Z = south (+) / north (−). Ground is the XZ plane at Y = 0.
- The intersection is at the origin. City lots span x, z ∈ [−60, 60]; roads continue to ±90.
- Right-hand traffic. Lane centres: southbound x = −3, northbound x = +3, eastbound z = +3, westbound z = −3.
- Stop lines are 10.3 units from the centre on each approach (just outside the zebra crossings).
- Small height offsets prevent z-fighting: ground 0, lawns 0.015, asphalt 0.03, markings 0.06, sidewalks 0.15.

```
              N (−Z)
              |  |
   NW: homes  |  |  NE: office, shops, parking
  ------------+--+-------------  E-W secondary road (z = 0)
   SW: homes  |  |  SE: park + homes
              |  |
              S (+Z)
       N-S main road (x = 0)
```

## 2. Modules

```mermaid
graph TD
  main --> Application
  Application --> Camera
  Application --> Scene
  Application --> Simulation
  Application --> LightingSystem
  Application --> InputManager
  Application --> HUD
  Scene --> Sky & Ground & Road & Building & Tree & StreetLight & Props
  Scene --> TrafficController --> TrafficLight
  Scene --> VehicleManager --> Car --> Vehicle --> VehicleRoute
  Simulation --> AnimationSystem
  AnimationSystem --> TrafficController
  AnimationSystem --> VehicleManager
  InputManager --> Application
```

| Module | Classes | Responsibility |
|---|---|---|
| core | `Application`, `Scene`, `Renderer`, `Config`, `MathUtils`, `FrameState` | GLUT lifecycle, city construction and render order, primitive drawing, constants |
| camera | `Camera` | Position + yaw/pitch, `gluPerspective`, `gluLookAt`, presets, constraints |
| environment | `Sky`, `Ground`, `Road`, `Building`, `Tree`, `StreetLight`, `Props` | Static city geometry |
| vehicles | `Vehicle` (abstract), `Car`, `VehicleManager`, `VehicleRoute` | Waypoint following, speed, wheel rotation, car model |
| traffic | `TrafficLight`, `TrafficController` | Signal FSM and signal models |
| systems | `Simulation`, `AnimationSystem`, `LightingSystem`, `InputManager` | Update order, pause/reset, lighting, input |
| ui | `HUD` | Orthographic overlay |

## 3. Frame flow

```
glutIdleFunc -> glutPostRedisplay
onDisplay:
  dt = elapsed time since last frame (clamped to 0.1 s)
  Application::update(dt)
     InputManager::update(dt)        held keys move the camera (works while paused)
     LightingSystem::update(dt)      day/night blend factor moves toward the target
     Simulation::update(dt)          returns immediately when PAUSED
        AnimationSystem::update
           TrafficController::update  phase timer (automatic mode only)
           per vehicle: travel limit = min(stop-line limit, spacing limit)
           VehicleManager::update     move, rotate wheels, respawn at route end
     FrameState <- night factor, simulation time   (read-only for render code)
  Application::render()
     clear, gluPerspective, gluLookAt, light positions
     Scene::render  (sky, ground, roads, sidewalks, buildings, trees, park,
                     street lights, signs, traffic lights, vehicles, additive glow pass)
     HUD::render (glOrtho)
  glutSwapBuffers
```

Rendering never changes simulation state: everything time-dependent is advanced in `update`, and render
functions only read `FrameState` and object state.

## 4. Vehicle movement (PRD 7.3 / 14.5)

Each frame the `AnimationSystem` gives every vehicle a **travel limit** — how far it may still drive before it must be
stopped. `Vehicle::update`:

1. Target speed = cruise speed × speed multiplier, reduced to `sqrt(2 · braking · limit)` so the car can stop in time.
2. Speed moves toward the target with acceleration 6 u/s² or braking 14 u/s².
3. `d = speed · dt`, clamped to the limit; the car moves `d` along the route (`newPos = oldPos + dir · d`),
   crossing waypoints as needed.
4. `wheelAngle += degrees(d / wheelRadius)` — a stopped or paused car does not turn its wheels.
5. The visual heading turns toward the segment direction in proportion to distance travelled, so right turns
   (8-segment arcs, radius 3) look smooth; the front wheels steer by the remaining heading error.

At the end of a route (82 units past the centre, outside the city) the car is placed back at its start once
that spot is clear.

## 5. Traffic algorithm (PRD 7.8 / 14.6)

```
toCenter        = distance to the intersection centre along the travel direction
frontToStopLine = toCenter − STOP_LINE_DIST − CAR_LENGTH / 2
approaching     = moving along an axis, inside the road, 0 ≤ frontToStopLine ≤ 22

if approaching and not committed:
    RED    -> limit = frontToStopLine                 (stop exactly at the line)
    YELLOW -> if frontToStopLine > max(3, v²/2b): limit = frontToStopLine
              else committed = true                    (too close to stop: clear the box)
    GREEN  -> no limit
gap = distance to the nearest car ahead in the same lane (lateral offset < 1.6)
limit = min(limit, gap − SAFE_GAP)                     (SAFE_GAP = 6.5 centre to centre)
```

### Signal state machine

```
NS GREEN (10 s) -> NS YELLOW (3 s) -> EW GREEN (10 s) -> EW YELLOW (3 s) -> NS GREEN
```

The controller stores **one** phase; the North-South and East-West signal states are computed from it, so both
axes can never be green at the same time. `T` advances one phase (a green always passes through yellow);
`Y` toggles automatic timing. All durations are in `Config.h`.

## 6. Lighting

- `GL_LIGHT0`: directional (w = 0). Sun direction blends to a moonlight direction at night.
- Global ambient, light ambient/diffuse/specular and fog colour are interpolated by `nightFactor` ∈ [0, 1]
  over 2 seconds (`Config::DAY_NIGHT_TRANSITION_TIME`).
- Night: `GL_LIGHT1..4` are point lights at the four street lamps nearest the intersection (fixed-function
  OpenGL guarantees only 8 lights). Every lamp also gets an emissive bulb and an additive light pool.
- Windows use `GL_EMISSION` at night (deterministic ~68% lit pattern); car headlights/taillights are emissive
  and project additive beams on the road.
- `GL_COLOR_MATERIAL` maps `glColor` to ambient + diffuse; specular/shininess are set per material
  (car paint and glass are glossy, asphalt and grass are matte).
