#include "vehicles/Vehicle.h"

#include <algorithm>
#include <cmath>

#include "core/Config.h"

using MathUtils::clamp;
using MathUtils::toDegrees;
using MathUtils::wrapAngle;

namespace {
float headingFromDirection(const Vec3& dir) { return toDegrees(std::atan2(dir.x, -dir.z)); }
}  // namespace

Vehicle::Vehicle(const VehicleRoute& route, float cruiseSpeed, float startDistance)
    : route_(route), cruiseSpeed_(cruiseSpeed), startDistance_(startDistance), initialCruiseSpeed_(cruiseSpeed) {
    reset();
}

void Vehicle::setParked(float x, float z, float headingDeg) {
    route_ = VehicleRoute();
    position_ = Vec3(x, 0.0f, z);
    headingDeg_ = headingDeg;
    moving_ = false;
    currentSpeed_ = 0.0f;
}

void Vehicle::reset() {
    if (route_.isEmpty()) return;
    route_.restart();
    const Waypoint s = route_.getStart();
    position_ = Vec3(s.x, 0.0f, s.z);
    cruiseSpeed_ = initialCruiseSpeed_;
    currentSpeed_ = cruiseSpeed_ * speedMultiplier_;
    moving_ = true;
    braking_ = false;
    signalCommitted_ = false;
    travelLimit_ = NO_LIMIT;
    advanceAlongRoute(startDistance_);
    wheelRotation_ = 0.0f;
    distanceTravelled_ = 0.0f;
    steerDeg_ = 0.0f;
    headingDeg_ = headingFromDirection(getTravelDirection());
}

void Vehicle::respawn() {
    if (route_.isEmpty()) return;
    route_.restart();
    const Waypoint s = route_.getStart();
    position_ = Vec3(s.x, 0.0f, s.z);
    signalCommitted_ = false;
    steerDeg_ = 0.0f;
    headingDeg_ = headingFromDirection(getTravelDirection());
}

Vec3 Vehicle::getTravelDirection() const {
    if (!route_.isEmpty() && !route_.isFinished()) {
        const Waypoint a = route_.getPreviousPoint();
        const Waypoint b = route_.getCurrentTarget();
        const Vec3 d = Vec3(b.x - a.x, 0.0f, b.z - a.z).normalized();
        if (d.length() > 0.0f) return d;
    }
    const float h = MathUtils::toRadians(headingDeg_);
    return {std::sin(h), 0.0f, -std::cos(h)};
}

float Vehicle::advanceAlongRoute(float distance) {
    float moved = 0.0f;
    while (distance > 1e-6f && !route_.isFinished()) {
        const Waypoint t = route_.getCurrentTarget();
        const Vec3 toTarget(t.x - position_.x, 0.0f, t.z - position_.z);
        const float dist = toTarget.length();
        if (dist <= distance) {
            position_ = Vec3(t.x, 0.0f, t.z);
            distance -= dist;
            moved += dist;
            route_.advance();
        } else {
            position_ += toTarget.normalized() * distance;   // newPosition = old + dir * d
            moved += distance;
            distance = 0.0f;
        }
    }
    return moved;
}

void Vehicle::update(float deltaTime) {
    if (route_.isEmpty() || route_.isFinished()) {
        travelLimit_ = NO_LIMIT;
        return;
    }

    // 1. Target speed: cruise speed, reduced so we can stop within the travel limit.
    const float cruise = cruiseSpeed_ * speedMultiplier_;
    float target = moving_ ? cruise : 0.0f;
    if (travelLimit_ < NO_LIMIT) {
        const float room = std::max(0.0f, travelLimit_ - 0.05f);
        target = std::min(target, std::sqrt(2.0f * Config::CAR_BRAKING * room));
    }

    // 2. Smooth acceleration / braking.
    if (currentSpeed_ > target) {
        currentSpeed_ = std::max(target, currentSpeed_ - Config::CAR_BRAKING * deltaTime);
    } else {
        currentSpeed_ = std::min(target, currentSpeed_ + Config::CAR_ACCELERATION * deltaTime);
    }
    braking_ = target < cruise - 0.01f;

    // 3. Distance this frame: d = speed * dt, never past the travel limit.
    float d = currentSpeed_ * deltaTime;
    if (travelLimit_ < NO_LIMIT) d = std::min(d, std::max(0.0f, travelLimit_));
    const float moved = advanceAlongRoute(d);
    distanceTravelled_ += moved;

    // 4. Wheel rotation from distance travelled: theta = d / r (radians -> degrees).
    wheelRotation_ = std::fmod(wheelRotation_ + toDegrees(moved / Config::WHEEL_RADIUS), 360.0f);

    // 5. Heading turns smoothly toward the travel direction (rate tied to distance).
    const float desired = headingFromDirection(getTravelDirection());
    const float diff = wrapAngle(desired - headingDeg_);
    const float maxTurn = moved * 32.0f + Config::TURN_RATE_DEG * deltaTime * (moved > 0.0f ? 0.1f : 0.0f);
    headingDeg_ = wrapAngle(headingDeg_ + clamp(diff, -maxTurn, maxTurn));
    steerDeg_ = clamp(diff * 1.5f, -30.0f, 30.0f);

    travelLimit_ = NO_LIMIT;   // limits are supplied fresh every frame
}
