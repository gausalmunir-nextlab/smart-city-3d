#include "ui/HUD.h"

#include <cmath>
#include <cstdio>

#include "core/GLHeaders.h"
#include "core/Renderer.h"

namespace {
constexpr float LINE = 19.0f;
constexpr float PAD = 12.0f;

void panel(float x, float y, float w, float h) {
    glColor4f(0.03f, 0.05f, 0.08f, 0.62f);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
    glColor4f(0.45f, 0.70f, 0.95f, 0.55f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void text(float x, float y, const std::string& s, float r, float g, float b, void* font = nullptr) {
    glColor3f(r, g, b);
    Renderer::drawText2D(x, y, s, font);
}

void signalDot(float x, float y, SignalState s) {
    switch (s) {
        case SignalState::RED: glColor3f(0.95f, 0.15f, 0.12f); break;
        case SignalState::YELLOW: glColor3f(1.0f, 0.80f, 0.10f); break;
        case SignalState::GREEN: glColor3f(0.15f, 0.90f, 0.35f); break;
    }
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 16; ++i) {
        const float a = 2.0f * MathUtils::PI * i / 16.0f;
        glVertex2f(x + 6.0f * std::cos(a), y + 6.0f * std::sin(a));
    }
    glEnd();
}
}  // namespace

void HUD::render(int width, int height) const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, width, 0.0, height, -1.0, 1.0);   // HUD uses an orthographic projection
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    if (visible_) {
        renderStatusPanel(width, height);
        renderControlsPanel(width, height);
    } else {
        text(PAD, height - 22.0f, "Press H to show the HUD", 1.0f, 1.0f, 1.0f);
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}

void HUD::renderStatusPanel(int, int height) const {
    const float w = 330.0f, h = 232.0f;
    const float x = PAD, top = static_cast<float>(height) - PAD;
    panel(x, top - h, w, h);

    float y = top - 26.0f;
    const float tx = x + 14.0f;
    text(tx, y, "SMART CITY 3D SIMULATION", 0.55f, 0.82f, 1.0f, GLUT_BITMAP_HELVETICA_18);
    y -= LINE + 6.0f;

    char buf[128];
    if (info_.paused) text(tx, y, "Simulation:  PAUSED", 1.0f, 0.65f, 0.2f);
    else text(tx, y, "Simulation:  RUNNING", 0.4f, 0.95f, 0.5f);
    y -= LINE;

    text(tx, y, "Environment: " + info_.environment, 0.95f, 0.95f, 0.85f);
    y -= LINE;

    std::snprintf(buf, sizeof(buf), "Camera:      %s   (FOV %.0f)", info_.cameraMode.c_str(), info_.fov);
    text(tx, y, buf, 0.9f, 0.9f, 0.9f);
    y -= LINE;

    std::snprintf(buf, sizeof(buf), "Vehicles:    %d   (%d stopped)   Speed x%.2f", info_.vehicleCount,
                  info_.stoppedCount, info_.speedMultiplier);
    text(tx, y, buf, 0.9f, 0.9f, 0.9f);
    y -= LINE;

    std::snprintf(buf, sizeof(buf), "Signals:     %s   %s   %.1fs", info_.automaticSignals ? "AUTO" : "MANUAL",
                  info_.phaseName.c_str(), info_.phaseRemaining);
    if (!info_.automaticSignals) std::snprintf(buf, sizeof(buf), "Signals:     MANUAL   %s", info_.phaseName.c_str());
    text(tx, y, buf, 0.9f, 0.9f, 0.9f);
    y -= LINE + 2.0f;

    signalDot(tx + 8.0f, y + 4.0f, info_.northSouth);
    text(tx + 22.0f, y, std::string("North-South:  ") + signalStateName(info_.northSouth), 0.9f, 0.9f, 0.9f);
    y -= LINE;
    signalDot(tx + 8.0f, y + 4.0f, info_.eastWest);
    text(tx + 22.0f, y, std::string("East-West:    ") + signalStateName(info_.eastWest), 0.9f, 0.9f, 0.9f);
    y -= LINE + 2.0f;

    std::snprintf(buf, sizeof(buf), "FPS: %.0f", info_.fps);
    text(tx, y, buf, 0.6f, 0.7f, 0.8f);
}

void HUD::renderControlsPanel(int width, int height) const {
    static const char* lines[] = {
        "CONTROLS",
        "W / S      Move forward / back",
        "A / D      Move left / right",
        "Q / E      Rotate left / right",
        "Arrows     Move / rotate",
        "PgUp/PgDn  Camera up / down",
        "+ / -      Zoom in / out",
        "Mouse      Drag: look, wheel: zoom",
        "1 / 2 / 3  Front / Top / Isometric",
        "N / M      Night / Day mode",
        "P          Pause / Resume",
        "R          Reset simulation",
        "T          Change signal manually",
        "Y          Auto / manual signals",
        "[ / ]      Vehicle speed - / +",
        "H          Hide HUD    F12 Screenshot",
        "ESC        Exit",
    };
    const int count = static_cast<int>(sizeof(lines) / sizeof(lines[0]));
    const float w = 270.0f, h = PAD + count * 17.0f + 6.0f;
    const float x = static_cast<float>(width) - w - PAD, top = static_cast<float>(height) - PAD;
    panel(x, top - h, w, h);
    float y = top - 22.0f;
    for (int i = 0; i < count; ++i) {
        if (i == 0) text(x + 12.0f, y, lines[i], 0.55f, 0.82f, 1.0f, GLUT_BITMAP_HELVETICA_12);
        else text(x + 12.0f, y, lines[i], 0.88f, 0.88f, 0.88f, GLUT_BITMAP_HELVETICA_12);
        y -= 17.0f;
    }
}
