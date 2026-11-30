#include "environment/Road.h"

#include <cmath>

#include "core/Config.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"

namespace {
constexpr float HW = Config::ROAD_HALF_WIDTH;
constexpr float LEN = Config::ROAD_LENGTH_HALF;

// Box spanning [x0,x1] x [z0,z1] with its base at y = 0.
void boxXZ(float x0, float z0, float x1, float z1, float height) {
    glPushMatrix();
    glTranslatef((x0 + x1) * 0.5f, 0.0f, (z0 + z1) * 0.5f);
    Renderer::drawCube(x1 - x0, height, z1 - z0);
    glPopMatrix();
}

// Dashed line along an axis. along = start..end, across = centre offset.
void dashedLine(bool alongZ, float across, float start, float end, float width) {
    const float dash = 3.0f, gap = 2.5f;
    for (float s = start; s + dash <= end; s += dash + gap) {
        if (alongZ) Renderer::drawQuadXZ(across - width * 0.5f, s, across + width * 0.5f, s + dash, Config::MARKING_Y);
        else Renderer::drawQuadXZ(s, across - width * 0.5f, s + dash, across + width * 0.5f, Config::MARKING_Y);
    }
}
}  // namespace

void Road::render() const {
    Renderer::setSpecular(0.05f, 4.0f);
    renderAsphalt();
    renderSidewalks();
    renderLaneMarkings();
    renderCrosswalks();
    renderStopLines();
}

void Road::renderAsphalt() const {
    Renderer::setColor(0.20f, 0.20f, 0.22f);
    Renderer::drawQuadXZ(-HW, -LEN, HW, LEN, Config::ROAD_Y);   // main road (N-S)
    Renderer::drawQuadXZ(-LEN, -HW, -HW, HW, Config::ROAD_Y);   // secondary road (E-W), west arm
    Renderer::drawQuadXZ(HW, -HW, LEN, HW, Config::ROAD_Y);     // east arm

    // Slightly darker intersection box (worn asphalt)
    Renderer::setColor(0.17f, 0.17f, 0.19f);
    Renderer::drawQuadXZ(-HW, -HW, HW, HW, Config::ROAD_Y + 0.005f);
}

void Road::renderSidewalks() const {
    const float inner = HW;
    const float outer = HW + Config::SIDEWALK_WIDTH;
    const float cw = Config::CURB_WIDTH;
    const float h = Config::SIDEWALK_HEIGHT;

    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            // Sidewalk slabs alongside the main road and the secondary road.
            Renderer::setColor(0.68f, 0.67f, 0.64f);
            float ax0 = sx * (inner + cw), ax1 = sx * outer;
            float az0 = sz * inner, az1 = sz * LEN;
            boxXZ(std::fmin(ax0, ax1), std::fmin(az0, az1), std::fmax(ax0, ax1), std::fmax(az0, az1), h);
            float bx0 = sx * outer, bx1 = sx * LEN;
            float bz0 = sz * (inner + cw), bz1 = sz * outer;
            boxXZ(std::fmin(bx0, bx1), std::fmin(bz0, bz1), std::fmax(bx0, bx1), std::fmax(bz0, bz1), h);

            // Curbs (road boundaries): light concrete, slightly higher.
            Renderer::setColor(0.82f, 0.81f, 0.78f);
            float cx0 = sx * inner, cx1 = sx * (inner + cw);
            float cz0 = sz * (inner + cw), cz1 = sz * LEN;
            boxXZ(std::fmin(cx0, cx1), std::fmin(cz0, cz1), std::fmax(cx0, cx1), std::fmax(cz0, cz1), h + 0.03f);
            float dx0 = sx * inner, dx1 = sx * LEN;
            float dz0 = sz * inner, dz1 = sz * (inner + cw);
            boxXZ(std::fmin(dx0, dx1), std::fmin(dz0, dz1), std::fmax(dx0, dx1), std::fmax(dz0, dz1), h + 0.03f);
        }
    }

    // Paving joints on the sidewalks for a little realism.
    Renderer::setColor(0.58f, 0.57f, 0.55f);
    const float jy = h + 0.006f;
    for (float s = outer + 2.0f; s < LEN; s += 2.0f) {
        for (int sgn = -1; sgn <= 1; sgn += 2) {
            const float p = sgn * s;
            Renderer::drawQuadXZ(inner + cw, p - 0.04f, outer, p + 0.04f, jy);
            Renderer::drawQuadXZ(-outer, p - 0.04f, -(inner + cw), p + 0.04f, jy);
            Renderer::drawQuadXZ(p - 0.04f, inner + cw, p + 0.04f, outer, jy);
            Renderer::drawQuadXZ(p - 0.04f, -outer, p + 0.04f, -(inner + cw), jy);
        }
    }
}

void Road::renderLaneMarkings() const {
    const float start = Config::STOP_LINE_DIST + 0.6f;

    // Yellow dashed centre lines separating opposite directions.
    Renderer::setColor(0.95f, 0.78f, 0.15f);
    dashedLine(true, 0.0f, start, LEN, 0.22f);
    dashedLine(true, 0.0f, -LEN, -start, 0.22f);
    dashedLine(false, 0.0f, start, LEN, 0.22f);
    dashedLine(false, 0.0f, -LEN, -start, 0.22f);

    // Solid white edge lines.
    Renderer::setColor(0.92f, 0.92f, 0.90f);
    const float e = HW - 0.45f, w = 0.15f;
    for (int sgn = -1; sgn <= 1; sgn += 2) {
        const float a = sgn * e;
        Renderer::drawQuadXZ(a - w, start - 0.6f, a + w, LEN, Config::MARKING_Y);
        Renderer::drawQuadXZ(a - w, -LEN, a + w, -start + 0.6f, Config::MARKING_Y);
        Renderer::drawQuadXZ(start - 0.6f, a - w, LEN, a + w, Config::MARKING_Y);
        Renderer::drawQuadXZ(-LEN, a - w, -start + 0.6f, a + w, Config::MARKING_Y);
    }
}

void Road::renderCrosswalks() const {
    Renderer::setColor(0.95f, 0.95f, 0.93f);
    const float in = Config::CROSSWALK_INNER, out = Config::CROSSWALK_OUTER;
    const float stripe = 0.6f, pitch = 1.2f;
    for (float a = -HW + 0.5f; a + stripe <= HW - 0.3f; a += pitch) {
        // North and south arms: stripes run along Z.
        Renderer::drawQuadXZ(a, -out, a + stripe, -in, Config::MARKING_Y);
        Renderer::drawQuadXZ(a, in, a + stripe, out, Config::MARKING_Y);
        // West and east arms: stripes run along X.
        Renderer::drawQuadXZ(-out, a, -in, a + stripe, Config::MARKING_Y);
        Renderer::drawQuadXZ(in, a, out, a + stripe, Config::MARKING_Y);
    }
}

void Road::renderStopLines() const {
    // One stop line per approach, covering only the incoming lane half.
    Renderer::setColor(0.97f, 0.97f, 0.95f);
    const float d = Config::STOP_LINE_DIST, t = 0.25f;
    Renderer::drawQuadXZ(-HW, -d - t, 0.0f, -d + t, Config::MARKING_Y);   // southbound (from north)
    Renderer::drawQuadXZ(0.0f, d - t, HW, d + t, Config::MARKING_Y);      // northbound (from south)
    Renderer::drawQuadXZ(-d - t, 0.0f, -d + t, HW, Config::MARKING_Y);    // eastbound (from west)
    Renderer::drawQuadXZ(d - t, -HW, d + t, 0.0f, Config::MARKING_Y);     // westbound (from east)
}
