#include "environment/Building.h"

#include <algorithm>
#include <cmath>

#include "core/FrameState.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"

namespace {
constexpr float FLOOR_HEIGHT = 3.2f;
constexpr float WINDOW_W = 1.2f;
constexpr float WINDOW_H = 1.5f;
constexpr float WINDOW_SILL = 0.9f;    // height of window bottom above floor level
constexpr float LIT_PROBABILITY = 0.68f;

const Color WARM_LIGHT(1.0f, 0.84f, 0.52f);
const Color DARK_GLASS(0.05f, 0.06f, 0.09f);
}  // namespace

Building::Building(BuildingType type, float x, float z, float width, float height, float depth,
                   const Color& color, float facingDeg)
    : type_(type), position_(x, 0.0f, z), width_(width), height_(height), depth_(depth),
      facing_(facingDeg), color_(color) {
    if (type == BuildingType::OFFICE) windowColor_ = Color(0.30f, 0.45f, 0.58f);
}

void Building::setPosition(float x, float y, float z) { position_ = Vec3(x, y, z); }

void Building::setDimensions(float width, float height, float depth) {
    width_ = width;
    height_ = height;
    depth_ = depth;
}

void Building::setColor(float r, float g, float b) { color_ = Color(r, g, b); }

void Building::setWindowColor(float r, float g, float b) { windowColor_ = Color(r, g, b); }

float Building::faceWidth(int face) const { return face < 2 ? width_ : depth_; }

void Building::faceQuad(int face, float u0, float v0, float u1, float v1, float out) const {
    const float hw = width_ * 0.5f + out, hd = depth_ * 0.5f + out;
    glBegin(GL_QUADS);
    switch (face) {
        case 0:   // +Z
            glNormal3f(0, 0, 1);
            glVertex3f(u0, v0, hd); glVertex3f(u1, v0, hd); glVertex3f(u1, v1, hd); glVertex3f(u0, v1, hd);
            break;
        case 1:   // -Z
            glNormal3f(0, 0, -1);
            glVertex3f(-u0, v0, -hd); glVertex3f(-u1, v0, -hd); glVertex3f(-u1, v1, -hd); glVertex3f(-u0, v1, -hd);
            break;
        case 2:   // +X
            glNormal3f(1, 0, 0);
            glVertex3f(hw, v0, -u0); glVertex3f(hw, v0, -u1); glVertex3f(hw, v1, -u1); glVertex3f(hw, v1, -u0);
            break;
        default:  // -X
            glNormal3f(-1, 0, 0);
            glVertex3f(-hw, v0, u0); glVertex3f(-hw, v0, u1); glVertex3f(-hw, v1, u1); glVertex3f(-hw, v1, u0);
            break;
    }
    glEnd();
}

void Building::render() const {
    const float night = FrameState::get().nightFactor;

    glPushMatrix();
    glTranslatef(position_.x, position_.y, position_.z);
    glRotatef(facing_, 0.0f, 1.0f, 0.0f);

    renderBody();
    if (type_ == BuildingType::OFFICE) renderOfficeGlass(night);
    else renderWindows(night);
    if (type_ == BuildingType::COMMERCIAL) renderStorefront(night);
    else renderDoor();
    if (type_ == BuildingType::RESIDENTIAL) renderBalconies();
    renderRoof();

    Renderer::clearEmission();
    glPopMatrix();
}

void Building::renderBody() const {
    Renderer::setSpecular(0.06f, 8.0f);
    Renderer::setColor(color_);
    Renderer::drawCube(width_, height_, depth_);

    // Plinth / base course in a darker tone.
    Renderer::setColor(color_.scaled(0.62f));
    Renderer::drawCube(width_ + 0.12f, 0.45f, depth_ + 0.12f);

    // Horizontal floor bands (cornice lines) for residential/commercial.
    if (type_ != BuildingType::OFFICE) {
        Renderer::setColor(color_.scaled(0.85f));
        for (float y = FLOOR_HEIGHT; y < height_ - 1.0f; y += FLOOR_HEIGHT) {
            glPushMatrix();
            glTranslatef(0.0f, y - 0.08f, 0.0f);
            Renderer::drawCube(width_ + 0.08f, 0.16f, depth_ + 0.08f);
            glPopMatrix();
        }
    }
}

void Building::renderWindows(float night) const {
    const int floors = static_cast<int>((height_ - 1.2f) / FLOOR_HEIGHT);
    Renderer::setSpecular(0.7f, 64.0f);

    for (int face = 0; face < 4; ++face) {
        const float fw = faceWidth(face);
        const int cols = std::max(1, static_cast<int>((fw - 1.0f) / 2.3f));
        const float spacing = fw / static_cast<float>(cols);
        for (int f = 0; f < floors; ++f) {
            // Front ground floor is reserved for the entrance / storefront.
            if (f == 0 && (face == 0 || type_ == BuildingType::COMMERCIAL)) continue;
            const float v0 = f * FLOOR_HEIGHT + WINDOW_SILL;
            for (int c = 0; c < cols; ++c) {
                const float uc = -fw * 0.5f + spacing * (c + 0.5f);
                const float u0 = uc - WINDOW_W * 0.5f, u1 = uc + WINDOW_W * 0.5f;

                // Window frame
                Renderer::clearEmission();
                Renderer::setColor(0.88f, 0.87f, 0.84f);
                faceQuad(face, u0 - 0.1f, v0 - 0.12f, u1 + 0.1f, v0 + WINDOW_H + 0.1f, 0.02f);

                // Glass: reflective by day, lit or dark at night.
                const bool lit = MathUtils::hash01(seed_, face, f * 37 + c) < LIT_PROBABILITY;
                const Color nightColor = lit ? WARM_LIGHT : DARK_GLASS;
                Renderer::setColor(Color::lerp(windowColor_, nightColor, night));
                if (lit && night > 0.0f) Renderer::setEmission(WARM_LIGHT.scaled(0.85f * night));
                faceQuad(face, u0, v0, u1, v0 + WINDOW_H, 0.04f);
                if (lit && night > 0.0f) Renderer::clearEmission();

                // Mullion
                Renderer::setColor(0.88f, 0.87f, 0.84f);
                faceQuad(face, uc - 0.04f, v0, uc + 0.04f, v0 + WINDOW_H, 0.05f);
            }
        }
    }
}

void Building::renderOfficeGlass(float night) const {
    const int floors = static_cast<int>((height_ - 1.0f) / FLOOR_HEIGHT);
    for (int face = 0; face < 4; ++face) {
        const float fw = faceWidth(face);
        const float margin = 0.5f;
        const int segments = std::max(1, static_cast<int>((fw - 2.0f * margin) / 1.6f));
        const float segW = (fw - 2.0f * margin) / static_cast<float>(segments);
        for (int f = 1; f < floors; ++f) {
            const float v0 = f * FLOOR_HEIGHT + 0.45f, v1 = v0 + 2.3f;
            for (int s = 0; s < segments; ++s) {
                const float u0 = -fw * 0.5f + margin + s * segW;
                const bool lit = MathUtils::hash01(seed_, face, f * 53 + s) < LIT_PROBABILITY;
                const Color nightColor = lit ? Color(0.80f, 0.85f, 0.92f) : DARK_GLASS;
                Renderer::setSpecular(0.9f, 96.0f);
                Renderer::setColor(Color::lerp(windowColor_, nightColor, night));
                if (lit && night > 0.0f) Renderer::setEmission(Color(0.55f, 0.60f, 0.68f).scaled(night));
                faceQuad(face, u0, v0, u0 + segW, v1, 0.04f);
                Renderer::clearEmission();
            }
            // Vertical mullions across the band
            Renderer::setSpecular(0.3f, 32.0f);
            Renderer::setColor(0.55f, 0.58f, 0.62f);
            for (int s = 0; s <= segments; ++s) {
                const float u = -fw * 0.5f + margin + s * segW;
                faceQuad(face, u - 0.05f, v0, u + 0.05f, v1, 0.06f);
            }
        }
    }

    // Glass lobby on the ground floor (front face).
    Renderer::setSpecular(0.9f, 96.0f);
    const Color lobby = Color::lerp(Color(0.35f, 0.48f, 0.55f), Color(1.0f, 0.92f, 0.75f), night);
    Renderer::setColor(lobby);
    if (night > 0.0f) Renderer::setEmission(Color(0.8f, 0.7f, 0.5f).scaled(night));
    faceQuad(0, -width_ * 0.35f, 0.45f, width_ * 0.35f, 2.9f, 0.04f);
    Renderer::clearEmission();
    renderDoor();
}

void Building::renderDoor() const {
    const float front = depth_ * 0.5f;
    Renderer::setSpecular(0.2f, 16.0f);

    // Entrance step
    Renderer::setColor(0.62f, 0.61f, 0.58f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, front + 0.5f);
    Renderer::drawCube(2.8f, 0.2f, 1.0f);
    glPopMatrix();

    // Door
    if (type_ == BuildingType::OFFICE) Renderer::setColor(0.25f, 0.32f, 0.36f);
    else Renderer::setColor(0.36f, 0.22f, 0.13f);
    faceQuad(0, -0.8f, 0.2f, 0.8f, 2.6f, 0.05f);
    Renderer::setColor(0.85f, 0.75f, 0.35f);   // handle
    faceQuad(0, 0.45f, 1.25f, 0.6f, 1.4f, 0.07f);

    // Canopy above the entrance
    Renderer::setColor(color_.scaled(0.55f));
    glPushMatrix();
    glTranslatef(0.0f, 2.85f, front + 0.6f);
    Renderer::drawCube(2.8f, 0.15f, 1.2f);
    glPopMatrix();
}

void Building::renderStorefront(float night) const {
    const float front = depth_ * 0.5f;
    const float hw = width_ * 0.5f;

    // Large shop windows on both sides of the door.
    Renderer::setSpecular(0.9f, 96.0f);
    const Color shopGlass = Color::lerp(Color(0.40f, 0.52f, 0.58f), Color(1.0f, 0.93f, 0.78f), night);
    Renderer::setColor(shopGlass);
    if (night > 0.0f) Renderer::setEmission(Color(0.9f, 0.8f, 0.6f).scaled(night));
    faceQuad(0, -hw + 0.5f, 0.55f, -1.2f, 2.8f, 0.04f);
    faceQuad(0, 1.2f, 0.55f, hw - 0.5f, 2.8f, 0.04f);
    Renderer::clearEmission();

    // Glass door
    Renderer::setColor(0.25f, 0.30f, 0.33f);
    faceQuad(0, -0.9f, 0.2f, 0.9f, 2.7f, 0.05f);

    // Shop sign band (glows a little at night)
    Renderer::setSpecular(0.3f, 16.0f);
    Renderer::setColor(signColor_);
    if (night > 0.0f) Renderer::setEmission(signColor_.scaled(0.6f * night));
    glPushMatrix();
    glTranslatef(0.0f, 3.25f, front + 0.12f);
    Renderer::drawCube(width_ - 0.6f, 0.75f, 0.24f);
    glPopMatrix();
    Renderer::clearEmission();
    Renderer::setColor(0.97f, 0.97f, 0.95f);
    faceQuad(0, -width_ * 0.25f, 3.45f, width_ * 0.25f, 3.75f, 0.25f);

    // Striped awning
    const int stripes = 8;
    const float aw = width_ - 1.0f;
    for (int i = 0; i < stripes; ++i) {
        Renderer::setColor(i % 2 == 0 ? signColor_ : Color(0.96f, 0.95f, 0.92f));
        glPushMatrix();
        glTranslatef(-aw * 0.5f + aw * (i + 0.5f) / stripes, 2.95f, front + 0.75f);
        glRotatef(22.0f, 1.0f, 0.0f, 0.0f);
        Renderer::drawBoxCentered(aw / stripes, 0.06f, 1.5f);
        glPopMatrix();
    }
}

void Building::renderBalconies() const {
    const int floors = static_cast<int>((height_ - 1.2f) / FLOOR_HEIGHT);
    const float fw = width_;
    const int cols = std::max(1, static_cast<int>((fw - 1.0f) / 2.3f));
    const float spacing = fw / static_cast<float>(cols);
    const float front = depth_ * 0.5f;
    Renderer::setSpecular(0.1f, 8.0f);
    for (int f = 1; f < floors; ++f) {
        for (int c = 0; c < cols; c += 2) {
            const float uc = -fw * 0.5f + spacing * (c + 0.5f);
            const float y = f * FLOOR_HEIGHT;
            // Slab
            Renderer::setColor(0.80f, 0.79f, 0.76f);
            glPushMatrix();
            glTranslatef(uc, y, front + 0.45f);
            Renderer::drawCube(1.9f, 0.14f, 0.9f);
            glPopMatrix();
            // Railing panel + side rails
            Renderer::setColor(0.30f, 0.32f, 0.34f);
            glPushMatrix();
            glTranslatef(uc, y + 0.14f, front + 0.88f);
            Renderer::drawCube(1.9f, 0.85f, 0.05f);
            glPopMatrix();
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(uc + s * 0.93f, y + 0.14f, front + 0.45f);
                Renderer::drawCube(0.05f, 0.85f, 0.9f);
                glPopMatrix();
            }
        }
    }
}

void Building::renderRoof() const {
    const float hw = width_ * 0.5f, hd = depth_ * 0.5f;
    const float t = 0.3f, ph = 0.6f;
    Renderer::setSpecular(0.05f, 4.0f);

    // Roof surface (tar / gravel)
    Renderer::setColor(0.33f, 0.33f, 0.34f);
    Renderer::drawQuadXZ(-hw + t, -hd + t, hw - t, hd - t, height_ + 0.01f);

    // Parapet
    Renderer::setColor(color_.scaled(0.78f));
    glPushMatrix();
    glTranslatef(0.0f, height_, 0.0f);
    glPushMatrix(); glTranslatef(0.0f, 0.0f, hd - t * 0.5f); Renderer::drawCube(width_, ph, t); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 0.0f, -hd + t * 0.5f); Renderer::drawCube(width_, ph, t); glPopMatrix();
    glPushMatrix(); glTranslatef(hw - t * 0.5f, 0.0f, 0.0f); Renderer::drawCube(t, ph, depth_); glPopMatrix();
    glPushMatrix(); glTranslatef(-hw + t * 0.5f, 0.0f, 0.0f); Renderer::drawCube(t, ph, depth_); glPopMatrix();

    // Rooftop HVAC unit
    Renderer::setColor(0.62f, 0.63f, 0.65f);
    glPushMatrix();
    glTranslatef(-hw * 0.35f, 0.0f, -hd * 0.3f);
    Renderer::drawCube(2.0f, 1.2f, 1.6f);
    glPopMatrix();

    if (type_ == BuildingType::RESIDENTIAL) {
        // Water tank on legs
        Renderer::setColor(0.25f, 0.26f, 0.28f);
        for (int i = 0; i < 4; ++i) {
            glPushMatrix();
            glTranslatef(hw * 0.4f + ((i & 1) ? 0.5f : -0.5f), 0.0f, hd * 0.3f + ((i & 2) ? 0.5f : -0.5f));
            Renderer::drawCube(0.12f, 1.0f, 0.12f);
            glPopMatrix();
        }
        Renderer::setColor(0.55f, 0.40f, 0.30f);
        glPushMatrix();
        glTranslatef(hw * 0.4f, 1.0f, hd * 0.3f);
        Renderer::drawCylinder(0.8f, 1.4f, 18);
        glPopMatrix();
    } else if (type_ == BuildingType::OFFICE) {
        // Antenna with an aircraft warning light that blinks at night.
        Renderer::setColor(0.6f, 0.6f, 0.62f);
        glPushMatrix();
        glTranslatef(hw * 0.3f, 0.0f, hd * 0.3f);
        Renderer::drawCylinder(0.08f, 5.0f, 8);
        const float night = FrameState::get().nightFactor;
        const bool on = std::fmod(FrameState::get().simTime, 1.5f) < 0.75f;
        Renderer::setColor(0.9f, 0.1f, 0.1f);
        if (night > 0.0f && on) Renderer::setEmission(Color(1.0f, 0.1f, 0.1f).scaled(night));
        glTranslatef(0.0f, 5.0f, 0.0f);
        Renderer::drawSphere(0.18f, 10, 8);
        Renderer::clearEmission();
        glPopMatrix();
    }
    glPopMatrix();
}
