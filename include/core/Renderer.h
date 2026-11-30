#pragma once

#include <string>

#include "core/MathUtils.h"

// Reusable primitive drawing helpers built on the OpenGL fixed pipeline.
// All functions draw in the current model-view matrix; callers are expected
// to use glPushMatrix / glTranslatef / glRotatef / glPopMatrix around them.
class Renderer {
public:
    static void initialize();
    static void shutdown();

    // Axis-aligned box whose base sits on y = 0 and is centred on x/z.
    static void drawCube(float width, float height, float depth);
    // Axis-aligned box centred on the origin.
    static void drawBoxCentered(float width, float height, float depth);

    static void drawSphere(float radius, int slices, int stacks);
    // Cylinder along +Y from y = 0 to y = height, with end caps.
    static void drawCylinder(float radius, float height, int slices);
    // Cone along +Y with its base on y = 0.
    static void drawCone(float radius, float height, int slices);
    // Flat disk in the XZ plane facing +Y.
    static void drawDiskXZ(float innerRadius, float outerRadius, int slices);

    // Ground plane in the XZ plane at y = 0, subdivided for smoother lighting.
    static void drawGround(float width, float depth);
    // Axis-aligned rectangle on the XZ plane at height y (normal +Y).
    static void drawQuadXZ(float x0, float z0, float x1, float z1, float y);

    // Material helpers (GL_COLOR_MATERIAL drives ambient + diffuse via glColor).
    static void setColor(const Color& c);
    static void setColor(float r, float g, float b, float a = 1.0f);
    static void setSpecular(float intensity, float shininess);
    static void setEmission(const Color& c);
    static void clearEmission();

    // Bitmap text in window coordinates (call inside an orthographic projection).
    static void drawText2D(float x, float y, const std::string& text, void* font = nullptr);
    static int textWidth(const std::string& text, void* font = nullptr);
};
