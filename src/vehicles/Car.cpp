#include "vehicles/Car.h"

#include "core/Config.h"
#include "core/FrameState.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"

namespace {
// Car is modelled facing local -Z; length along Z, width along X.
constexpr float HALF_LEN = Config::CAR_LENGTH * 0.5f;
constexpr float BODY_W = 1.9f;
constexpr float WHEEL_X = 0.86f;
constexpr float WHEEL_Z = 1.3f;
const Color GLASS(0.10f, 0.14f, 0.19f);
}  // namespace

Car::Car(const VehicleRoute& route, float cruiseSpeed, float startDistance, const Color& color)
    : Vehicle(route, cruiseSpeed, startDistance), color_(color) {}

void Car::update(float deltaTime) { Vehicle::update(deltaTime); }

void Car::render() const {
    glPushMatrix();
    glTranslatef(position_.x, position_.y, position_.z);
    glRotatef(-headingDeg_, 0.0f, 1.0f, 0.0f);
    renderWheels();
    renderBody();
    renderWindows();
    renderLights();
    Renderer::clearEmission();
    glPopMatrix();
}

void Car::renderBody() const {
    // Glossy car paint
    Renderer::setSpecular(0.8f, 80.0f);
    Renderer::setColor(color_);

    // Lower body
    glPushMatrix();
    glTranslatef(0.0f, 0.32f, 0.0f);
    Renderer::drawCube(BODY_W, 0.62f, Config::CAR_LENGTH);
    glPopMatrix();

    // Hood and trunk slight bevel (thin slabs) for a nicer silhouette
    glPushMatrix();
    glTranslatef(0.0f, 0.94f, -1.35f);
    Renderer::drawCube(BODY_W - 0.1f, 0.06f, 1.3f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 0.94f, 1.65f);
    Renderer::drawCube(BODY_W - 0.1f, 0.06f, 0.7f);
    glPopMatrix();

    // Cabin roof (body coloured); glass faces are drawn in renderWindows().
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-0.78f, 1.6f, -0.05f);
    glVertex3f(-0.78f, 1.6f, 0.95f);
    glVertex3f(0.78f, 1.6f, 0.95f);
    glVertex3f(0.78f, 1.6f, -0.05f);
    glEnd();

    // Pillars (A, B, C) on both sides
    for (int s = -1; s <= 1; s += 2) {
        const float xb = s * 0.905f, xt = s * 0.785f;
        glBegin(GL_QUADS);
        glNormal3f(static_cast<float>(s), 0.18f, 0.0f);
        // B-pillar
        glVertex3f(xb, 0.95f, 0.40f); glVertex3f(xb, 0.95f, 0.52f);
        glVertex3f(xt, 1.6f, 0.52f); glVertex3f(xt, 1.6f, 0.40f);
        // A-pillar
        glVertex3f(xb, 0.95f, -0.65f); glVertex3f(xb, 0.95f, -0.53f);
        glVertex3f(xt, 1.6f, 0.03f); glVertex3f(xt, 1.6f, -0.05f);
        // C-pillar
        glVertex3f(xb, 0.95f, 1.23f); glVertex3f(xb, 0.95f, 1.35f);
        glVertex3f(xt, 1.6f, 0.95f); glVertex3f(xt, 1.6f, 0.87f);
        glEnd();
    }

    // Bumpers, grille, mirrors
    Renderer::setSpecular(0.3f, 20.0f);
    Renderer::setColor(0.16f, 0.16f, 0.17f);
    glPushMatrix(); glTranslatef(0.0f, 0.45f, -HALF_LEN - 0.04f); Renderer::drawBoxCentered(BODY_W + 0.04f, 0.24f, 0.14f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 0.45f, HALF_LEN + 0.04f); Renderer::drawBoxCentered(BODY_W + 0.04f, 0.24f, 0.14f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 0.72f, -HALF_LEN - 0.01f); Renderer::drawBoxCentered(0.7f, 0.18f, 0.04f); glPopMatrix();
    Renderer::setColor(color_.scaled(0.8f));
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix(); glTranslatef(s * 1.02f, 1.02f, -0.5f); Renderer::drawBoxCentered(0.16f, 0.12f, 0.2f); glPopMatrix();
    }

    // Taxi roof sign
    if (taxi_) {
        const float night = FrameState::get().nightFactor;
        Renderer::setColor(1.0f, 0.95f, 0.6f);
        if (night > 0.0f) Renderer::setEmission(Color(0.9f, 0.8f, 0.3f).scaled(night));
        glPushMatrix(); glTranslatef(0.0f, 1.6f, 0.45f); Renderer::drawCube(0.7f, 0.22f, 0.32f); glPopMatrix();
        Renderer::clearEmission();
    }
}

void Car::renderWindows() const {
    Renderer::setSpecular(1.0f, 110.0f);
    Renderer::setColor(GLASS);
    glBegin(GL_QUADS);
    // Windshield
    glNormal3f(0.0f, 0.6f, -0.65f);
    glVertex3f(-0.9f, 0.95f, -0.65f); glVertex3f(0.9f, 0.95f, -0.65f);
    glVertex3f(0.78f, 1.6f, -0.05f); glVertex3f(-0.78f, 1.6f, -0.05f);
    // Rear window
    glNormal3f(0.0f, 0.4f, 0.65f);
    glVertex3f(0.9f, 0.95f, 1.35f); glVertex3f(-0.9f, 0.95f, 1.35f);
    glVertex3f(-0.78f, 1.6f, 0.95f); glVertex3f(0.78f, 1.6f, 0.95f);
    // Left side windows
    glNormal3f(-1.0f, 0.18f, 0.0f);
    glVertex3f(-0.9f, 0.95f, -0.65f); glVertex3f(-0.78f, 1.6f, -0.05f);
    glVertex3f(-0.78f, 1.6f, 0.95f); glVertex3f(-0.9f, 0.95f, 1.35f);
    // Right side windows
    glNormal3f(1.0f, 0.18f, 0.0f);
    glVertex3f(0.9f, 0.95f, -0.65f); glVertex3f(0.9f, 0.95f, 1.35f);
    glVertex3f(0.78f, 1.6f, 0.95f); glVertex3f(0.78f, 1.6f, -0.05f);
    glEnd();
}

void Car::renderLights() const {
    const float night = FrameState::get().nightFactor;
    Renderer::setSpecular(0.9f, 90.0f);

    // Headlights: always pale, glowing white at night.
    Renderer::setColor(Color::lerp(Color(0.85f, 0.87f, 0.85f), Color(1.0f, 1.0f, 0.92f), night));
    if (night > 0.0f) Renderer::setEmission(Color(1.0f, 0.97f, 0.85f).scaled(night));
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix(); glTranslatef(s * 0.64f, 0.75f, -HALF_LEN - 0.005f); Renderer::drawBoxCentered(0.44f, 0.16f, 0.04f); glPopMatrix();
    }
    Renderer::clearEmission();

    // Taillights: dim by day, glowing at night, brightest while braking.
    const float tail = MathUtils::clamp(night * 0.6f + (braking_ ? 0.7f : 0.0f), 0.0f, 1.0f);
    Renderer::setColor(Color::lerp(Color(0.5f, 0.05f, 0.05f), Color(1.0f, 0.1f, 0.1f), tail));
    if (tail > 0.0f) Renderer::setEmission(Color(0.9f, 0.05f, 0.05f).scaled(tail));
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix(); glTranslatef(s * 0.66f, 0.78f, HALF_LEN + 0.005f); Renderer::drawBoxCentered(0.42f, 0.14f, 0.04f); glPopMatrix();
    }
    Renderer::clearEmission();
}

void Car::renderWheels() const {
    renderWheel(-WHEEL_X, -WHEEL_Z, true);
    renderWheel(WHEEL_X, -WHEEL_Z, true);
    renderWheel(-WHEEL_X, WHEEL_Z, false);
    renderWheel(WHEEL_X, WHEEL_Z, false);
}

void Car::renderWheel(float x, float z, bool front) const {
    const float r = Config::WHEEL_RADIUS, w = Config::WHEEL_WIDTH;
    glPushMatrix();
    glTranslatef(x, r, z);
    if (front) glRotatef(-steerDeg_, 0.0f, 1.0f, 0.0f);
    // Rolling forward (toward -Z) means rotating about -X.
    glRotatef(-wheelRotation_, 1.0f, 0.0f, 0.0f);

    Renderer::setSpecular(0.15f, 10.0f);
    Renderer::setColor(0.08f, 0.08f, 0.09f);
    glPushMatrix();
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);   // cylinder axis +Y -> -X
    glTranslatef(0.0f, -w * 0.5f, 0.0f);
    Renderer::drawCylinder(r, w, 18);
    glPopMatrix();

    // Rim spokes (make the rotation visible)
    Renderer::setSpecular(0.8f, 60.0f);
    Renderer::setColor(0.72f, 0.73f, 0.75f);
    Renderer::drawBoxCentered(w + 0.02f, 0.08f, r * 1.4f);
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    Renderer::drawBoxCentered(w + 0.02f, 0.08f, r * 1.4f);
    glPopMatrix();
    glPopMatrix();
}

void Car::renderGlow() const {
    const float night = FrameState::get().nightFactor;
    if (night <= 0.05f) return;

    glPushMatrix();
    glTranslatef(position_.x, 0.0f, position_.z);
    glRotatef(-headingDeg_, 0.0f, 1.0f, 0.0f);

    // Headlight beam on the road surface.
    const float y = Config::MARKING_Y + 0.02f;
    glBegin(GL_TRIANGLES);
    for (int s = -1; s <= 1; s += 2) {
        const float x0 = s * 0.64f;
        glColor4f(0.55f * night, 0.52f * night, 0.42f * night, 1.0f);
        glVertex3f(x0, y, -HALF_LEN - 0.1f);
        glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
        glVertex3f(x0 - 2.2f, y, -HALF_LEN - 10.0f);
        glVertex3f(x0 + 2.2f, y, -HALF_LEN - 10.0f);
    }
    glEnd();

    // Red glow behind the car.
    const float tail = MathUtils::clamp(night * 0.5f + (braking_ ? 0.4f : 0.0f), 0.0f, 1.0f);
    glBegin(GL_TRIANGLES);
    glColor4f(0.35f * tail, 0.02f * tail, 0.02f * tail, 1.0f);
    glVertex3f(0.0f, y, HALF_LEN + 0.1f);
    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
    glVertex3f(-1.6f, y, HALF_LEN + 2.5f);
    glVertex3f(1.6f, y, HALF_LEN + 2.5f);
    glEnd();
    glPopMatrix();
}
