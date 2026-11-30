#pragma once

#include "core/MathUtils.h"
#include "vehicles/Vehicle.h"

// Primitive-based car model (PRD 6.3 / 13.7): body, cabin with windshield and
// side windows, four wheels that rotate with distance travelled (front wheels
// also steer), headlights and taillights.
class Car : public Vehicle {
public:
    Car() = default;
    Car(const VehicleRoute& route, float cruiseSpeed, float startDistance, const Color& color);

    void update(float deltaTime) override;
    void render() const override;
    void renderGlow() const override;

    void renderBody() const;
    void renderWindows() const;
    void renderWheels() const;
    void renderLights() const;

    void setColor(float r, float g, float b) { color_ = Color(r, g, b); }
    void setTaxi(bool taxi) { taxi_ = taxi; }

private:
    void renderWheel(float x, float z, bool front) const;

    Color color_{0.8f, 0.1f, 0.1f};
    bool taxi_ = false;
};
