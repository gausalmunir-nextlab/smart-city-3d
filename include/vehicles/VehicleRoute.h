#pragma once

#include <cstddef>
#include <vector>

struct Waypoint {
    float x;
    float z;
};

// Ordered list of world-space waypoints that a vehicle follows (PRD 7.2).
class VehicleRoute {
public:
    VehicleRoute() = default;
    explicit VehicleRoute(const std::vector<Waypoint>& points) { setRoute(points); }

    void setRoute(const std::vector<Waypoint>& points);

    Waypoint getCurrentTarget() const;
    Waypoint getStart() const;
    Waypoint getPreviousPoint() const;
    void advance();          // move on to the next waypoint
    void restart();          // target = second waypoint, start = first
    bool isFinished() const;
    bool isEmpty() const { return points_.size() < 2; }
    std::size_t size() const { return points_.size(); }
    std::size_t getCurrentIndex() const { return current_; }

    // Helpers for building routes with smooth turns.
    static void appendArc(std::vector<Waypoint>& out, float cx, float cz, float radius,
                          float startDeg, float endDeg, int segments);

private:
    std::vector<Waypoint> points_;
    std::size_t current_ = 1;
};
