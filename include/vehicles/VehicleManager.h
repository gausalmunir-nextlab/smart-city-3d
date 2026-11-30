#pragma once

#include <memory>
#include <vector>

#include "vehicles/Vehicle.h"

// Owns all animated vehicles (PRD 13.8).
class VehicleManager {
public:
    void addVehicle(std::unique_ptr<Vehicle> vehicle);
    void clear();

    // Moves every vehicle using the travel limits already assigned to it,
    // then respawns vehicles that reached the end of their route once their
    // spawn point is clear.
    void update(float deltaTime);
    void render() const;
    void renderGlow() const;
    void reset();

    void setAllMoving(bool moving);
    void setSpeedMultiplier(float multiplier);
    float getSpeedMultiplier() const { return speedMultiplier_; }

    // Forward distance (centre to centre) to the nearest vehicle ahead in the
    // same lane, or Vehicle::NO_LIMIT when the lane ahead is clear.
    float distanceToVehicleAhead(const Vehicle& vehicle, float lookAhead) const;

    std::size_t getVehicleCount() const { return vehicles_.size(); }
    std::size_t getStoppedCount() const;
    const std::vector<std::unique_ptr<Vehicle>>& getVehicles() const { return vehicles_; }

private:
    bool isSpawnClear(const Vehicle& vehicle) const;

    std::vector<std::unique_ptr<Vehicle>> vehicles_;
    float speedMultiplier_ = 1.0f;
};
