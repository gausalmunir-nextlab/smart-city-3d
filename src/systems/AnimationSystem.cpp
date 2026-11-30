#include "systems/AnimationSystem.h"

#include <algorithm>
#include <cmath>

#include "core/Config.h"
#include "traffic/TrafficController.h"
#include "vehicles/VehicleManager.h"

void AnimationSystem::update(float deltaTime, TrafficController& traffic, VehicleManager& vehicles) {
    traffic.update(deltaTime);

    // Limits are computed for every vehicle from the same (pre-move) snapshot.
    for (const auto& v : vehicles.getVehicles()) {
        if (!v->hasRoute() || v->isRouteFinished()) continue;
        v->setTravelLimit(computeTravelLimit(*v, traffic, vehicles));
    }
    vehicles.update(deltaTime);
}

float AnimationSystem::computeTravelLimit(Vehicle& vehicle, const TrafficController& traffic,
                                          const VehicleManager& vehicles) {
    float limit = Vehicle::NO_LIMIT;
    const Vec3 p = vehicle.getPosition();
    const Vec3 dir = vehicle.getTravelDirection();

    // --- 1. Approaching the intersection? ---------------------------------
    // Distance from the car to the intersection centre measured along the
    // direction of travel, and its sideways offset from that line.
    const float toCenter = -(p.x * dir.x + p.z * dir.z);
    const float lateral = std::fabs(p.x * dir.z - p.z * dir.x);
    const bool axisAligned = std::fabs(dir.x) > 0.95f || std::fabs(dir.z) > 0.95f;
    // Distance from the car's front bumper to its stop line.
    const float frontToStopLine = toCenter - Config::STOP_LINE_DIST - Config::CAR_LENGTH * 0.5f;

    const bool approaching = axisAligned && lateral < Config::ROAD_HALF_WIDTH &&
                             frontToStopLine >= -0.05f && frontToStopLine <= Config::STOP_DETECT_RANGE;

    if (approaching) {
        // --- 2. Signal controlling this direction --------------------------
        const TrafficAxis axis =
            std::fabs(dir.z) > std::fabs(dir.x) ? TrafficAxis::NORTH_SOUTH : TrafficAxis::EAST_WEST;
        const SignalState state = traffic.getState(axis);
        const float room = std::max(0.0f, frontToStopLine);

        if (!vehicle.isSignalCommitted()) {
            if (state == SignalState::RED) {
                limit = room;                       // stop at the stop line
            } else if (state == SignalState::YELLOW) {
                // Dilemma-zone rule: stop if it can be done comfortably,
                // otherwise commit and clear the intersection.
                const float v = vehicle.getSpeed();
                const float brakingDistance = v * v / (2.0f * Config::CAR_BRAKING);
                if (room > std::max(Config::YELLOW_COMMIT_DIST, brakingDistance)) {
                    limit = room;
                } else {
                    vehicle.setSignalCommitted(true);
                }
            }
        }
    } else if (vehicle.isSignalCommitted()) {
        vehicle.setSignalCommitted(false);   // passed the stop line, decision consumed
    }

    // --- 3. Vehicle ahead too close? --------------------------------------
    const float gap = vehicles.distanceToVehicleAhead(vehicle, 40.0f);
    if (gap < Vehicle::NO_LIMIT) limit = std::min(limit, std::max(0.0f, gap - Config::SAFE_GAP));

    return limit;
}
