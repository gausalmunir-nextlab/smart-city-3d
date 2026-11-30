#include "camera/Camera.h"

#include <cmath>

#include "core/Config.h"
#include "core/GLHeaders.h"

using MathUtils::clamp;
using MathUtils::toRadians;

void Camera::initialize() { reset(); }

void Camera::reset() {
    fov_ = Config::FOV_DEFAULT;
    setIsometricView();
}

void Camera::setProjection(int width, int height) const {
    const float aspect = height > 0 ? static_cast<float>(width) / static_cast<float>(height) : 1.0f;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(fov_, aspect, Config::NEAR_PLANE, Config::FAR_PLANE);
    glMatrixMode(GL_MODELVIEW);
}

void Camera::applyView() const {
    const Vec3 f = forward();
    const Vec3 target = position_ + f;
    // Up vector derived from yaw so it is never parallel to the view direction,
    // even when looking straight down (top view).
    const Vec3 up = right().cross(f).normalized();
    gluLookAt(position_.x, position_.y, position_.z, target.x, target.y, target.z, up.x, up.y, up.z);
}

Vec3 Camera::forward() const {
    const float y = toRadians(yaw_), p = toRadians(pitch_);
    return {std::sin(y) * std::cos(p), std::sin(p), -std::cos(y) * std::cos(p)};
}

Vec3 Camera::flatForward() const {
    const float y = toRadians(yaw_);
    return {std::sin(y), 0.0f, -std::cos(y)};
}

Vec3 Camera::right() const {
    const float y = toRadians(yaw_);
    return {std::cos(y), 0.0f, std::sin(y)};
}

void Camera::moveForward(float amount) {
    markFree();
    // Top-down view: "forward" moves along the screen's up direction (flat).
    position_ += flatForward() * amount;
    applyConstraints();
}

void Camera::moveBackward(float amount) { moveForward(-amount); }

void Camera::moveRight(float amount) {
    markFree();
    position_ += right() * amount;
    applyConstraints();
}

void Camera::moveLeft(float amount) { moveRight(-amount); }

void Camera::moveUp(float amount) {
    markFree();
    position_.y += amount;
    applyConstraints();
}

void Camera::rotate(float angle) {
    markFree();
    yaw_ = MathUtils::wrapAngle(yaw_ + angle);
}

void Camera::pitch(float angle) {
    markFree();
    pitch_ = clamp(pitch_ + angle, Config::CAMERA_MIN_PITCH, Config::CAMERA_MAX_PITCH);
}

void Camera::zoom(float amount) { fov_ = clamp(fov_ - amount, Config::FOV_MIN, Config::FOV_MAX); }

void Camera::setFrontView() {
    mode_ = CameraMode::FRONT;
    position_ = {0.0f, 14.0f, 78.0f};
    yaw_ = 0.0f;
    pitch_ = -12.0f;
}

void Camera::setTopView() {
    mode_ = CameraMode::TOP;
    position_ = {0.0f, 125.0f, 0.0f};
    yaw_ = 0.0f;
    pitch_ = Config::CAMERA_MIN_PITCH;
}

void Camera::setIsometricView() {
    mode_ = CameraMode::ISOMETRIC;
    position_ = {62.0f, 58.0f, 62.0f};
    yaw_ = -45.0f;
    pitch_ = -35.26f;   // classic isometric elevation angle
}

const char* Camera::getModeName() const {
    switch (mode_) {
        case CameraMode::FRONT: return "Front";
        case CameraMode::TOP: return "Top";
        case CameraMode::ISOMETRIC: return "Isometric";
        case CameraMode::FREE: return "Free";
    }
    return "Free";
}

void Camera::applyConstraints() {
    position_.x = clamp(position_.x, -Config::CAMERA_BOUNDS, Config::CAMERA_BOUNDS);
    position_.z = clamp(position_.z, -Config::CAMERA_BOUNDS, Config::CAMERA_BOUNDS);
    position_.y = clamp(position_.y, Config::CAMERA_MIN_Y, Config::CAMERA_MAX_Y);
}

void Camera::markFree() { mode_ = CameraMode::FREE; }
