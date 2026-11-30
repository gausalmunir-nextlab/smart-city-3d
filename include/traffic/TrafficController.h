#pragma once

#include <array>

#include "traffic/TrafficLight.h"

enum class TrafficPhase {
    NORTH_SOUTH_GREEN,
    NORTH_SOUTH_YELLOW,
    EAST_WEST_GREEN,
    EAST_WEST_YELLOW
};

enum class TrafficAxis {
    NORTH_SOUTH,
    EAST_WEST
};

// Four-phase finite state machine (PRD 7.7):
//   NS GREEN -> NS YELLOW -> EW GREEN -> EW YELLOW -> NS GREEN ...
// Signal states for each axis are *derived* from the single current phase,
// so both axes can never be green at the same time.
class TrafficController {
public:
    void initialize();
    void update(float deltaTime);
    void render() const;
    void reset();

    void setAutomaticMode(bool enabled) { automatic_ = enabled; }
    bool isAutomaticMode() const { return automatic_; }
    // Manual change: advance to the next phase (green always passes through yellow).
    void changeSignal();

    SignalState getNorthSouthState() const;
    SignalState getEastWestState() const;
    SignalState getState(TrafficAxis axis) const;
    TrafficPhase getPhase() const { return phase_; }
    float getTimeRemaining() const;
    static float getPhaseDuration(TrafficPhase phase);
    static const char* getPhaseName(TrafficPhase phase);

private:
    void advancePhase();
    void syncLights();

    TrafficPhase phase_ = TrafficPhase::NORTH_SOUTH_GREEN;
    float timer_ = 0.0f;
    bool automatic_ = true;
    // 0: southbound, 1: northbound, 2: eastbound, 3: westbound approaches
    std::array<TrafficLight, 4> lights_;
};
