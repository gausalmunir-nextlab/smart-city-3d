#pragma once

#include "systems/AnimationSystem.h"

class TrafficController;
class VehicleManager;

enum class SimulationState {
    RUNNING,
    PAUSED
};

// Simulation state and pause / resume / reset (PRD 13.13). While paused no
// vehicle, wheel, signal timer or animated environment element advances.
class Simulation {
public:
    void initialize(TrafficController* traffic, VehicleManager* vehicles);
    void update(float deltaTime);

    void start();
    void pause();
    void resume();
    void togglePause();
    void reset();

    bool isPaused() const { return state_ == SimulationState::PAUSED; }
    SimulationState getState() const { return state_; }
    float getSimulationTime() const { return simTime_; }

private:
    TrafficController* traffic_ = nullptr;
    VehicleManager* vehicles_ = nullptr;
    AnimationSystem animation_;
    SimulationState state_ = SimulationState::RUNNING;
    float simTime_ = 0.0f;
};
