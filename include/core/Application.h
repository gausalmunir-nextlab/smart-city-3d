#pragma once

#include <string>
#include <vector>

#include "camera/Camera.h"
#include "core/Scene.h"
#include "systems/InputManager.h"
#include "systems/LightingSystem.h"
#include "systems/Simulation.h"
#include "ui/HUD.h"

// Options from the command line (used for automated screenshots / logging).
struct LaunchOptions {
    std::string screenshotPath;   // --screenshot <file.bmp>: capture then exit
    float captureAfter = 3.0f;    // --seconds <s>
    bool night = false;           // --night
    int view = 3;                 // --view 1|2|3
    bool log = false;             // --log: print traffic / vehicle state
    float exitAfter = 0.0f;       // --exit-after <s>
    bool pauseAtCapture = false;  // --pause: pause just before capture (tests)
    struct ScriptedKey {
        float time;
        char key;
        bool fired = false;
    };
    std::vector<ScriptedKey> scriptedKeys;   // --keys "t@4,r@6": simulated key presses
};

// Application lifecycle and module coordination (PRD 13.1). Singleton so
// that the C-style GLUT callbacks can reach it.
class Application {
public:
    static Application& getInstance();

    void initialize(int argc, char** argv);
    void run();
    void update(float deltaTime);
    void render();
    void shutdown();

    void resetAll();
    void requestExit();
    void requestScreenshot(const std::string& path);

    Camera& getCamera() { return camera_; }
    Scene& getScene() { return scene_; }
    Simulation& getSimulation() { return simulation_; }
    LightingSystem& getLighting() { return lighting_; }
    HUD& getHUD() { return hud_; }

private:
    Application() = default;
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void parseArguments(int argc, char** argv);
    void initOpenGL();
    void registerCallbacks();
    void updateHud();
    void saveScreenshot(const std::string& path) const;
    void logState(float realDeltaTime);

    // GLUT callback trampolines
    static void onDisplay();
    static void onReshape(int w, int h);
    static void onIdle();
    static void onKeyboard(unsigned char key, int x, int y);
    static void onKeyboardUp(unsigned char key, int x, int y);
    static void onSpecial(int key, int x, int y);
    static void onSpecialUp(int key, int x, int y);
    static void onMouse(int button, int state, int x, int y);
    static void onMotion(int x, int y);
    static void onMouseWheel(int wheel, int direction, int x, int y);

    Camera camera_;
    Scene scene_;
    Simulation simulation_;
    LightingSystem lighting_;
    InputManager input_;
    HUD hud_;
    LaunchOptions options_;

    int width_ = 1280, height_ = 800;
    int lastTimeMs_ = 0;
    float runTime_ = 0.0f;
    float fps_ = 0.0f, fpsAccum_ = 0.0f;
    int fpsFrames_ = 0;
    float logTimer_ = 0.0f;
    bool conflictDetected_ = false;
    std::string pendingScreenshot_;
    bool screenshotRequested_ = false;
    bool captured_ = false;
    int screenshotCounter_ = 0;
};
