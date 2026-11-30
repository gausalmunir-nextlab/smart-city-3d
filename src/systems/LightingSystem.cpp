#include "systems/LightingSystem.h"

#include <cmath>

#include "core/Config.h"
#include "core/GLHeaders.h"

namespace {
// Day palette
const Color DAY_SKY_TOP(0.30f, 0.55f, 0.90f);
const Color DAY_SKY_HORIZON(0.72f, 0.84f, 0.96f);
const Color DAY_GLOBAL_AMBIENT(0.30f, 0.30f, 0.32f);
const Color DAY_SUN_AMBIENT(0.22f, 0.22f, 0.22f);
const Color DAY_SUN_DIFFUSE(0.95f, 0.92f, 0.84f);
const Color DAY_SUN_SPECULAR(0.55f, 0.55f, 0.50f);

// Night palette
const Color NIGHT_SKY_TOP(0.01f, 0.02f, 0.07f);
const Color NIGHT_SKY_HORIZON(0.07f, 0.09f, 0.18f);
const Color NIGHT_GLOBAL_AMBIENT(0.06f, 0.06f, 0.10f);
const Color NIGHT_SUN_AMBIENT(0.04f, 0.04f, 0.07f);
const Color NIGHT_SUN_DIFFUSE(0.16f, 0.18f, 0.30f);
const Color NIGHT_SUN_SPECULAR(0.10f, 0.10f, 0.15f);

const Color STREET_LAMP_COLOR(1.0f, 0.82f, 0.52f);

void toArray(const Color& c, GLfloat out[4]) {
    out[0] = c.r; out[1] = c.g; out[2] = c.b; out[3] = c.a;
}
}  // namespace

void LightingSystem::initialize() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_FALSE);

    for (int i = 0; i < Config::MAX_STREET_GL_LIGHTS; ++i) {
        const GLenum light = GL_LIGHT1 + i;
        glLightf(light, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(light, GL_LINEAR_ATTENUATION, 0.06f);
        glLightf(light, GL_QUADRATIC_ATTENUATION, 0.010f);
        const GLfloat zero[4] = {0, 0, 0, 1};
        glLightfv(light, GL_AMBIENT, zero);
        glLightfv(light, GL_SPECULAR, zero);
    }

    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogf(GL_FOG_START, 140.0f);
    glFogf(GL_FOG_END, 380.0f);
    glHint(GL_FOG_HINT, GL_NICEST);
    glEnable(GL_FOG);

    reset();
}

void LightingSystem::update(float deltaTime) {
    const float target = (mode_ == EnvironmentMode::NIGHT) ? 1.0f : 0.0f;
    const float step = deltaTime / Config::DAY_NIGHT_TRANSITION_TIME;
    if (blend_ < target) blend_ = std::fmin(target, blend_ + step);
    else if (blend_ > target) blend_ = std::fmax(target, blend_ - step);
}

void LightingSystem::applyLighting() {
    const float t = blend_;
    GLfloat v[4];

    toArray(Color::lerp(DAY_GLOBAL_AMBIENT, NIGHT_GLOBAL_AMBIENT, t), v);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, v);

    // Directional light: w = 0, position is the direction *towards* the light.
    const Vec3 dir = getSunDirection();
    const GLfloat pos[4] = {dir.x, dir.y, dir.z, 0.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, pos);
    toArray(Color::lerp(DAY_SUN_AMBIENT, NIGHT_SUN_AMBIENT, t), v);
    glLightfv(GL_LIGHT0, GL_AMBIENT, v);
    toArray(Color::lerp(DAY_SUN_DIFFUSE, NIGHT_SUN_DIFFUSE, t), v);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, v);
    toArray(Color::lerp(DAY_SUN_SPECULAR, NIGHT_SUN_SPECULAR, t), v);
    glLightfv(GL_LIGHT0, GL_SPECULAR, v);

    // Street lamps fade in during the second half of the transition.
    const float lampLevel = MathUtils::clamp((t - 0.35f) / 0.65f, 0.0f, 1.0f);
    for (int i = 0; i < Config::MAX_STREET_GL_LIGHTS; ++i) {
        const GLenum light = GL_LIGHT1 + i;
        if (lampLevel <= 0.0f || i >= static_cast<int>(lampPositions_.size())) {
            glDisable(light);
            continue;
        }
        const Vec3& p = lampPositions_[i];
        const GLfloat lp[4] = {p.x, p.y, p.z, 1.0f};
        glLightfv(light, GL_POSITION, lp);
        toArray(STREET_LAMP_COLOR.scaled(1.4f * lampLevel), v);
        glLightfv(light, GL_DIFFUSE, v);
        glEnable(light);
    }

    toArray(getSkyHorizonColor(), v);
    glFogfv(GL_FOG_COLOR, v);
}

void LightingSystem::setDayMode() { mode_ = EnvironmentMode::DAY; }

void LightingSystem::setNightMode() { mode_ = EnvironmentMode::NIGHT; }

void LightingSystem::toggleMode() {
    mode_ = (mode_ == EnvironmentMode::DAY) ? EnvironmentMode::NIGHT : EnvironmentMode::DAY;
}

void LightingSystem::reset() {
    mode_ = EnvironmentMode::DAY;
    blend_ = 0.0f;
}

bool LightingSystem::isTransitioning() const {
    const float target = (mode_ == EnvironmentMode::NIGHT) ? 1.0f : 0.0f;
    return std::fabs(blend_ - target) > 1e-4f;
}

Color LightingSystem::getSkyTopColor() const { return Color::lerp(DAY_SKY_TOP, NIGHT_SKY_TOP, blend_); }

Color LightingSystem::getSkyHorizonColor() const {
    return Color::lerp(DAY_SKY_HORIZON, NIGHT_SKY_HORIZON, blend_);
}

Vec3 LightingSystem::getSunDirection() const {
    // Sun high in the south-east by day, moon in the north-west by night.
    const Vec3 sun = Vec3(0.45f, 1.0f, 0.55f).normalized();
    const Vec3 moon = Vec3(-0.4f, 0.9f, -0.5f).normalized();
    return (sun * (1.0f - blend_) + moon * blend_).normalized();
}

void LightingSystem::setStreetLampPositions(const std::vector<Vec3>& positions) {
    lampPositions_ = positions;
}
