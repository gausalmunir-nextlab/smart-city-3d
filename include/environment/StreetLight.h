#pragma once

#include "core/MathUtils.h"

// Street light: pole, horizontal arm, lamp housing and bulb. The bulb glows
// at night and a soft additive light pool is drawn on the ground beneath it.
class StreetLight {
public:
    StreetLight() = default;
    // facingDeg: direction the arm points (0 = toward -Z, 90 = toward +X).
    StreetLight(float x, float z, float facingDeg);

    void render() const;
    // Blended light pool; rendered in a separate pass after opaque geometry.
    void renderGlow() const;

    // World position of the bulb (used for GL point lights).
    Vec3 getLampPosition() const;

private:
    float x_ = 0.0f, z_ = 0.0f;
    float facing_ = 0.0f;
};
