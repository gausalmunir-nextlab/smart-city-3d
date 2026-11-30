#pragma once

// Read-only per-frame environment values that render functions may query.
// Written once per frame by Application before rendering (never by render code),
// which keeps rendering free of simulation side effects (PRD 8.1).
struct FrameState {
    float nightFactor = 0.0f;   // 0 = full day, 1 = full night (interpolated)
    float simTime = 0.0f;       // accumulated simulation time (stops when paused)

    static FrameState& get() {
        static FrameState state;
        return state;
    }
};
