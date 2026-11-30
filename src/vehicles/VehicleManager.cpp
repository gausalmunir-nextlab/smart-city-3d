#include "vehicles/VehicleManager.h"

#include <cmath>

#include "core/Config.h"

void VehicleManager::addVehicle(std::unique_ptr<Vehicle> vehicle) {
    if (!vehicle) return;
    vehicle->setSpeedMultiplier(speedMultiplier_);
    vehicles_.push_back(std::move(vehicle));
}

void VehicleManager::clear() { vehicles_.clear(); }

void VehicleManager::update(float deltaTime) {
    for (auto& v : vehicles_) v->update(deltaTime);
    for (auto& v : vehicles_) {
        if (v->hasRoute() && v->isRouteFinished() && isSpawnClear(*v)) v->respawn();
    }
}

void VehicleManager::render() const {
    for (const auto& v : vehicles_) v->render();
}

void VehicleManager::renderGlow() const {
    for (const auto& v : vehicles_) v->renderGlow();
}

void VehicleManager::reset() {
    speedMultiplier_ = 1.0f;
    for (auto& v : vehicles_) {
        v->setSpeedMultiplier(speedMultiplier_);
        v->reset();
    }
}

void VehicleManager::setAllMoving(bool moving) {
    for (auto& v : vehicles_) v->setMoving(moving);
}

void VehicleManager::setSpeedMultiplier(float multiplier) {
    speedMultiplier_ = multiplier;
    for (auto& v : vehicles_) v->setSpeedMultiplier(multiplier);
}

float VehicleManager::distanceToVehicleAhead(const Vehicle& vehicle, float lookAhead) const {
    const Vec3 p = vehicle.getPosition();
    const Vec3 dir = vehicle.getTravelDirection();
    float best = Vehicle::NO_LIMIT;
    for (const auto& other : vehicles_) {
        if (other.get() == &vehicle || other->isRouteFinished()) continue;
        const Vec3 d = other->getPosition() - p;
        const float forward = d.dot(dir);
        if (forward <= 0.0f || forward > lookAhead) continue;
        const float lateral = std::fabs(d.x * dir.z - d.z * dir.x);
        if (lateral > Config::SAME_LANE_TOLERANCE) continue;
        if (forward < best) best = forward;
    }
    return best;
}

std::size_t VehicleManager::getStoppedCount() const {
    std::size_t n = 0;
    for (const auto& v : vehicles_) n += v->isStopped() ? 1 : 0;
    return n;
}

bool VehicleManager::isSpawnClear(const Vehicle& vehicle) const {
    const Waypoint s = vehicle.getRouteStart();
    for (const auto& other : vehicles_) {
        if (other.get() == &vehicle || other->isRouteFinished()) continue;
        const float dx = other->getX() - s.x, dz = other->getZ() - s.z;
        if (std::sqrt(dx * dx + dz * dz) < Config::SAFE_GAP + 1.0f) return false;
    }
    return true;
}
