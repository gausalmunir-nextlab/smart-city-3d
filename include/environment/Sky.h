#pragma once

#include "core/MathUtils.h"

// Screen-space vertical gradient sky with stars that fade in at night.
// Rendered first, without depth writes, so the city draws on top of it.
class Sky {
public:
    void render(const Color& top, const Color& horizon, float nightFactor) const;
};
