#pragma once

#include <string>

#include "traffic/TrafficLight.h"

// Snapshot of everything the HUD displays; filled by Application each frame.
struct HudInfo {
    bool paused = false;
    std::string environment = "DAY";
    std::string cameraMode = "Isometric";
    float fov = 55.0f;
    int vehicleCount = 0;
    int stoppedCount = 0;
    float speedMultiplier = 1.0f;
    bool automaticSignals = true;
    SignalState northSouth = SignalState::GREEN;
    SignalState eastWest = SignalState::RED;
    std::string phaseName;
    float phaseRemaining = 0.0f;
    float fps = 0.0f;
};

// On-screen overlay drawn with an orthographic projection (PRD 11.4 / 13.14).
class HUD {
public:
    void setInfo(const HudInfo& info) { info_ = info; }
    void render(int width, int height) const;

    void setVisible(bool visible) { visible_ = visible; }
    bool isVisible() const { return visible_; }

private:
    void renderStatusPanel(int width, int height) const;
    void renderControlsPanel(int width, int height) const;

    HudInfo info_;
    bool visible_ = true;
};
