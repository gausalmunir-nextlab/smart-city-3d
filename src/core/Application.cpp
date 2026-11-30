#include "core/Application.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <vector>

#include "core/Config.h"
#include "core/FrameState.h"
#include "core/GLHeaders.h"
#include "core/Renderer.h"

Application& Application::getInstance() {
    static Application instance;
    return instance;
}

// ---------------------------------------------------------------------------
// Lifecycle
// ---------------------------------------------------------------------------
void Application::initialize(int argc, char** argv) {
    parseArguments(argc, argv);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT);
    glutInitWindowPosition(60, 40);
    glutCreateWindow(Config::WINDOW_TITLE);
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    width_ = Config::WINDOW_WIDTH;
    height_ = Config::WINDOW_HEIGHT;

    initOpenGL();
    Renderer::initialize();
    lighting_.initialize();
    camera_.initialize();
    scene_.initialize();
    simulation_.initialize(&scene_.getTrafficController(), &scene_.getVehicleManager());
    input_.initialize(this);
    lighting_.setStreetLampPositions(scene_.getPrimaryLampPositions(Config::MAX_STREET_GL_LIGHTS));

    // Launch options (automated captures)
    if (options_.view == 1) camera_.setFrontView();
    else if (options_.view == 2) camera_.setTopView();
    if (options_.night) {
        lighting_.setNightMode();
        lighting_.snapToTarget();
    }

    registerCallbacks();
    lastTimeMs_ = glutGet(GLUT_ELAPSED_TIME);

    std::printf("Smart City 3D Simulation started (%zu buildings, %zu vehicles).\n", scene_.getBuildingCount(),
                scene_.getVehicleManager().getVehicleCount());
    std::printf("OpenGL: %s | %s\n", reinterpret_cast<const char*>(glGetString(GL_VERSION)),
                reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    std::fflush(stdout);
}

void Application::run() { glutMainLoop(); }

void Application::shutdown() {
    Renderer::shutdown();
    if (options_.log) {
        std::printf("Shutdown. Conflicting green phases detected: %s\n", conflictDetected_ ? "YES" : "no");
        std::fflush(stdout);
    }
}

void Application::parseArguments(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        const char* a = argv[i];
        const bool hasNext = i + 1 < argc;
        if (std::strcmp(a, "--screenshot") == 0 && hasNext) options_.screenshotPath = argv[++i];
        else if (std::strcmp(a, "--seconds") == 0 && hasNext) options_.captureAfter = static_cast<float>(std::atof(argv[++i]));
        else if (std::strcmp(a, "--view") == 0 && hasNext) options_.view = std::atoi(argv[++i]);
        else if (std::strcmp(a, "--exit-after") == 0 && hasNext) options_.exitAfter = static_cast<float>(std::atof(argv[++i]));
        else if (std::strcmp(a, "--night") == 0) options_.night = true;
        else if (std::strcmp(a, "--log") == 0) options_.log = true;
        else if (std::strcmp(a, "--pause") == 0) options_.pauseAtCapture = true;
        else if (std::strcmp(a, "--keys") == 0 && hasNext) {
            // Format: "t@4,r@6.5,n@7" -> press key at time (seconds).
            std::string spec = argv[++i];
            std::size_t pos = 0;
            while (pos < spec.size()) {
                std::size_t end = spec.find(',', pos);
                if (end == std::string::npos) end = spec.size();
                const std::string item = spec.substr(pos, end - pos);
                const std::size_t at = item.find('@');
                if (at == 1) options_.scriptedKeys.push_back({static_cast<float>(std::atof(item.c_str() + 2)), item[0]});
                pos = end + 1;
            }
        }
    }
}

void Application::initOpenGL() {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClearDepth(1.0);
    glClearColor(0.6f, 0.75f, 0.9f, 1.0f);
#ifndef GL_MULTISAMPLE
#define GL_MULTISAMPLE 0x809D   // GL 1.3 token, missing from the Windows GL 1.1 header
#endif
    glEnable(GL_MULTISAMPLE);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
}

void Application::registerCallbacks() {
    glutDisplayFunc(onDisplay);
    glutReshapeFunc(onReshape);
    glutIdleFunc(onIdle);
    glutKeyboardFunc(onKeyboard);
    glutKeyboardUpFunc(onKeyboardUp);
    glutSpecialFunc(onSpecial);
    glutSpecialUpFunc(onSpecialUp);
    glutMouseFunc(onMouse);
    glutMotionFunc(onMotion);
    glutMouseWheelFunc(onMouseWheel);
    glutIgnoreKeyRepeat(1);
}

// ---------------------------------------------------------------------------
// Frame
// ---------------------------------------------------------------------------
void Application::update(float deltaTime) {
    runTime_ += deltaTime;

    // Scripted key presses (automated tests) go through the normal input path.
    for (auto& k : options_.scriptedKeys) {
        if (!k.fired && runTime_ >= k.time) {
            k.fired = true;
            if (options_.log) std::printf("[t=%.2f] -- key '%c' --\n", runTime_, k.key);
            input_.handleKeyboard(static_cast<unsigned char>(k.key), 0, 0);
            input_.handleKeyboardUp(static_cast<unsigned char>(k.key), 0, 0);
        }
    }

    // Camera and environment respond in real time, even while paused.
    input_.update(deltaTime);
    lighting_.update(deltaTime);

    if (options_.pauseAtCapture && !simulation_.isPaused() && runTime_ >= options_.captureAfter * 0.5f) {
        simulation_.pause();
        if (options_.log) std::printf("[t=%.2f] -- simulation paused --\n", runTime_);
    }
    simulation_.update(deltaTime);
    scene_.update(deltaTime);

    FrameState& fs = FrameState::get();
    fs.nightFactor = lighting_.getNightFactor();
    fs.simTime = simulation_.getSimulationTime();

    // Safety invariant: conflicting directions must never be green together.
    const TrafficController& tc = scene_.getTrafficController();
    if (tc.getNorthSouthState() == SignalState::GREEN && tc.getEastWestState() == SignalState::GREEN) {
        conflictDetected_ = true;
    }

    fpsAccum_ += deltaTime;
    ++fpsFrames_;
    if (fpsAccum_ >= 0.5f) {
        fps_ = static_cast<float>(fpsFrames_) / fpsAccum_;
        fpsAccum_ = 0.0f;
        fpsFrames_ = 0;
    }

    if (options_.log) logState(deltaTime);
    if (options_.exitAfter > 0.0f && runTime_ >= options_.exitAfter) requestExit();
}

void Application::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    camera_.setProjection(width_, height_);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera_.applyView();
    lighting_.applyLighting();   // after the view so light positions are in world space

    scene_.render(lighting_);

    updateHud();
    hud_.render(width_, height_);

    if (screenshotRequested_) {
        saveScreenshot(pendingScreenshot_);
        screenshotRequested_ = false;
    }
    if (!options_.screenshotPath.empty() && !captured_ && runTime_ >= options_.captureAfter) {
        saveScreenshot(options_.screenshotPath);
        captured_ = true;
        requestExit();
    }
}

void Application::updateHud() {
    const TrafficController& tc = scene_.getTrafficController();
    const VehicleManager& vm = scene_.getVehicleManager();
    HudInfo info;
    info.paused = simulation_.isPaused();
    if (lighting_.isTransitioning()) {
        char buf[64];
        const bool toNight = lighting_.getMode() == EnvironmentMode::NIGHT;
        const float pct = toNight ? lighting_.getNightFactor() : 1.0f - lighting_.getNightFactor();
        std::snprintf(buf, sizeof(buf), "%s (%d%%)", toNight ? "-> NIGHT" : "-> DAY", static_cast<int>(pct * 100.0f));
        info.environment = buf;
    } else {
        info.environment = lighting_.getMode() == EnvironmentMode::NIGHT ? "NIGHT" : "DAY";
    }
    info.cameraMode = camera_.getModeName();
    info.fov = camera_.getFov();
    info.vehicleCount = static_cast<int>(vm.getVehicleCount());
    info.stoppedCount = static_cast<int>(vm.getStoppedCount());
    info.speedMultiplier = vm.getSpeedMultiplier();
    info.automaticSignals = tc.isAutomaticMode();
    info.northSouth = tc.getNorthSouthState();
    info.eastWest = tc.getEastWestState();
    info.phaseName = TrafficController::getPhaseName(tc.getPhase());
    info.phaseRemaining = tc.getTimeRemaining();
    info.fps = fps_;
    hud_.setInfo(info);
}

void Application::resetAll() {
    simulation_.reset();   // vehicles, speeds, wheels, signals, timers, RUNNING
    lighting_.reset();     // default environment mode (day)
    camera_.reset();       // initial camera position
    input_.releaseAll();
}

void Application::requestExit() { glutLeaveMainLoop(); }

void Application::requestScreenshot(const std::string& path) {
    if (path.empty()) {
        std::error_code ec;
        std::filesystem::create_directories("screenshots", ec);
        char name[64];
        std::snprintf(name, sizeof(name), "screenshots/screenshot_%03d.bmp", ++screenshotCounter_);
        pendingScreenshot_ = name;
    } else {
        pendingScreenshot_ = path;
    }
    screenshotRequested_ = true;
}

void Application::saveScreenshot(const std::string& path) const {
    const int w = width_, h = height_;
    const int rowSize = (w * 3 + 3) & ~3;   // BMP rows are 4-byte aligned
    std::vector<unsigned char> pixels(static_cast<size_t>(rowSize) * h);
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    glReadBuffer(GL_BACK);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    for (int y = 0; y < h; ++y) {
        unsigned char* row = pixels.data() + static_cast<size_t>(y) * rowSize;
        for (int x = 0; x < w; ++x) std::swap(row[x * 3], row[x * 3 + 2]);   // RGB -> BGR
    }

    std::ofstream out(path, std::ios::binary);
    if (!out) {
        std::printf("Could not write screenshot to %s\n", path.c_str());
        return;
    }
    const unsigned int dataSize = static_cast<unsigned int>(pixels.size());
    const unsigned int fileSize = 54 + dataSize;
    unsigned char header[54] = {'B', 'M'};
    auto put32 = [&](int offset, unsigned int v) {
        for (int i = 0; i < 4; ++i) header[offset + i] = static_cast<unsigned char>((v >> (8 * i)) & 0xFF);
    };
    put32(2, fileSize);
    put32(10, 54);
    put32(14, 40);
    put32(18, static_cast<unsigned int>(w));
    put32(22, static_cast<unsigned int>(h));   // positive height: bottom-up rows, same as OpenGL
    header[26] = 1;
    header[28] = 24;
    put32(34, dataSize);
    out.write(reinterpret_cast<const char*>(header), sizeof(header));
    out.write(reinterpret_cast<const char*>(pixels.data()), static_cast<std::streamsize>(pixels.size()));
    std::printf("Screenshot saved: %s\n", path.c_str());
    std::fflush(stdout);
}

void Application::logState(float realDeltaTime) {
    logTimer_ += realDeltaTime;
    if (logTimer_ < 0.5f) return;
    logTimer_ = 0.0f;
    const TrafficController& tc = scene_.getTrafficController();
    std::printf("[t=%6.2f sim=%6.2f] %-9s NS=%-6s EW=%-6s rem=%4.1f |", runTime_, simulation_.getSimulationTime(),
                TrafficController::getPhaseName(tc.getPhase()), signalStateName(tc.getNorthSouthState()),
                signalStateName(tc.getEastWestState()), tc.getTimeRemaining());
    int i = 0;
    for (const auto& v : scene_.getVehicleManager().getVehicles()) {
        std::printf(" v%d(%.1f,%.1f s=%.1f w=%.0f)", i++, v->getX(), v->getZ(), v->getSpeed(), v->getWheelRotation());
    }
    std::printf("\n");
    std::fflush(stdout);
}

// ---------------------------------------------------------------------------
// GLUT callbacks
// ---------------------------------------------------------------------------
void Application::onDisplay() {
    Application& app = getInstance();
    const int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = static_cast<float>(now - app.lastTimeMs_) / 1000.0f;
    app.lastTimeMs_ = now;
    if (dt < 0.0f) dt = 0.0f;
    if (dt > Config::MAX_DELTA_TIME) dt = Config::MAX_DELTA_TIME;   // e.g. after window drag
    app.update(dt);
    app.render();
    glutSwapBuffers();
}

void Application::onReshape(int w, int h) {
    Application& app = getInstance();
    app.width_ = w > 1 ? w : 1;
    app.height_ = h > 1 ? h : 1;
    glViewport(0, 0, app.width_, app.height_);
    app.camera_.setProjection(app.width_, app.height_);
}

void Application::onIdle() { glutPostRedisplay(); }

void Application::onKeyboard(unsigned char key, int x, int y) { getInstance().input_.handleKeyboard(key, x, y); }

void Application::onKeyboardUp(unsigned char key, int x, int y) { getInstance().input_.handleKeyboardUp(key, x, y); }

void Application::onSpecial(int key, int x, int y) { getInstance().input_.handleSpecialKeys(key, x, y); }

void Application::onSpecialUp(int key, int x, int y) { getInstance().input_.handleSpecialKeysUp(key, x, y); }

void Application::onMouse(int button, int state, int x, int y) { getInstance().input_.handleMouse(button, state, x, y); }

void Application::onMotion(int x, int y) { getInstance().input_.handleMouseMotion(x, y); }

void Application::onMouseWheel(int wheel, int direction, int x, int y) {
    getInstance().input_.handleMouseWheel(wheel, direction, x, y);
}
