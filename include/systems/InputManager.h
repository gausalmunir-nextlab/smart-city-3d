#pragma once

#include <array>

class Application;

// Keyboard / mouse handling (PRD 13.12). Discrete actions fire on key press;
// camera movement keys are tracked while held and applied every frame with
// delta time, so navigation speed is frame-rate independent.
class InputManager {
public:
    void initialize(Application* app);

    void handleKeyboard(unsigned char key, int x, int y);
    void handleKeyboardUp(unsigned char key, int x, int y);
    void handleSpecialKeys(int key, int x, int y);
    void handleSpecialKeysUp(int key, int x, int y);
    void handleMouse(int button, int state, int x, int y);
    void handleMouseMotion(int x, int y);
    void handleMouseWheel(int wheel, int direction, int x, int y);

    // Applies continuous (held-key) camera movement.
    void update(float realDeltaTime);
    void releaseAll();

private:
    Application* app_ = nullptr;
    std::array<bool, 256> keys_{};
    bool up_ = false, down_ = false, left_ = false, right_ = false;
    bool pageUp_ = false, pageDown_ = false;
    bool dragging_ = false;
    int lastMouseX_ = 0, lastMouseY_ = 0;
};
