#include "traffic/TrafficController.h"

#include "core/Config.h"

void TrafficController::initialize() {
    lights_[0] = TrafficLight(Vec3(0.0f, 0.0f, 1.0f));    // southbound (from the north)
    lights_[1] = TrafficLight(Vec3(0.0f, 0.0f, -1.0f));   // northbound (from the south)
    lights_[2] = TrafficLight(Vec3(1.0f, 0.0f, 0.0f));    // eastbound (from the west)
    lights_[3] = TrafficLight(Vec3(-1.0f, 0.0f, 0.0f));   // westbound (from the east)
    reset();
}

void TrafficController::reset() {
    phase_ = TrafficPhase::NORTH_SOUTH_GREEN;
    timer_ = 0.0f;
    automatic_ = true;
    syncLights();
}

void TrafficController::update(float deltaTime) {
    if (!automatic_) return;
    timer_ += deltaTime;
    // A while-loop keeps timing correct even after a long frame.
    while (timer_ >= getPhaseDuration(phase_)) {
        timer_ -= getPhaseDuration(phase_);
        advancePhase();
    }
}

void TrafficController::changeSignal() {
    advancePhase();
    timer_ = 0.0f;
}

void TrafficController::advancePhase() {
    switch (phase_) {
        case TrafficPhase::NORTH_SOUTH_GREEN: phase_ = TrafficPhase::NORTH_SOUTH_YELLOW; break;
        case TrafficPhase::NORTH_SOUTH_YELLOW: phase_ = TrafficPhase::EAST_WEST_GREEN; break;
        case TrafficPhase::EAST_WEST_GREEN: phase_ = TrafficPhase::EAST_WEST_YELLOW; break;
        case TrafficPhase::EAST_WEST_YELLOW: phase_ = TrafficPhase::NORTH_SOUTH_GREEN; break;
    }
    syncLights();
}

void TrafficController::syncLights() {
    const SignalState ns = getNorthSouthState();
    const SignalState ew = getEastWestState();
    lights_[0].setState(ns);
    lights_[1].setState(ns);
    lights_[2].setState(ew);
    lights_[3].setState(ew);
}

SignalState TrafficController::getNorthSouthState() const {
    switch (phase_) {
        case TrafficPhase::NORTH_SOUTH_GREEN: return SignalState::GREEN;
        case TrafficPhase::NORTH_SOUTH_YELLOW: return SignalState::YELLOW;
        default: return SignalState::RED;
    }
}

SignalState TrafficController::getEastWestState() const {
    switch (phase_) {
        case TrafficPhase::EAST_WEST_GREEN: return SignalState::GREEN;
        case TrafficPhase::EAST_WEST_YELLOW: return SignalState::YELLOW;
        default: return SignalState::RED;
    }
}

SignalState TrafficController::getState(TrafficAxis axis) const {
    return axis == TrafficAxis::NORTH_SOUTH ? getNorthSouthState() : getEastWestState();
}

float TrafficController::getTimeRemaining() const {
    const float r = getPhaseDuration(phase_) - timer_;
    return r > 0.0f ? r : 0.0f;
}

float TrafficController::getPhaseDuration(TrafficPhase phase) {
    switch (phase) {
        case TrafficPhase::NORTH_SOUTH_GREEN: return Config::NS_GREEN_TIME;
        case TrafficPhase::NORTH_SOUTH_YELLOW: return Config::NS_YELLOW_TIME;
        case TrafficPhase::EAST_WEST_GREEN: return Config::EW_GREEN_TIME;
        case TrafficPhase::EAST_WEST_YELLOW: return Config::EW_YELLOW_TIME;
    }
    return 1.0f;
}

const char* TrafficController::getPhaseName(TrafficPhase phase) {
    switch (phase) {
        case TrafficPhase::NORTH_SOUTH_GREEN: return "NS GREEN";
        case TrafficPhase::NORTH_SOUTH_YELLOW: return "NS YELLOW";
        case TrafficPhase::EAST_WEST_GREEN: return "EW GREEN";
        case TrafficPhase::EAST_WEST_YELLOW: return "EW YELLOW";
    }
    return "?";
}

void TrafficController::render() const {
    for (const auto& light : lights_) light.render();
}
