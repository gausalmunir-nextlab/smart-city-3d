#pragma once

#include "core/MathUtils.h"

enum class CameraMode {
    FRONT,
    TOP,
    ISOMETRIC,
    FREE
};

// Perspective camera described by a position plus yaw/pitch angles.
// Yaw 0 looks toward -Z (north); positive yaw turns right (toward +X).
class Camera {
public:
    void initialize();
    void reset();

    void setProjection(int width, int height) const;   // gluPerspective
    void applyView() const;                            // gluLookAt

    void moveForward(float amount);
    void moveBackward(float amount);
    void moveLeft(float amount);
    void moveRight(float amount);
    void moveUp(float amount);
    void rotate(float angle);     // yaw in degrees
    void pitch(float angle);      // pitch in degrees
    void zoom(float amount);      // positive = zoom in (narrower field of view)

    void setFrontView();
    void setTopView();
    void setIsometricView();

    CameraMode getMode() const { return mode_; }
    const char* getModeName() const;
    Vec3 getPosition() const { return position_; }
    float getFov() const { return fov_; }

private:
    Vec3 forward() const;
    Vec3 flatForward() const;
    Vec3 right() const;
    void applyConstraints();
    void markFree();

    Vec3 position_;
    float yaw_ = 0.0f;
    float pitch_ = 0.0f;
    float fov_ = 55.0f;
    CameraMode mode_ = CameraMode::ISOMETRIC;
};
