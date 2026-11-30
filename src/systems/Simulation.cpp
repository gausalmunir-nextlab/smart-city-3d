#include "systems/Simulation.h"

#include "traffic/TrafficController.h"
#include "vehicles/VehicleManager.h"

void Simulation::initialize(TrafficController* traffic, VehicleManager* vehicles) {
    traffic_ = traffic;
    vehicles_ = vehicles;
    state_ = SimulationState::RUNNING;
    simTime_ = 0.0f;
}

void Simulation::update(float deltaTime) {
    if (state_ == SimulationState::PAUSED || !traffic_ || !vehicles_) return;
    simTime_ += deltaTime;
    animation_.update(deltaTime, *traffic_, *vehicles_);
}

void Simulation::start() { state_ = SimulationState::RUNNING; }

void Simulation::pause() { state_ = SimulationState::PAUSED; }

void Simulation::resume() { state_ = SimulationState::RUNNING; }

void Simulation::togglePause() { isPaused() ? resume() : pause(); }

void Simulation::reset() {
    if (traffic_) traffic_->reset();
    if (vehicles_) vehicles_->reset();
    simTime_ = 0.0f;
    state_ = SimulationState::RUNNING;
}
