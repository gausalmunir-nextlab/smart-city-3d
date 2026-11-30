# Smart City 3D Simulation
## Product Requirements Document (PRD)

**Version:** 1.0  
**Date:** November 30, 2026  
**Project Type:** Computer Graphics Laboratory Project  
**Development Language:** C++17  
**Graphics API:** OpenGL Fixed Pipeline  
**Window Toolkit:** FreeGLUT  
**Utility Library:** GLU  
**Build System:** CMake  
**Visual Style:** Realistic 3D  
**Difficulty:** Medium  
**Team Size:** 4–5 Members  
**Target Platform:** Windows 10/11

---

# 1. Project Overview

## 1.1 Introduction

Smart City 3D Simulation is an interactive three-dimensional urban environment developed using C++ and OpenGL Fixed Pipeline with FreeGLUT.

The application will simulate a small modern city containing roads, intersections, buildings, vehicles, traffic signals, trees, street lights, and environmental elements.

Users will be able to navigate through the city using a 3D camera, observe animated vehicles, control traffic signals, switch between day and night modes, and interact with different simulation features.

The project aims to demonstrate fundamental and intermediate computer graphics concepts through a practical interactive application.

## 1.2 Problem Statement

Traditional computer graphics laboratory exercises often focus on isolated drawing algorithms and individual geometric objects.

This project combines multiple graphics techniques into a single interactive simulation.

It demonstrates how geometric primitives, transformations, lighting, materials, camera positioning, projection, animation, and user input can work together to create a complete 3D environment.

## 1.3 Project Vision

To develop a visually appealing and interactive 3D smart city environment that demonstrates real-world urban elements and traffic behavior using fundamental OpenGL graphics techniques.

## 1.4 Project Goals

1. Create a realistic-looking 3D city environment.
2. Demonstrate 3D geometric modeling.
3. Implement object transformations.
4. Develop animated vehicles and rotating wheels.
5. Simulate traffic signals and vehicle movement.
6. Implement interactive camera navigation.
7. Create day and night environmental modes.
8. Demonstrate OpenGL lighting and material properties.
9. Provide keyboard-based simulation controls.
10. Build a modular, maintainable C++ application.

## 1.5 Project Success Definition

The project will be considered successful when:

- The complete 3D city renders correctly.
- Multiple buildings and environmental objects are visible.
- At least three vehicles move along predefined routes.
- Vehicles respond to traffic signals.
- Wheels rotate according to vehicle movement.
- Camera navigation works correctly.
- Day/night mode changes environmental lighting.
- Users can pause, resume, and reset the simulation.
- The application builds and runs successfully on the target Windows environment.

---

# 2. Project Scope

## 2.1 In-Scope Features

The following features are included in Version 1.0.

| Module | Included Features |
|---|---|
| City Environment | Ground, roads, sidewalks, buildings |
| Architecture | Residential and commercial buildings |
| Landscape | Trees, grass, park and roadside objects |
| Traffic | Four-way intersection and signals |
| Vehicles | At least 3 animated cars |
| Animation | Vehicle movement and wheel rotation |
| Camera | Free movement and preset views |
| Lighting | Directional lighting and materials |
| Environment | Day and night modes |
| Interaction | Keyboard and mouse controls |
| HUD | Status and control information |
| Simulation | Start, pause, resume and reset |

## 2.2 Out-of-Scope Features

These features are not required for Version 1.0:

- Online multiplayer.
- Real-world GPS integration.
- Database and backend server.
- Artificial intelligence-based traffic prediction.
- Advanced vehicle physics.
- Realistic collision physics.
- Fully modeled human characters.
- Advanced weather simulation.
- Audio engine and complex sound effects.
- Realistic car interiors.
- Modern OpenGL shaders.
- PBR rendering and ray tracing.

## 2.3 Scope Management

The team must complete all Must Have features before attempting optional enhancements.

No optional feature should delay the completion of the core simulation.

---

# 3. Target Users

## 3.1 Primary Users

**University Students**

Students will use the project to understand and demonstrate computer graphics concepts.

## 3.2 Secondary Users

**Course Teachers and Evaluators**

Teachers can evaluate the implementation of OpenGL concepts, animation, transformations, and interactive features.

**General Viewers**

Users can explore the 3D city and observe its simulated traffic environment.

---

# 4. Functional Requirements

Functional requirements describe what the application must do.

Priority definitions:

- MUST: Required for final submission.
- SHOULD: Important but can be simplified.
- COULD: Optional enhancement.

## FR-01: Application Initialization

Priority: MUST

Requirements:

- Initialize GLUT.
- Create an OpenGL window.
- Initialize the graphics context.
- Enable depth testing.
- Enable double buffering.
- Initialize the camera.
- Load the city scene.
- Initialize simulation systems.
- Enter the GLUT main loop.

Expected Result:

The application opens and displays the initial 3D city scene without errors.

## FR-02: 3D City Environment

Priority: MUST

Requirements:

- Render a ground plane.
- Create a road network.
- Create a four-way intersection.
- Add sidewalks.
- Add buildings.
- Add trees and grass.
- Add street lights.
- Add roadside objects.

Expected Result:

The user can see a complete city environment from the default camera view.

## FR-03: Building System

Priority: MUST

Requirements:

- Support reusable building models.
- Support different building dimensions.
- Support different building heights.
- Support multiple building colors.
- Add windows and doors.
- Add roof details.
- Add balconies where appropriate.

Minimum Objects:

- 2 residential buildings.
- 2 commercial buildings.
- 1 office building.

## FR-04: Road System

Priority: MUST

Requirements:

- Create a main road.
- Create a secondary road.
- Create a four-way intersection.
- Add lane markings.
- Add sidewalks.
- Add road boundaries.
- Add pedestrian crossing markings.

The road system must use consistent world coordinates.

## FR-05: Vehicle System

Priority: MUST

Requirements:

- Create a reusable 3D car model.
- Support multiple vehicle colors.
- Add vehicle body geometry.
- Add windows.
- Add headlights and taillights.
- Add four rotating wheels.
- Support configurable vehicle speed.
- Support vehicle movement.
- Support vehicle direction changes.
- Support multiple vehicle instances.

Minimum: 3 animated vehicles.

## FR-06: Traffic Management

Priority: MUST

Requirements:

- Create traffic signal objects.
- Support RED, YELLOW and GREEN states.
- Implement automatic traffic signal timing.
- Implement manual traffic signal control.
- Control vehicle movement based on signal state.
- Prevent conflicting traffic directions from receiving green signals simultaneously.
- Provide basic vehicle spacing.

Expected Result:

Vehicles stop at red signals and continue when the appropriate signal turns green.

## FR-07: Animation System

Priority: MUST

Requirements:

- Use delta-time-based updates.
- Animate vehicle movement.
- Animate wheel rotation.
- Support pause and resume.
- Support simulation reset.
- Keep animation independent of rendering frequency.

Optional:

- Animated clouds.
- Gradual sun movement.
- Animated pedestrians.

## FR-08: Camera System

Priority: MUST

Requirements:

- Implement a perspective camera.
- Support forward and backward movement.
- Support left and right movement.
- Support camera rotation.
- Support zoom in and zoom out.
- Support front view.
- Support top view.
- Support isometric view.
- Prevent the camera from moving below ground level.

## FR-09: Lighting System

Priority: MUST

Requirements:

- Enable OpenGL lighting.
- Configure ambient light.
- Configure diffuse light.
- Configure specular light.
- Use directional sunlight.
- Use appropriate material properties.
- Support nighttime street illumination.
- Support illuminated building windows.

## FR-10: Day/Night System

Priority: MUST

Requirements:

- Support DAY mode.
- Support NIGHT mode.
- Change sky color.
- Change ambient lighting.
- Change sunlight intensity.
- Enable nighttime street lights.
- Enable nighttime building window illumination.

SHOULD:

Support gradual transition between day and night.

## FR-11: User Interaction

Priority: MUST

Requirements:

- Keyboard-based navigation.
- Simulation start and pause.
- Simulation reset.
- Camera preset selection.
- Day/night switching.
- Manual traffic control.
- Vehicle speed control.

## FR-12: HUD

Priority: SHOULD

Display:

- Project title.
- Current environment mode.
- Simulation status.
- Vehicle count.
- Traffic signal status.
- Camera mode.
- Keyboard shortcut information.

---

# 5. Scene and Environment Design

## 5.1 World Coordinate System

The application will use the following coordinate convention:

- X-axis: Horizontal movement.
- Y-axis: Vertical movement.
- Z-axis: Depth and forward/backward movement.
- Ground plane: XZ plane.
- Ground height: Y = 0.

All team members must follow the same coordinate convention.

## 5.2 World Dimensions

Initial recommended dimensions:

| Element | Specification |
|---|---|
| City Area | 120 × 120 units |
| Main Road Width | 12 units |
| Secondary Road Width | 12 units |
| Intersection | Center of city |
| Building Width | 8–12 units |
| Building Depth | 8–12 units |
| Building Height | 8–25 units |
| Park Area | 25 × 20 units |
| Vehicle Length | Approximately 4 units |
| Vehicle Width | Approximately 2 units |

These values are initial design specifications and can be adjusted during implementation.

## 5.3 City Layout

The city will contain five major areas:

### Zone A: Central Road

- Main road.
- Secondary road.
- Four-way intersection.
- Lane markings.
- Traffic signals.

### Zone B: Commercial Area

- Office building.
- Shops.
- Commercial structures.
- Parking area.

### Zone C: Residential Area

- Apartment buildings.
- Residential houses.
- Roadside vegetation.

### Zone D: Green Area

- Public park.
- Trees.
- Grass.
- Benches.
- Walking paths.

### Zone E: Urban Infrastructure

- Street lights.
- Road signs.
- Traffic poles.
- Sidewalks.
- Pedestrian crossings.

## 5.4 Environment Rendering Order

1. Sky.
2. Ground.
3. Roads.
4. Sidewalks.
5. Buildings.
6. Trees and vegetation.
7. Street lights.
8. Road signs.
9. Traffic signals.
10. Vehicles.

---

# 6. 3D Object Modeling Specifications

## 6.1 Modeling Approach

The project will use primitive-based 3D modeling.

Permitted geometry:

- Cubes.
- Cuboids.
- Spheres.
- Cylinders.
- Cones.
- Quads.
- Triangles.
- Custom vertex-based geometry.

OpenGL Fixed Pipeline functions will be used for geometric transformations and rendering.

## 6.2 Building Modeling

Each building should contain:

1. Main structure.
2. Walls.
3. Windows.
4. Door.
5. Roof.
6. Optional balconies.
7. Optional entrance details.

The Building class must support:

- Position.
- Width.
- Height.
- Depth.
- Main color.
- Window color.
- Building type.

Building models must be reusable.

## 6.3 Vehicle Modeling

Each vehicle should contain:

1. Main body.
2. Front section.
3. Rear section.
4. Windshield.
5. Side windows.
6. Four wheels.
7. Headlights.
8. Taillights.

Wheel rotation must depend on distance travelled.

## 6.4 Tree Modeling

Tree geometry:

- Cylinder trunk.
- Sphere or cone foliage.
- Adjustable scale.
- Adjustable position.

## 6.5 Street Light Modeling

Street light geometry:

- Vertical pole.
- Horizontal arm.
- Lamp housing.
- Light source representation.

The visible lamp should change appearance between day and night modes.

## 6.6 Road Modeling

Road geometry must include:

- Asphalt surface.
- Lane markings.
- Intersection markings.
- Road edges.
- Sidewalk surfaces.
- Pedestrian crossing markings.

---

# 7. Vehicle and Traffic Simulation

## 7.1 Vehicle Architecture

Use an abstract Vehicle base class and a Car derived class.

Vehicle properties:

- Position.
- Speed.
- Direction.
- Movement state.
- Wheel rotation.
- Current route.
- Current waypoint.

## 7.2 Vehicle Movement

Vehicles will follow predefined waypoint routes.

A route consists of an ordered collection of world coordinates.

Example:

```text
Waypoint 1 → Waypoint 2
                  ↓
Waypoint 4 ← Waypoint 3
```

Vehicles will move toward the current target waypoint.

When a vehicle reaches a waypoint, it will continue to the next waypoint.

## 7.3 Movement Formula

For constant speed:

Distance:

d = speed × deltaTime

Position:

newPosition = oldPosition + direction × distance

The vehicle's direction should be normalized before movement.

## 7.4 Wheel Rotation

Wheel rotation must be calculated using distance travelled.

theta = distance / wheelRadius

Convert the resulting angle to degrees for OpenGL rotation.

## 7.5 Traffic Signal States

The traffic controller must support:

- RED
- YELLOW
- GREEN

## 7.6 Traffic Signal Timing

Initial timing:

| State | Duration |
|---|---:|
| North-South Green | 10 seconds |
| North-South Yellow | 3 seconds |
| East-West Green | 10 seconds |
| East-West Yellow | 3 seconds |

Timing must be configurable.

## 7.7 Traffic State Machine

```text
North-South GREEN
        |
        v
North-South YELLOW
        |
        v
East-West GREEN
        |
        v
East-West YELLOW
        |
        v
North-South GREEN
```

The controller must never allow conflicting directions to be green simultaneously.

## 7.8 Vehicle Stopping Logic

Each vehicle must check:

1. Current route direction.
2. Traffic signal controlling that direction.
3. Distance to stop line.
4. Whether the vehicle ahead is too close.

If the signal is RED or the vehicle ahead is too close, the vehicle must stop.

If the signal becomes GREEN and the route is clear, the vehicle may continue.

Vehicles must not stop at arbitrary distances; define a consistent stop line for each direction.

## 7.9 Basic Vehicle Spacing

The system must maintain a minimum safe distance between vehicles traveling along the same lane.

Advanced collision physics is not required.

---

# 8. Animation System

## 8.1 Animation Architecture

All simulation animation must be handled by a central AnimationSystem or Simulation update process.

Rendering functions must not directly modify simulation positions.

## 8.2 Delta Time

The application must calculate elapsed time between updates.

All movement and timed transitions must use delta time.

This ensures animation speed does not depend on the computer's frame rate.

## 8.3 Pause and Resume

When the simulation is paused:

- Vehicle movement stops.
- Wheel rotation stops.
- Automatic traffic timing stops.
- Animated environmental elements stop.

Camera movement and interface controls may remain available.

## 8.4 Reset

Reset must restore:

- Initial vehicle positions.
- Initial vehicle speeds.
- Initial wheel rotation.
- Initial traffic states.
- Initial signal timers.
- Default simulation mode.

The camera should return to its initial position.

---

# 9. Camera and Navigation

## 9.1 Camera Modes

The system will provide:

1. Front View.
2. Top View.
3. Isometric View.
4. Free Camera.

## 9.2 Camera Movement

Camera operations:

- Forward.
- Backward.
- Left.
- Right.
- Rotate left.
- Rotate right.
- Zoom in.
- Zoom out.

## 9.3 Camera Implementation

Use:

- `gluPerspective()` for perspective projection.
- `gluLookAt()` for view positioning.
- OpenGL matrix operations for transformations.

## 9.4 Camera Constraints

- Camera must not go below the ground.
- Camera must remain within reasonable city boundaries.
- Zoom must have minimum and maximum limits.
- Camera orientation must avoid invalid up-vector configurations.

---

# 10. Lighting and Day/Night Environment

## 10.1 Lighting Model

Use OpenGL Fixed Pipeline lighting.

Supported components:

- Ambient.
- Diffuse.
- Specular.
- Directional light.

## 10.2 Day Mode

Day mode should include:

- Blue or natural sky color.
- Stronger directional sunlight.
- Moderate ambient lighting.
- Natural building colors.
- Disabled or dimmed street lights.

## 10.3 Night Mode

Night mode should include:

- Dark sky.
- Reduced ambient light.
- Weaker daylight.
- Brighter street lights.
- Illuminated building windows.
- Visible vehicle headlights and taillights.

## 10.4 Transition

A smooth transition is a SHOULD requirement.

If implemented, the transition should interpolate environmental light and color values over time.

## 10.5 Technical Limitations

OpenGL Fixed Pipeline does not provide modern physically based lighting.

The project will focus on convincing visual presentation using geometry, textures, material properties, and fixed-function lighting.

---

# 11. User Interface and Controls

## 11.1 Application Window

Recommended initial configuration:

- Width: 1280 pixels.
- Height: 800 pixels.
- Double Buffering: Enabled.
- Depth Buffer: Enabled.
- Window Title: Smart City 3D Simulation.

## 11.2 Keyboard Controls

| Key | Action |
|---|---|
| W | Move camera forward |
| S | Move camera backward |
| A | Move camera left |
| D | Move camera right |
| Q | Rotate camera left |
| E | Rotate camera right |
| + | Zoom in |
| - | Zoom out |
| 1 | Front view |
| 2 | Top view |
| 3 | Isometric view |
| N | Night mode |
| M | Day mode |
| P | Pause / Resume |
| R | Reset simulation |
| T | Change traffic signal manually |
| ESC | Exit application |

Arrow keys may optionally be used for camera navigation.

## 11.3 Mouse Controls

SHOULD:

- Mouse drag: Camera rotation.
- Mouse wheel: Zoom.
- Mouse click: Optional UI interaction.

Mouse support is not required for the first release.

## 11.4 HUD Requirements

The HUD must show:

- Application title.
- Current simulation status.
- Current environment mode.
- Active camera mode.
- Vehicle count.
- Traffic signal states.
- Available controls.

The HUD must use an orthographic projection.

---

# 12. Technical Architecture

## 12.1 Technology Stack

| Component | Technology |
|---|---|
| Programming Language | C++17 |
| Graphics API | OpenGL Fixed Pipeline |
| Window Toolkit | FreeGLUT |
| Utility Library | GLU |
| Build System | CMake |
| Compiler | MinGW GCC or MSVC |
| Editor | Visual Studio Code / Visual Studio |
| Version Control | Git |
| Repository | GitHub |
| Image Loading | stb_image (optional) |
| Math Library | GLM (optional) |

## 12.2 Technical Restrictions

The project must:

- Use OpenGL Fixed Pipeline.
- Use C++ classes and modular source files.
- Use GLUT/FreeGLUT callbacks.
- Use GLU for perspective and camera utilities.
- Use OpenGL depth testing.
- Use double buffering.
- Use OpenGL matrix stack operations.
- Use fixed-function lighting and material APIs.

The project must not use:

- Modern programmable shader pipelines.
- Vulkan.
- DirectX.
- Unity.
- Unreal Engine.
- Three.js.
- External game engines.
- Modern OpenGL-only rendering features.

Optional utility libraries are permitted only if they do not replace the required graphics approach.

## 12.3 Main Architecture Modules

### Core

Responsible for application lifecycle and scene management.

Components:

- Application.
- Scene.
- Renderer.
- Config.

### Environment

Responsible for static city objects.

Components:

- Ground.
- Road.
- Building.
- Tree.
- Sky.
- StreetLight.

### Vehicles

Responsible for vehicle modeling and movement.

Components:

- Vehicle.
- Car.
- VehicleManager.
- VehicleRoute.

### Traffic

Responsible for signal management.

Components:

- TrafficLight.
- TrafficController.

### Camera

Responsible for view transformation and navigation.

Components:

- Camera.

### Systems

Responsible for shared application systems.

Components:

- AnimationSystem.
- LightingSystem.
- InputManager.
- Simulation.

### UI

Responsible for on-screen information.

Components:

- HUD.

## 12.4 Application Lifecycle

```text
Application Start
       |
       v
Initialize GLUT
       |
       v
Create Window
       |
       v
Initialize OpenGL
       |
       v
Initialize Application Modules
       |
       v
Create City Scene
       |
       v
Register GLUT Callbacks
       |
       v
Start Main Loop
       |
       v
Update Simulation
       |
       v
Render Scene
       |
       v
Swap Buffers
       |
       v
Continue Until Exit
```

---

# 13. Detailed Class Design

## 13.1 Application

Responsibilities:

- Initialize application.
- Manage application state.
- Update simulation.
- Render the scene.
- Coordinate all modules.

Public interface:

```cpp
class Application {
public:
    void initialize(int argc, char** argv);
    void run();
    void update(float deltaTime);
    void render();
    void shutdown();

    static Application& getInstance();
};
```

## 13.2 Scene

Responsibilities:

- Create city objects.
- Manage environment objects.
- Render the city.
- Update scene-related systems.

Public interface:

```cpp
class Scene {
public:
    void initialize();
    void update(float deltaTime);
    void render();
    void reset();

    void renderEnvironment();
    void renderBuildings();
    void renderVehicles();
    void renderTrafficLights();
};
```

## 13.3 Renderer

Responsibilities:

- Reusable primitive rendering.
- Basic geometry drawing.
- Common text rendering utilities.

Public interface:

```cpp
class Renderer {
public:
    static void drawCube(
        float width,
        float height,
        float depth
    );

    static void drawSphere(
        float radius,
        int slices,
        int stacks
    );

    static void drawCylinder(
        float radius,
        float height,
        int slices
    );

    static void drawGround(
        float width,
        float depth
    );
};
```

## 13.4 Camera

Responsibilities:

- View transformation.
- Navigation.
- Camera presets.
- Zoom.

Public interface:

```cpp
class Camera {
public:
    void initialize();
    void applyView();

    void moveForward(float amount);
    void moveBackward(float amount);

    void moveLeft(float amount);
    void moveRight(float amount);

    void rotate(float angle);
    void zoom(float amount);

    void setFrontView();
    void setTopView();
    void setIsometricView();
};
```

## 13.5 Building

Responsibilities:

- Render building geometry.
- Render windows and doors.
- Support reusable building configuration.

Public interface:

```cpp
class Building {
public:
    void setPosition(float x, float y, float z);

    void setDimensions(
        float width,
        float height,
        float depth
    );

    void setColor(float r, float g, float b);

    void render();
};
```

## 13.6 Vehicle

Responsibilities:

- Store vehicle state.
- Handle movement.
- Store route information.
- Calculate wheel rotation.

Public interface:

```cpp
class Vehicle {
public:
    virtual ~Vehicle() = default;

    virtual void update(float deltaTime);

    virtual void render() = 0;

    void setSpeed(float speed);
    void setMoving(bool moving);

    float getX() const;
    float getY() const;
    float getZ() const;
};
```

## 13.7 Car

Responsibilities:

- Render car geometry.
- Render wheels.
- Animate wheels.
- Support vehicle colors.

Public interface:

```cpp
class Car : public Vehicle {
public:
    void update(float deltaTime) override;
    void render() override;

    void renderBody();
    void renderWindows();
    void renderWheels();

    void setColor(float r, float g, float b);
};
```

## 13.8 VehicleManager

Responsibilities:

- Store multiple vehicles.
- Update all vehicles.
- Render all vehicles.
- Reset vehicle states.

Public interface:

```cpp
class VehicleManager {
public:
    void addVehicle(
        std::unique_ptr<Vehicle> vehicle
    );

    void update(float deltaTime);
    void render();
    void reset();

    void setAllMoving(bool moving);
};
```

## 13.9 TrafficLight

Responsibilities:

- Store signal state.
- Render traffic signal.
- Change signal state.

Public interface:

```cpp
enum class SignalState {
    RED,
    YELLOW,
    GREEN
};

class TrafficLight {
public:
    void setState(SignalState state);

    SignalState getState() const;

    void render();
};
```

## 13.10 TrafficController

Responsibilities:

- Manage traffic phases.
- Maintain timers.
- Coordinate signals.
- Control traffic permissions.

Public interface:

```cpp
class TrafficController {
public:
    void initialize();
    void update(float deltaTime);
    void render();

    void setAutomaticMode(bool enabled);
    void changeSignal();

    SignalState getNorthSouthState() const;
    SignalState getEastWestState() const;
};
```

## 13.11 LightingSystem

Responsibilities:

- Configure OpenGL lights.
- Control environmental lighting.
- Manage day/night state.

Public interface:

```cpp
enum class EnvironmentMode {
    DAY,
    NIGHT
};

class LightingSystem {
public:
    void initialize();
    void applyLighting();

    void setDayMode();
    void setNightMode();

    void toggleMode();

    EnvironmentMode getMode() const;
};
```

## 13.12 InputManager

Responsibilities:

- Handle keyboard input.
- Handle special keys.
- Handle mouse input.
- Connect input events to simulation actions.

Public interface:

```cpp
class InputManager {
public:
    void handleKeyboard(
        unsigned char key,
        int x,
        int y
    );

    void handleSpecialKeys(
        int key,
        int x,
        int y
    );

    void handleMouse(
        int button,
        int state,
        int x,
        int y
    );
};
```

## 13.13 Simulation

Responsibilities:

- Manage simulation state.
- Update animation.
- Coordinate traffic and vehicles.
- Handle pause and reset.

Public interface:

```cpp
class Simulation {
public:
    void initialize();
    void update(float deltaTime);

    void start();
    void pause();
    void resume();
    void reset();

    bool isPaused() const;
};
```

## 13.14 HUD

Responsibilities:

- Render simulation information.
- Display status.
- Display controls.

Public interface:

```cpp
class HUD {
public:
    void render(int width, int height);

    void setVisible(bool visible);

    bool isVisible() const;
};
```

---

# 14. Data Structures and Algorithms

## 14.1 Waypoint

```cpp
struct Waypoint {
    float x;
    float z;
};
```

## 14.2 VehicleRoute

```cpp
class VehicleRoute {
public:
    void setRoute(
        const std::vector<Waypoint>& points
    );

    void update(float deltaTime);

    Waypoint getCurrentTarget() const;

    bool isFinished() const;
};
```

## 14.3 Traffic Phase

```cpp
enum class TrafficPhase {
    NORTH_SOUTH_GREEN,
    NORTH_SOUTH_YELLOW,
    EAST_WEST_GREEN,
    EAST_WEST_YELLOW
};
```

## 14.4 Simulation State

```cpp
enum class SimulationState {
    RUNNING,
    PAUSED
};
```

## 14.5 Vehicle Movement Algorithm

1. Read the current waypoint.
2. Calculate the direction vector.
3. Calculate distance to the target.
4. Check traffic permission if approaching an intersection.
5. Check vehicle spacing.
6. Calculate movement distance using delta time.
7. Update position.
8. Update vehicle direction.
9. Update wheel rotation.
10. Move to the next waypoint when the target is reached.

## 14.6 Vehicle Traffic Algorithm

```text
Check Current Vehicle Position
          |
          v
Approaching Intersection?
       /       \
     No         Yes
     |           |
     v           v
Continue      Check Signal
Movement          |
              /       \
            RED       GREEN
             |          |
             v          v
          Stop Car   Check Vehicle Ahead
                        |
                     Clear?
                    /     \
                  No       Yes
                  |         |
                  v         v
                Stop      Move
```

## 14.7 Day/Night Algorithm

1. Read current environment mode.
2. Set background sky color.
3. Configure ambient lighting.
4. Configure directional light.
5. Enable or disable street light illumination.
6. Change window illumination.
7. Update vehicle light appearance.

## 14.8 Camera Algorithm

1. Read keyboard input.
2. Calculate movement direction.
3. Update camera position.
4. Apply boundary constraints.
5. Update camera target.
6. Apply `gluLookAt()`.

---

# 15. Project Folder Structure

The project must follow a modular directory structure.

```text
SmartCity3D/
│
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── assets/
│   ├── textures/
│   │   ├── road/
│   │   ├── buildings/
│   │   ├── vehicles/
│   │   ├── ground/
│   │   └── environment/
│   │
│   └── models/
│
├── include/
│   ├── core/
│   │   ├── Application.h
│   │   ├── Scene.h
│   │   ├── Renderer.h
│   │   └── Config.h
│   │
│   ├── camera/
│   │   └── Camera.h
│   │
│   ├── environment/
│   │   ├── Ground.h
│   │   ├── Road.h
│   │   ├── Building.h
│   │   ├── Tree.h
│   │   ├── Sky.h
│   │   └── StreetLight.h
│   │
│   ├── vehicles/
│   │   ├── Vehicle.h
│   │   ├── Car.h
│   │   ├── VehicleManager.h
│   │   └── VehicleRoute.h
│   │
│   ├── traffic/
│   │   ├── TrafficLight.h
│   │   └── TrafficController.h
│   │
│   ├── systems/
│   │   ├── Simulation.h
│   │   ├── AnimationSystem.h
│   │   ├── LightingSystem.h
│   │   └── InputManager.h
│   │
│   └── ui/
│       └── HUD.h
│
├── src/
│   ├── main.cpp
│   ├── core/
│   ├── camera/
│   ├── environment/
│   ├── vehicles/
│   ├── traffic/
│   ├── systems/
│   └── ui/
│
├── third_party/
│   └── stb_image.h
│
├── docs/
│   ├── PRD.md
│   ├── architecture.md
│   ├── report.md
│   ├── presentation.md
│   └── screenshots/
│
└── tests/
    └── manual_test_cases.md
```

---

# 16. Development Environment and Setup

## 16.1 Required Software

- Windows 10 or Windows 11.
- C++17-compatible compiler.
- OpenGL-compatible graphics driver.
- FreeGLUT.
- GLU.
- CMake.
- Git.
- Visual Studio Code or Visual Studio.

## 16.2 Dependencies

Required:

- OpenGL.
- FreeGLUT.
- GLU.

Optional:

- GLM for mathematical operations.
- stb_image for image loading.

## 16.3 Build System

Use CMake.

Build commands:

```bash
cmake -S . -B build
cmake --build build --config Release
```

The CMake configuration must correctly locate OpenGL, GLU and FreeGLUT.

## 16.4 Development Rules

- Use C++17.
- Follow consistent naming conventions.
- Use header/source separation.
- Avoid unnecessary global variables.
- Use smart pointers where appropriate.
- Keep rendering and simulation updates separate.
- Avoid hardcoded values scattered throughout modules.
- Keep configuration values in Config.h.
- Document non-obvious algorithms.

---

# 17. Team Responsibilities

Team size: 4–5 Members.

## Member 1: Project Lead and Core Architecture

Responsibilities:

- Project initialization.
- CMake configuration.
- Application class.
- Scene management.
- Rendering pipeline.
- Module integration.
- Final debugging.

Deliverables:

- Working project foundation.
- Core classes.
- Integrated executable.

## Member 2: City Environment and Architecture

Responsibilities:

- Ground.
- Roads.
- Intersections.
- Buildings.
- Windows and doors.
- Trees.
- Park.
- Sidewalks.

Deliverables:

- Complete static city environment.

## Member 3: Vehicle Modeling and Animation

Responsibilities:

- Vehicle base class.
- Car models.
- Wheels.
- Wheel rotation.
- Vehicle movement.
- Waypoint routes.
- Vehicle manager.

Deliverables:

- Multiple animated vehicles.

## Member 4: Traffic Simulation

Responsibilities:

- Traffic light models.
- Traffic signal states.
- Traffic controller.
- Signal timing.
- Vehicle stop/go logic.
- Basic vehicle spacing.

Deliverables:

- Working traffic simulation.

## Member 5: Camera, Lighting, HUD and Documentation

Responsibilities:

- Camera navigation.
- Camera presets.
- Day/night mode.
- Lighting configuration.
- Street light illumination.
- HUD.
- Testing.
- Documentation and screenshots.

Deliverables:

- Interactive camera and environment systems.
- Final documentation.

If the team has four members, distribute documentation and integration support between Members 1 and 2.

## 17.1 Collaboration Rules

- Use GitHub.
- Maintain a shared develop branch.
- Create individual feature branches.
- Use pull requests for integration.
- Do not modify another module's public interfaces without discussion.
- Follow the common coordinate system.
- Test each module before merging.
- Integrate modules regularly.

---

# 18. Development Roadmap

Estimated development duration: 3 weeks.

## Week 1: Foundation and Environment

Tasks:

- Set up development environment.
- Configure CMake.
- Initialize GLUT.
- Create application architecture.
- Implement coordinate system.
- Implement ground.
- Implement roads.
- Implement intersection.
- Implement buildings.
- Implement trees and street lights.

Milestone 1: Static 3D City.

Deliverable:

A working 3D city with a camera and environment objects.

## Week 2: Vehicles and Simulation

Tasks:

- Implement vehicle base class.
- Implement car model.
- Implement wheel animation.
- Implement waypoint navigation.
- Add multiple vehicles.
- Implement traffic signals.
- Implement traffic controller.
- Implement vehicle stop/go logic.

Milestone 2: Animated Traffic Simulation.

Deliverable:

Vehicles moving through the city with functioning traffic signals.

## Week 3: Interaction and Finalization

Tasks:

- Implement camera navigation.
- Implement camera presets.
- Implement lighting.
- Implement day/night mode.
- Implement HUD.
- Implement pause and reset.
- Test all modules.
- Fix rendering issues.
- Prepare screenshots.
- Prepare report.
- Prepare presentation.

Milestone 3: Final Smart City 3D Simulation.

Deliverable:

Complete interactive project and university submission materials.

---

# 19. Non-Functional Requirements

## 19.1 Performance

- Target approximately 30 FPS or better on a typical compatible university/laptop computer.
- Avoid unnecessary geometry.
- Avoid repeated expensive calculations inside rendering loops.
- Use efficient object reuse.
- Limit texture resolution.
- Avoid excessive OpenGL state changes.

The target is a development goal, not a guaranteed performance benchmark.

## 19.2 Reliability

- The application must start without crashing.
- Invalid input must not crash the application.
- Reset must restore valid initial simulation states.
- Traffic signals must never produce conflicting green phases.
- All required assets must load or provide a fallback.

## 19.3 Usability

- Controls must be easy to understand.
- HUD must display important status information.
- Camera navigation must be intuitive.
- Simulation must be easy to start and reset.

## 19.4 Maintainability

- Follow modular OOP design.
- Separate headers and source files.
- Use meaningful class and function names.
- Maintain consistent interfaces.
- Avoid unnecessary code duplication.

## 19.5 Compatibility

- Target Windows 10/11.
- Support compatible OpenGL drivers.
- Support a C++17 compiler.
- Ensure FreeGLUT and GLU dependencies are available.

---

# 20. Testing and Acceptance Criteria

## 20.1 Functional Test Cases

| ID | Test | Expected Result |
|---|---|---|
| TC-01 | Launch application | Window opens successfully |
| TC-02 | Render city | All main objects appear |
| TC-03 | Camera movement | Camera moves correctly |
| TC-04 | Camera presets | All views work |
| TC-05 | Vehicle movement | Vehicles follow routes |
| TC-06 | Wheel animation | Wheels rotate |
| TC-07 | Red signal | Vehicles stop |
| TC-08 | Green signal | Vehicles move |
| TC-09 | Yellow signal | Safe transition occurs |
| TC-10 | Day mode | Day lighting appears |
| TC-11 | Night mode | Night lighting appears |
| TC-12 | Pause | Simulation stops |
| TC-13 | Resume | Simulation continues |
| TC-14 | Reset | Initial state restored |
| TC-15 | HUD | Status is visible |
| TC-16 | Window resize | Projection updates correctly |

## 20.2 Acceptance Criteria

The project cannot be considered complete unless:

- [ ] Application compiles successfully.
- [ ] Application runs without major errors.
- [ ] City environment is complete.
- [ ] At least five buildings are visible.
- [ ] Roads and intersection are implemented.
- [ ] At least three vehicles are animated.
- [ ] Wheel rotation works.
- [ ] Traffic signals work.
- [ ] Vehicles respond to traffic signals.
- [ ] Camera navigation works.
- [ ] Front, top and isometric views work.
- [ ] Day/night modes work.
- [ ] Street lights respond to environment mode.
- [ ] Pause and resume work.
- [ ] Reset works.
- [ ] HUD displays simulation information.
- [ ] Project report and screenshots are prepared.

## 20.3 Testing Strategy

Testing will be performed in three stages:

**Module Testing**

Each team member tests their individual module.

**Integration Testing**

The team integrates all modules and verifies their interactions.

**Final System Testing**

The complete application is tested against all acceptance criteria.

---

# 21. Documentation and Submission Requirements

## 21.1 Required Deliverables

1. Complete C++ source code.
2. CMake build configuration.
3. Executable application.
4. Required texture assets.
5. Project README.
6. PRD document.
7. System architecture diagram.
8. Class design documentation.
9. Project report.
10. Presentation slides.
11. Screenshots.
12. Demonstration video.
13. Team contribution details.

## 21.2 Project Report Structure

Chapter 1: Introduction

Chapter 2: Objectives and Scope

Chapter 3: Tools and Technologies

Chapter 4: System Architecture

Chapter 5: 3D Modeling Techniques

Chapter 6: OpenGL Transformations and Rendering

Chapter 7: Vehicle Animation

Chapter 8: Traffic Management System

Chapter 9: Camera and Lighting

Chapter 10: Results and Screenshots

Chapter 11: Testing and Limitations

Chapter 12: Future Improvements

Chapter 13: Conclusion

## 21.3 Presentation Structure

Recommended 10 slides:

1. Project Introduction.
2. Problem Statement and Objectives.
3. Technologies Used.
4. System Architecture.
5. 3D Environment.
6. Vehicle Modeling and Animation.
7. Traffic Signal Simulation.
8. Camera and Lighting.
9. Live Demonstration.
10. Conclusion and Future Scope.

---

# 22. Risk Management

| Risk | Impact | Mitigation |
|---|---|---|
| OpenGL setup problems | High | Verify dependencies first |
| Module integration conflicts | High | Shared interfaces and Git |
| Complex building modeling | Medium | Use reusable geometry |
| Vehicle movement bugs | High | Test waypoint system independently |
| Incorrect traffic logic | High | Use finite state machine |
| Lighting issues | Medium | Test fixed pipeline lighting early |
| Performance problems | Medium | Reduce geometry and optimize rendering |
| Insufficient development time | High | Prioritize Must Have features |
| Texture loading problems | Medium | Add fallback materials |

## 22.1 Scope Risk

The team must avoid turning this laboratory project into a full commercial city simulator.

The goal is to demonstrate graphics concepts through a functional 3D application.

---

# 23. Future Enhancements

These are not required in Version 1.0.

Potential future features:

- Animated pedestrians.
- Pedestrian crossing signals.
- Emergency ambulance.
- Police and fire vehicles.
- Rain and fog.
- Animated clouds.
- Sun movement.
- More buildings.
- Parking simulation.
- More complex road networks.
- Vehicle types such as buses and trucks.
- Traffic density control.
- Basic road collision detection.
- More camera presets.

Future features should only be implemented after all Version 1.0 requirements are completed.

---

# 24. AI Implementation Guidelines

This section defines how AI coding agents should implement the project.

## 24.1 General Instructions

You are a senior C++ and OpenGL Fixed Pipeline developer.

Your task is to develop Smart City 3D Simulation based on this PRD.

Follow these rules:

1. Use C++17.
2. Use OpenGL Fixed Pipeline.
3. Use FreeGLUT and GLU.
4. Use modular OOP architecture.
5. Follow the defined folder structure.
6. Keep all public interfaces consistent.
7. Use delta-time-based animation.
8. Separate rendering from simulation updates.
9. Use OpenGL matrix stack correctly.
10. Use proper depth testing and double buffering.
11. Use fixed-function lighting and materials.
12. Avoid modern shader-based rendering.
13. Avoid unnecessary dependencies.
14. Keep the implementation suitable for a medium-level university laboratory project.
15. Do not implement out-of-scope features without approval.

## 24.2 Development Workflow

Implement the project in the following sequence:

Phase 1: Project initialization.

Phase 2: Core architecture.

Phase 3: Static city environment.

Phase 4: 3D buildings and objects.

Phase 5: Vehicle modeling.

Phase 6: Vehicle animation.

Phase 7: Traffic management.

Phase 8: Camera system.

Phase 9: Lighting and day/night.

Phase 10: HUD and interaction.

Phase 11: Integration and testing.

Phase 12: Documentation.

## 24.3 Rules for AI Coding

Before changing code:

- Inspect the existing project.
- Understand the existing architecture.
- Identify affected modules.
- Check existing interfaces.
- Avoid unnecessary rewrites.

After changing code:

- Check header/source consistency.
- Check compilation.
- Fix errors.
- Explain modified files.
- Explain how to test the changes.
- Report any remaining limitations.

Do not claim that a feature works unless it has been implemented and tested.

## 24.4 Visual Quality Guidelines

The application should resemble a small modern urban environment.

Visual priorities:

1. Correct object proportions.
2. Realistic building facades.
3. Proper road markings.
4. Natural environment colors.
5. Consistent lighting.
6. Smooth camera movement.
7. Clear traffic signals.
8. Smooth vehicle animation.

Do not prioritize visual complexity over correct functionality.

## 24.5 Completion Definition

The project is complete when all MUST requirements pass their acceptance tests and the final application can be built from a clean CMake configuration.

---

# 25. Final Project Summary

Smart City 3D Simulation will be an interactive 3D urban environment developed using C++17, OpenGL Fixed Pipeline, FreeGLUT and GLU.

The project will demonstrate:

- 3D Geometric Modeling.
- Translation.
- Rotation.
- Scaling.
- Perspective Projection.
- Camera Transformation.
- Depth Testing.
- Lighting.
- Material Properties.
- Animation.
- Keyboard Interaction.
- Traffic Signal State Management.
- Object-Oriented Programming.

The project will be developed by a team of 4–5 members over an estimated three-week period.

**Final Version 1.0 Target:**

A realistic-looking, interactive 3D smart city with buildings, roads, animated vehicles, traffic signals, camera navigation and day/night environmental lighting.

**End of PRD — Version 1.0**