#pragma once

#include "core/MathUtils.h"

enum class SignalState {
    RED,
    YELLOW,
    GREEN
};

const char* signalStateName(SignalState state);

// Mast-arm traffic signal (PRD 13.9). It stands on the right-hand corner of
// one approach, its arm reaching over the incoming lane, the signal head
// facing the approaching traffic.
class TrafficLight {
public:
    TrafficLight() = default;
    // approachDir: unit direction of travel of the traffic this light controls.
    explicit TrafficLight(const Vec3& approachDir);

    void setState(SignalState state) { state_ = state; }
    SignalState getState() const { return state_; }

    void render() const;

private:
    void renderLamp(float y, const Color& onColor, bool on) const;

    Vec3 approachDir_{0.0f, 0.0f, 1.0f};
    Vec3 polePosition_;
    float yawDeg_ = 0.0f;
    SignalState state_ = SignalState::RED;
};
