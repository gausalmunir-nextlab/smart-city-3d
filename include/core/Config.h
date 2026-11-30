#pragma once

// ---------------------------------------------------------------------------
// Central configuration for Smart City 3D Simulation.
//
// World convention (PRD 5.1):
//   X = east (+) / west (-), Y = up, Z = south (+) / north (-).
//   Ground is the XZ plane at Y = 0. The intersection is at the origin.
//   Traffic drives on the right-hand side of the road.
// ---------------------------------------------------------------------------
namespace Config {

// ----- Window --------------------------------------------------------------
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 800;
constexpr const char* WINDOW_TITLE = "Smart City 3D Simulation";

// ----- Timing --------------------------------------------------------------
constexpr float MAX_DELTA_TIME = 0.1f;   // clamp large frame gaps (seconds)

// ----- World dimensions ----------------------------------------------------
constexpr float CITY_HALF_SIZE = 60.0f;        // city spans [-60, 60] on X and Z
constexpr float GROUND_HALF_SIZE = 140.0f;     // grass extends past the city
constexpr float ROAD_WIDTH = 12.0f;
constexpr float ROAD_HALF_WIDTH = ROAD_WIDTH * 0.5f;
constexpr float ROAD_LENGTH_HALF = 90.0f;      // roads run off past the city edge
constexpr float SIDEWALK_WIDTH = 3.0f;
constexpr float SIDEWALK_HEIGHT = 0.15f;
constexpr float CURB_WIDTH = 0.25f;
constexpr float LANE_OFFSET = 3.0f;            // lane center distance from road center
constexpr float BLOCK_START = ROAD_HALF_WIDTH + SIDEWALK_WIDTH;   // 9: where lots begin

// Surface heights (small offsets prevent z-fighting)
constexpr float ROAD_Y = 0.03f;
constexpr float MARKING_Y = 0.06f;

// ----- Intersection / traffic ---------------------------------------------
constexpr float CROSSWALK_INNER = ROAD_HALF_WIDTH + 0.5f;   // 6.5
constexpr float CROSSWALK_OUTER = CROSSWALK_INNER + 3.0f;   // 9.5
constexpr float STOP_LINE_DIST = CROSSWALK_OUTER + 0.8f;    // stop line distance from center
constexpr float STOP_DETECT_RANGE = 22.0f;    // start reacting to a signal within this range
constexpr float YELLOW_COMMIT_DIST = 3.0f;    // closer than this on yellow -> keep going

constexpr float NS_GREEN_TIME = 10.0f;
constexpr float NS_YELLOW_TIME = 3.0f;
constexpr float EW_GREEN_TIME = 10.0f;
constexpr float EW_YELLOW_TIME = 3.0f;

// ----- Vehicles ------------------------------------------------------------
constexpr float CAR_LENGTH = 4.0f;
constexpr float CAR_WIDTH = 2.0f;
constexpr float CAR_DEFAULT_SPEED = 9.0f;      // units / second
constexpr float CAR_ACCELERATION = 6.0f;       // units / second^2
constexpr float CAR_BRAKING = 14.0f;           // units / second^2
constexpr float WHEEL_RADIUS = 0.42f;
constexpr float WHEEL_WIDTH = 0.32f;
constexpr float SAFE_GAP = 6.5f;               // center-to-center minimum distance
constexpr float SAME_LANE_TOLERANCE = 1.6f;    // lateral offset still considered "same lane"
constexpr float ROUTE_EXTENT = 82.0f;          // routes start/end beyond the city edge
constexpr float TURN_RATE_DEG = 220.0f;        // max heading change per second (visual)

constexpr float SPEED_MULT_MIN = 0.25f;
constexpr float SPEED_MULT_MAX = 3.0f;
constexpr float SPEED_MULT_STEP = 0.25f;

// ----- Camera --------------------------------------------------------------
constexpr float CAMERA_MOVE_SPEED = 30.0f;     // units per second while key held
constexpr float CAMERA_KEY_STEP = 1.5f;        // units per key press
constexpr float CAMERA_ROTATE_STEP = 3.0f;     // degrees per key press
constexpr float CAMERA_MOUSE_SENSITIVITY = 0.25f;
constexpr float CAMERA_MIN_Y = 1.5f;
constexpr float CAMERA_MAX_Y = 180.0f;
constexpr float CAMERA_BOUNDS = 100.0f;
constexpr float CAMERA_MIN_PITCH = -89.0f;
constexpr float CAMERA_MAX_PITCH = 89.0f;
constexpr float FOV_DEFAULT = 55.0f;
constexpr float FOV_MIN = 20.0f;
constexpr float FOV_MAX = 80.0f;
constexpr float FOV_STEP = 3.0f;
constexpr float NEAR_PLANE = 0.5f;
constexpr float FAR_PLANE = 600.0f;

// ----- Lighting / environment ---------------------------------------------
constexpr float DAY_NIGHT_TRANSITION_TIME = 2.0f;   // seconds for a full fade
constexpr int MAX_STREET_GL_LIGHTS = 4;              // GL_LIGHT1..GL_LIGHT4
constexpr float STREET_LIGHT_HEIGHT = 6.5f;

}  // namespace Config
