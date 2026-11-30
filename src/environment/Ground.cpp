#include "environment/Ground.h"

#include "core/Config.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"

void Ground::render() const {
    Renderer::setSpecular(0.0f, 1.0f);
    Renderer::setColor(0.36f, 0.55f, 0.27f);
    Renderer::drawGround(Config::GROUND_HALF_SIZE * 2.0f, Config::GROUND_HALF_SIZE * 2.0f);

    // City lots: slightly different, well-kept lawn inside the city limits.
    Renderer::setColor(0.40f, 0.60f, 0.30f);
    const float h = Config::CITY_HALF_SIZE;
    const float s = Config::BLOCK_START;
    const float y = 0.015f;
    Renderer::drawQuadXZ(s, -h, h, -s, y);
    Renderer::drawQuadXZ(-h, -h, -s, -s, y);
    Renderer::drawQuadXZ(-h, s, -s, h, y);
    Renderer::drawQuadXZ(s, s, h, h, y);
}
