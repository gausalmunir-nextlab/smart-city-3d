#pragma once

#include <limits>

#include "core/MathUtils.h"
#include "vehicles/VehicleRoute.h"

// Abstract vehicle (PRD 7.1 / 13.6). Holds movement state and follows a
// waypoint route. Movement is limited each frame by an externally supplied
// "travel limit" (distance until the vehicle must be stopped) which the
// AnimationSystem derives from traffic signals and vehicle spacing.
class Vehicle {
public:
    static constexpr float NO_LIMIT = std::numeric_limits<float>::max();

    Vehicle() = default;
    Vehicle(const VehicleRoute& route, float cruiseSpeed, float startDistance);
    virtual ~Vehicle() = default;

    virtual void update(float deltaTime);
    virtual void render() const = 0;
    // Additive glow pass (headlight beams etc.). Optional.
    virtual void renderGlow() const {}

    void setSpeed(float speed) { cruiseSpeed_ = speed; }
    void setMoving(bool moving) { moving_ = moving; }
    void setSpeedMultiplier(float m) { speedMultiplier_ = m; }
    void setTravelLimit(float distance) { travelLimit_ = distance; }
    void setSignalCommitted(bool c) { signalCommitted_ = c; }
    // Places a parked (route-less) vehicle.
    void setParked(float x, float z, float headingDeg);

    void reset();
    void respawn();   // jump back to the start of the route

    float getX() const { return position_.x; }
    float getY() const { return position_.y; }
    float getZ() const { return position_.z; }
    Vec3 getPosition() const { return position_; }
    // Unit direction of the current route segment (the direction of travel).
    Vec3 getTravelDirection() const;
    float getHeadingDeg() const { return headingDeg_; }
    float getSpeed() const { return currentSpeed_; }
    float getCruiseSpeed() const { return cruiseSpeed_ * speedMultiplier_; }
    float getWheelRotation() const { return wheelRotation_; }
    float getSteerAngle() const { return steerDeg_; }
    bool isMoving() const { return moving_; }
    bool isBraking() const { return braking_; }
    bool isStopped() const { return currentSpeed_ < 0.05f; }
    bool isSignalCommitted() const { return signalCommitted_; }
    bool isRouteFinished() const { return route_.isFinished(); }
    bool hasRoute() const { return !route_.isEmpty(); }
    Waypoint getRouteStart() const { return route_.getStart(); }
    float getDistanceTravelled() const { return distanceTravelled_; }

protected:
    // Moves along the route by 'distance'; returns the distance actually moved.
    float advanceAlongRoute(float distance);

    VehicleRoute route_;
    Vec3 position_;
    float headingDeg_ = 0.0f;      // yaw: 0 = facing -Z (north), 90 = facing +X (east)
    float steerDeg_ = 0.0f;
    float cruiseSpeed_ = 8.0f;
    float currentSpeed_ = 0.0f;
    float speedMultiplier_ = 1.0f;
    float wheelRotation_ = 0.0f;   // degrees, derived from distance travelled
    float distanceTravelled_ = 0.0f;
    float travelLimit_ = NO_LIMIT;
    float startDistance_ = 0.0f;
    float initialCruiseSpeed_ = 8.0f;
    bool moving_ = true;
    bool braking_ = false;
    bool signalCommitted_ = false;
};
