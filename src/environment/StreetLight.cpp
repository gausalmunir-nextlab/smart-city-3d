#include "environment/StreetLight.h"

#include <cmath>

#include "core/Config.h"
#include "core/FrameState.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"

namespace {
constexpr float ARM_LENGTH = 2.2f;

float lampLevel(float night) { return MathUtils::clamp((night - 0.35f) / 0.65f, 0.0f, 1.0f); }
}  // namespace

StreetLight::StreetLight(float x, float z, float facingDeg) : x_(x), z_(z), facing_(facingDeg) {}

Vec3 StreetLight::getLampPosition() const {
    const float a = MathUtils::toRadians(facing_);
    return {x_ + std::sin(a) * ARM_LENGTH, Config::STREET_LIGHT_HEIGHT - 0.35f, z_ - std::cos(a) * ARM_LENGTH};
}

void StreetLight::render() const {
    const float h = Config::STREET_LIGHT_HEIGHT;
    const float level = lampLevel(FrameState::get().nightFactor);

    glPushMatrix();
    glTranslatef(x_, Config::SIDEWALK_HEIGHT, z_);
    // Local arm direction is -Z; rotate so it points along 'facing'.
    glRotatef(-facing_, 0.0f, 1.0f, 0.0f);

    Renderer::setSpecular(0.5f, 40.0f);
    Renderer::setColor(0.22f, 0.24f, 0.26f);
    Renderer::drawCylinder(0.22f, 0.5f, 12);    // base
    Renderer::drawCylinder(0.11f, h, 10);       // pole

    // Arm
    glPushMatrix();
    glTranslatef(0.0f, h - 0.15f, -ARM_LENGTH * 0.5f);
    Renderer::drawBoxCentered(0.12f, 0.12f, ARM_LENGTH);
    glPopMatrix();

    // Housing
    glPushMatrix();
    glTranslatef(0.0f, h - 0.3f, -ARM_LENGTH);
    Renderer::drawBoxCentered(0.55f, 0.18f, 0.9f);
    glPopMatrix();

    // Bulb / lens: dim grey by day, bright warm glow at night.
    const Color off(0.75f, 0.75f, 0.72f);
    const Color on(1.0f, 0.92f, 0.70f);
    Renderer::setColor(Color::lerp(off, on, level));
    if (level > 0.0f) Renderer::setEmission(Color(1.0f, 0.88f, 0.6f).scaled(level));
    glPushMatrix();
    glTranslatef(0.0f, h - 0.42f, -ARM_LENGTH);
    glScalef(1.0f, 0.35f, 1.4f);
    Renderer::drawSphere(0.24f, 12, 8);
    glPopMatrix();
    Renderer::clearEmission();

    glPopMatrix();
}

void StreetLight::renderGlow() const {
    const float level = lampLevel(FrameState::get().nightFactor);
    if (level <= 0.0f) return;
    const Vec3 p = getLampPosition();

    // Radial gradient fan on the ground (additive blend, no depth writes).
    const float r = 6.0f;
    const int seg = 28;
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.55f * level, 0.45f * level, 0.28f * level, 1.0f);
    glVertex3f(p.x, Config::SIDEWALK_HEIGHT + 0.02f, p.z);
    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
    for (int i = 0; i <= seg; ++i) {
        const float a = 2.0f * MathUtils::PI * i / seg;
        glVertex3f(p.x + std::cos(a) * r, Config::SIDEWALK_HEIGHT + 0.02f, p.z + std::sin(a) * r);
    }
    glEnd();

    // Faint light cone below the lamp.
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.18f * level, 0.15f * level, 0.09f * level, 1.0f);
    glVertex3f(p.x, p.y, p.z);
    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
    for (int i = 0; i <= seg; ++i) {
        const float a = 2.0f * MathUtils::PI * i / seg;
        glVertex3f(p.x + std::cos(a) * 2.6f, 0.2f, p.z + std::sin(a) * 2.6f);
    }
    glEnd();
}
