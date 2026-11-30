#include "vehicles/VehicleRoute.h"

#include <cmath>

#include "core/MathUtils.h"

void VehicleRoute::setRoute(const std::vector<Waypoint>& points) {
    points_ = points;
    restart();
}

Waypoint VehicleRoute::getCurrentTarget() const {
    if (points_.empty()) return {0.0f, 0.0f};
    return points_[current_ < points_.size() ? current_ : points_.size() - 1];
}

Waypoint VehicleRoute::getStart() const { return points_.empty() ? Waypoint{0.0f, 0.0f} : points_.front(); }

Waypoint VehicleRoute::getPreviousPoint() const {
    if (points_.empty()) return {0.0f, 0.0f};
    const std::size_t i = current_ == 0 ? 0 : current_ - 1;
    return points_[i < points_.size() ? i : points_.size() - 1];
}

void VehicleRoute::advance() {
    if (current_ < points_.size()) ++current_;
}

void VehicleRoute::restart() { current_ = points_.size() > 1 ? 1 : 0; }

bool VehicleRoute::isFinished() const { return points_.size() < 2 || current_ >= points_.size(); }

void VehicleRoute::appendArc(std::vector<Waypoint>& out, float cx, float cz, float radius, float startDeg,
                             float endDeg, int segments) {
    // Angles are measured in the XZ plane: 0 deg = +X, 90 deg = +Z.
    for (int i = 1; i <= segments; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(segments);
        const float a = MathUtils::toRadians(MathUtils::lerp(startDeg, endDeg, t));
        out.push_back({cx + radius * std::cos(a), cz + radius * std::sin(a)});
    }
}
