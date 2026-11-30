#pragma once

#include <vector>

#include "core/MathUtils.h"

enum class EnvironmentMode {
    DAY,
    NIGHT
};

// Fixed-function lighting: directional sun/moon (GL_LIGHT0), a few point
// lights for street lamps (GL_LIGHT1..4), global ambient and distance fog.
// Day/night changes are interpolated over Config::DAY_NIGHT_TRANSITION_TIME.
class LightingSystem {
public:
    void initialize();
    void update(float deltaTime);
    // Must be called after the camera view matrix is applied so light
    // positions are transformed into eye space correctly.
    void applyLighting();

    void setDayMode();
    void setNightMode();
    void toggleMode();
    void reset();
    // Skip the gradual transition and jump straight to the target mode.
    void snapToTarget() { blend_ = (mode_ == EnvironmentMode::NIGHT) ? 1.0f : 0.0f; }

    EnvironmentMode getMode() const { return mode_; }
    // 0 = day, 1 = night, values in between during a transition.
    float getNightFactor() const { return blend_; }
    bool isTransitioning() const;

    Color getSkyTopColor() const;
    Color getSkyHorizonColor() const;
    Vec3 getSunDirection() const;

    // World positions of the street lamps closest to the city center;
    // up to Config::MAX_STREET_GL_LIGHTS become real GL point lights.
    void setStreetLampPositions(const std::vector<Vec3>& positions);

private:
    EnvironmentMode mode_ = EnvironmentMode::DAY;
    float blend_ = 0.0f;
    std::vector<Vec3> lampPositions_;
};
