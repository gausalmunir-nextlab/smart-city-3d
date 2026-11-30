#pragma once

#include "core/MathUtils.h"

enum class BuildingType {
    RESIDENTIAL,
    COMMERCIAL,
    OFFICE
};

// Reusable, configurable building: body, windows on all faces, a door with a
// canopy on the front face, roof details, and type-specific extras
// (balconies for residential, storefront + awning for commercial,
// glass curtain-wall bands for offices). Windows glow at night.
class Building {
public:
    Building() = default;
    Building(BuildingType type, float x, float z, float width, float height, float depth,
             const Color& color, float facingDeg);

    void setPosition(float x, float y, float z);
    void setDimensions(float width, float height, float depth);
    void setColor(float r, float g, float b);
    void setWindowColor(float r, float g, float b);
    void setType(BuildingType type) { type_ = type; }
    // Rotation (degrees about +Y) of the front face; 0 = front faces +Z (south).
    void setFacing(float degrees) { facing_ = degrees; }
    void setSeed(int seed) { seed_ = seed; }
    void setSignColor(const Color& c) { signColor_ = c; }

    void render() const;

    BuildingType getType() const { return type_; }

private:
    void renderBody() const;
    void renderWindows(float night) const;
    void renderOfficeGlass(float night) const;
    void renderDoor() const;
    void renderRoof() const;
    void renderBalconies() const;
    void renderStorefront(float night) const;

    // Draws a rectangle on one of the 4 vertical faces.
    // face: 0 = +Z (front), 1 = -Z, 2 = +X, 3 = -X; u is horizontal offset from
    // the face centre, v is height. 'out' pushes it off the wall.
    void faceQuad(int face, float u0, float v0, float u1, float v1, float out) const;
    float faceWidth(int face) const;

    BuildingType type_ = BuildingType::RESIDENTIAL;
    Vec3 position_;
    float width_ = 10.0f, height_ = 12.0f, depth_ = 10.0f;
    float facing_ = 0.0f;
    Color color_{0.8f, 0.75f, 0.65f};
    Color windowColor_{0.25f, 0.35f, 0.45f};
    Color signColor_{0.8f, 0.15f, 0.15f};
    int seed_ = 1;
};
