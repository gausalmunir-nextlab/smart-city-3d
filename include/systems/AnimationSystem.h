#pragma once

class TrafficController;
class VehicleManager;
class Vehicle;

// Central simulation update (PRD 8.1). Runs in a fixed order every frame:
//   1. traffic signal timers
//   2. per-vehicle travel limits from signals (stop lines) and spacing
//   3. vehicle movement + wheel rotation
// Rendering code never modifies simulation state.
class AnimationSystem {
public:
    void update(float deltaTime, TrafficController& traffic, VehicleManager& vehicles);

    // Distance a vehicle may still travel before it has to be stopped,
    // following the traffic algorithm of PRD 14.6.
    static float computeTravelLimit(Vehicle& vehicle, const TrafficController& traffic,
                                    const VehicleManager& vehicles);
};
