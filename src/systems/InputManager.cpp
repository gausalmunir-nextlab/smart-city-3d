#include "systems/InputManager.h"

#include <cctype>

#include "camera/Camera.h"
#include "core/Application.h"
#include "core/Config.h"
#include "core/GLHeaders.h"
#include "systems/LightingSystem.h"
#include "systems/Simulation.h"
#include "traffic/TrafficController.h"
#include "ui/HUD.h"
#include "vehicles/VehicleManager.h"

namespace {
unsigned char normalizeKey(unsigned char key) {
    // Treat '+' / '=' and '-' / '_' as the same physical keys.
    if (key == '=') return '+';
    if (key == '_') return '-';
    return static_cast<unsigned char>(std::tolower(key));
}
}  // namespace

void InputManager::initialize(Application* app) { app_ = app; }

void InputManager::handleKeyboard(unsigned char rawKey, int, int) {
    if (!app_) return;
    const unsigned char key = normalizeKey(rawKey);
    keys_[key] = true;

    Camera& camera = app_->getCamera();
    switch (key) {
        case 27: app_->requestExit(); break;                           // ESC
        case '1': camera.setFrontView(); break;
        case '2': camera.setTopView(); break;
        case '3': camera.setIsometricView(); break;
        case 'n': app_->getLighting().setNightMode(); break;
        case 'm': app_->getLighting().setDayMode(); break;
        case 'p': app_->getSimulation().togglePause(); break;
        case 'r': app_->resetAll(); break;
        case 't': app_->getScene().getTrafficController().changeSignal(); break;
        case 'y': {
            TrafficController& tc = app_->getScene().getTrafficController();
            tc.setAutomaticMode(!tc.isAutomaticMode());
            break;
        }
        case 'h': app_->getHUD().setVisible(!app_->getHUD().isVisible()); break;
        case '[':
        case ']': {
            VehicleManager& vm = app_->getScene().getVehicleManager();
            const float step = key == ']' ? Config::SPEED_MULT_STEP : -Config::SPEED_MULT_STEP;
            vm.setSpeedMultiplier(MathUtils::clamp(vm.getSpeedMultiplier() + step, Config::SPEED_MULT_MIN,
                                                   Config::SPEED_MULT_MAX));
            break;
        }
        default: break;   // unknown keys are ignored
    }
}

void InputManager::handleKeyboardUp(unsigned char rawKey, int, int) { keys_[normalizeKey(rawKey)] = false; }

void InputManager::handleSpecialKeys(int key, int, int) {
    switch (key) {
        case GLUT_KEY_UP: up_ = true; break;
        case GLUT_KEY_DOWN: down_ = true; break;
        case GLUT_KEY_LEFT: left_ = true; break;
        case GLUT_KEY_RIGHT: right_ = true; break;
        case GLUT_KEY_PAGE_UP: pageUp_ = true; break;
        case GLUT_KEY_PAGE_DOWN: pageDown_ = true; break;
        case GLUT_KEY_F12: if (app_) app_->requestScreenshot(""); break;
        default: break;
    }
}

void InputManager::handleSpecialKeysUp(int key, int, int) {
    switch (key) {
        case GLUT_KEY_UP: up_ = false; break;
        case GLUT_KEY_DOWN: down_ = false; break;
        case GLUT_KEY_LEFT: left_ = false; break;
        case GLUT_KEY_RIGHT: right_ = false; break;
        case GLUT_KEY_PAGE_UP: pageUp_ = false; break;
        case GLUT_KEY_PAGE_DOWN: pageDown_ = false; break;
        default: break;
    }
}

void InputManager::handleMouse(int button, int state, int x, int y) {
    if (!app_) return;
    if (button == GLUT_LEFT_BUTTON) {
        dragging_ = (state == GLUT_DOWN);
        lastMouseX_ = x;
        lastMouseY_ = y;
    } else if (state == GLUT_DOWN && (button == 3 || button == 4)) {
        // Some GLUT builds report the wheel as buttons 3 / 4.
        app_->getCamera().zoom(button == 3 ? Config::FOV_STEP : -Config::FOV_STEP);
    }
}

void InputManager::handleMouseMotion(int x, int y) {
    if (!app_ || !dragging_) return;
    const float dx = static_cast<float>(x - lastMouseX_);
    const float dy = static_cast<float>(y - lastMouseY_);
    lastMouseX_ = x;
    lastMouseY_ = y;
    Camera& camera = app_->getCamera();
    camera.rotate(dx * Config::CAMERA_MOUSE_SENSITIVITY);
    camera.pitch(-dy * Config::CAMERA_MOUSE_SENSITIVITY);
}

void InputManager::handleMouseWheel(int, int direction, int, int) {
    if (app_) app_->getCamera().zoom(direction > 0 ? Config::FOV_STEP : -Config::FOV_STEP);
}

void InputManager::update(float dt) {
    if (!app_) return;
    Camera& camera = app_->getCamera();
    const float move = Config::CAMERA_MOVE_SPEED * dt;
    const float turn = 75.0f * dt;
    const float zoomRate = 40.0f * dt;

    if (keys_['w'] || up_) camera.moveForward(move);
    if (keys_['s'] || down_) camera.moveBackward(move);
    if (keys_['a']) camera.moveLeft(move);
    if (keys_['d']) camera.moveRight(move);
    if (keys_['q'] || left_) camera.rotate(-turn);
    if (keys_['e'] || right_) camera.rotate(turn);
    if (keys_['+']) camera.zoom(zoomRate);
    if (keys_['-']) camera.zoom(-zoomRate);
    if (pageUp_) camera.moveUp(move);
    if (pageDown_) camera.moveUp(-move);
}

void InputManager::releaseAll() {
    keys_.fill(false);
    up_ = down_ = left_ = right_ = pageUp_ = pageDown_ = false;
    dragging_ = false;
}
