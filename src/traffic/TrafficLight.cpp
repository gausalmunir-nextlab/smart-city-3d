#include "traffic/TrafficLight.h"

#include <cmath>

#include "core/Config.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"

namespace {
constexpr float POLE_HEIGHT = 5.6f;
constexpr float ARM_LENGTH = 4.4f;
constexpr float POLE_SIDE_OFFSET = Config::ROAD_HALF_WIDTH + 1.4f;   // on the sidewalk
}  // namespace

const char* signalStateName(SignalState state) {
    switch (state) {
        case SignalState::RED: return "RED";
        case SignalState::YELLOW: return "YELLOW";
        case SignalState::GREEN: return "GREEN";
    }
    return "?";
}

TrafficLight::TrafficLight(const Vec3& approachDir) : approachDir_(approachDir.normalized()) {
    const Vec3 d = approachDir_;
    const Vec3 right(-d.z, 0.0f, d.x);   // driver's right-hand side
    polePosition_ = d * -(Config::STOP_LINE_DIST + 0.9f) + right * POLE_SIDE_OFFSET;
    // Local +Z of the model faces the oncoming traffic (i.e. -approachDir).
    yawDeg_ = MathUtils::toDegrees(std::atan2(-d.x, -d.z));
}

void TrafficLight::render() const {
    glPushMatrix();
    glTranslatef(polePosition_.x, Config::SIDEWALK_HEIGHT, polePosition_.z);
    glRotatef(yawDeg_, 0.0f, 1.0f, 0.0f);

    Renderer::setSpecular(0.4f, 30.0f);
    Renderer::setColor(0.28f, 0.30f, 0.30f);
    Renderer::drawCylinder(0.25f, 0.4f, 12);
    Renderer::drawCylinder(0.13f, POLE_HEIGHT, 12);

    // Arm toward the road centre (local -X)
    glPushMatrix();
    glTranslatef(-ARM_LENGTH * 0.5f, POLE_HEIGHT - 0.2f, 0.0f);
    Renderer::drawBoxCentered(ARM_LENGTH, 0.14f, 0.14f);
    glPopMatrix();

    // Signal head hanging above the lane
    const float headX = -(POLE_SIDE_OFFSET - Config::LANE_OFFSET);
    glPushMatrix();
    glTranslatef(headX, POLE_HEIGHT - 1.75f, 0.0f);
    Renderer::setColor(0.12f, 0.12f, 0.12f);
    Renderer::drawCube(0.55f, 1.6f, 0.45f);
    // Backplate with a thin yellow border for visibility
    Renderer::setColor(0.85f, 0.7f, 0.1f);
    glPushMatrix(); glTranslatef(0.0f, -0.08f, -0.26f); Renderer::drawCube(0.85f, 1.76f, 0.04f); glPopMatrix();
    Renderer::setColor(0.08f, 0.08f, 0.08f);
    glPushMatrix(); glTranslatef(0.0f, -0.02f, -0.25f); Renderer::drawCube(0.75f, 1.64f, 0.05f); glPopMatrix();

    renderLamp(1.30f, Color(1.0f, 0.12f, 0.08f), state_ == SignalState::RED);
    renderLamp(0.80f, Color(1.0f, 0.78f, 0.05f), state_ == SignalState::YELLOW);
    renderLamp(0.30f, Color(0.10f, 1.0f, 0.35f), state_ == SignalState::GREEN);
    glPopMatrix();

    // Pedestrian-height repeater head on the pole
    glPushMatrix();
    glTranslatef(0.0f, 2.3f, 0.2f);
    glScalef(0.7f, 0.7f, 0.7f);
    Renderer::setColor(0.12f, 0.12f, 0.12f);
    Renderer::drawCube(0.55f, 1.6f, 0.45f);
    renderLamp(1.30f, Color(1.0f, 0.12f, 0.08f), state_ == SignalState::RED);
    renderLamp(0.80f, Color(1.0f, 0.78f, 0.05f), state_ == SignalState::YELLOW);
    renderLamp(0.30f, Color(0.10f, 1.0f, 0.35f), state_ == SignalState::GREEN);
    glPopMatrix();

    glPopMatrix();
}

void TrafficLight::renderLamp(float y, const Color& onColor, bool on) const {
    glPushMatrix();
    glTranslatef(0.0f, y, 0.23f);
    // Visor
    Renderer::setColor(0.1f, 0.1f, 0.1f);
    glPushMatrix(); glTranslatef(0.0f, 0.2f, 0.12f); Renderer::drawBoxCentered(0.42f, 0.04f, 0.24f); glPopMatrix();
    // Lens
    Renderer::setSpecular(0.9f, 80.0f);
    if (on) {
        Renderer::setColor(onColor);
        Renderer::setEmission(onColor.scaled(0.95f));
    } else {
        Renderer::setColor(onColor.scaled(0.18f));
    }
    glScalef(1.0f, 1.0f, 0.35f);
    Renderer::drawSphere(0.17f, 14, 10);
    Renderer::clearEmission();
    glPopMatrix();
}
