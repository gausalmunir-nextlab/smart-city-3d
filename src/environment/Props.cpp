#include "environment/Props.h"

#include <cmath>

#include "core/Config.h"
#include "core/GLHeaders.h"
#include "core/MathUtils.h"
#include "core/Renderer.h"

namespace Props {

void drawBench(float x, float z, float rotDeg) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(rotDeg, 0.0f, 1.0f, 0.0f);
    Renderer::setSpecular(0.1f, 8.0f);
    // Legs
    Renderer::setColor(0.18f, 0.18f, 0.2f);
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix(); glTranslatef(s * 0.8f, 0.0f, 0.0f); Renderer::drawCube(0.1f, 0.45f, 0.5f); glPopMatrix();
    }
    // Seat and back slats
    Renderer::setColor(0.55f, 0.36f, 0.2f);
    glPushMatrix(); glTranslatef(0.0f, 0.45f, 0.0f); Renderer::drawCube(1.9f, 0.08f, 0.55f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, 0.6f, -0.27f); Renderer::drawCube(1.9f, 0.4f, 0.06f); glPopMatrix();
    glPopMatrix();
}

void drawTrashBin(float x, float z) {
    glPushMatrix();
    glTranslatef(x, Config::SIDEWALK_HEIGHT, z);
    Renderer::setSpecular(0.3f, 20.0f);
    Renderer::setColor(0.15f, 0.38f, 0.22f);
    Renderer::drawCylinder(0.3f, 0.9f, 12);
    Renderer::setColor(0.1f, 0.1f, 0.1f);
    glTranslatef(0.0f, 0.9f, 0.0f);
    Renderer::drawCylinder(0.33f, 0.06f, 12);
    glPopMatrix();
}

void drawHydrant(float x, float z) {
    glPushMatrix();
    glTranslatef(x, Config::SIDEWALK_HEIGHT, z);
    Renderer::setSpecular(0.4f, 30.0f);
    Renderer::setColor(0.78f, 0.12f, 0.10f);
    Renderer::drawCylinder(0.15f, 0.6f, 10);
    glTranslatef(0.0f, 0.6f, 0.0f);
    Renderer::drawSphere(0.16f, 10, 8);
    glPushMatrix();
    glTranslatef(0.0f, -0.15f, 0.0f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -0.25f, 0.0f);
    Renderer::drawCylinder(0.06f, 0.5f, 8);
    glPopMatrix();
    glPopMatrix();
}

void drawRoadSign(float x, float z, float rotDeg, SignType type) {
    glPushMatrix();
    glTranslatef(x, Config::SIDEWALK_HEIGHT, z);
    glRotatef(rotDeg, 0.0f, 1.0f, 0.0f);
    Renderer::setSpecular(0.4f, 30.0f);
    Renderer::setColor(0.6f, 0.6f, 0.62f);
    Renderer::drawCylinder(0.05f, 2.6f, 8);

    glTranslatef(0.0f, 2.6f, 0.06f);
    switch (type) {
        case SignType::STOP: {
            // Octagon
            Renderer::setColor(0.80f, 0.08f, 0.08f);
            glBegin(GL_POLYGON);
            glNormal3f(0, 0, 1);
            for (int i = 0; i < 8; ++i) {
                const float a = MathUtils::PI / 8.0f + i * MathUtils::PI / 4.0f;
                glVertex3f(std::cos(a) * 0.45f, std::sin(a) * 0.45f, 0.0f);
            }
            glEnd();
            Renderer::setColor(0.95f, 0.95f, 0.95f);
            glBegin(GL_QUADS);
            glNormal3f(0, 0, 1);
            glVertex3f(-0.3f, -0.06f, 0.01f); glVertex3f(0.3f, -0.06f, 0.01f);
            glVertex3f(0.3f, 0.06f, 0.01f); glVertex3f(-0.3f, 0.06f, 0.01f);
            glEnd();
            break;
        }
        case SignType::SPEED_LIMIT: {
            Renderer::setColor(0.95f, 0.95f, 0.95f);
            glBegin(GL_POLYGON);
            glNormal3f(0, 0, 1);
            for (int i = 0; i < 20; ++i) {
                const float a = i * 2.0f * MathUtils::PI / 20.0f;
                glVertex3f(std::cos(a) * 0.42f, std::sin(a) * 0.42f, 0.0f);
            }
            glEnd();
            Renderer::setColor(0.8f, 0.1f, 0.1f);
            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= 20; ++i) {
                const float a = i * 2.0f * MathUtils::PI / 20.0f;
                glVertex3f(std::cos(a) * 0.42f, std::sin(a) * 0.42f, 0.01f);
                glVertex3f(std::cos(a) * 0.34f, std::sin(a) * 0.34f, 0.01f);
            }
            glEnd();
            break;
        }
        case SignType::PEDESTRIAN: {
            Renderer::setColor(0.1f, 0.35f, 0.75f);
            glBegin(GL_QUADS);
            glNormal3f(0, 0, 1);
            glVertex3f(-0.4f, -0.4f, 0.0f); glVertex3f(0.4f, -0.4f, 0.0f);
            glVertex3f(0.4f, 0.4f, 0.0f); glVertex3f(-0.4f, 0.4f, 0.0f);
            glEnd();
            Renderer::setColor(0.95f, 0.95f, 0.95f);
            glBegin(GL_TRIANGLES);
            glNormal3f(0, 0, 1);
            glVertex3f(-0.3f, -0.28f, 0.01f); glVertex3f(0.3f, -0.28f, 0.01f); glVertex3f(0.0f, 0.3f, 0.01f);
            glEnd();
            break;
        }
    }
    glPopMatrix();
}

void drawBusStop(float x, float z, float rotDeg) {
    glPushMatrix();
    glTranslatef(x, Config::SIDEWALK_HEIGHT, z);
    glRotatef(rotDeg, 0.0f, 1.0f, 0.0f);
    Renderer::setSpecular(0.5f, 40.0f);
    Renderer::setColor(0.3f, 0.32f, 0.35f);
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix(); glTranslatef(s * 1.6f, 0.0f, -0.5f); Renderer::drawCube(0.1f, 2.5f, 0.1f); glPopMatrix();
    }
    // Roof
    glPushMatrix(); glTranslatef(0.0f, 2.5f, 0.0f); Renderer::drawCube(3.6f, 0.1f, 1.4f); glPopMatrix();
    // Glass back panel (translucent look via light tint)
    Renderer::setColor(0.55f, 0.70f, 0.78f);
    glPushMatrix(); glTranslatef(0.0f, 0.3f, -0.55f); Renderer::drawCube(3.2f, 2.0f, 0.04f); glPopMatrix();
    // Seat
    Renderer::setColor(0.6f, 0.6f, 0.62f);
    glPushMatrix(); glTranslatef(0.0f, 0.45f, -0.3f); Renderer::drawCube(2.6f, 0.06f, 0.4f); glPopMatrix();
    glPopMatrix();
}

void drawFountain(float x, float z, float time) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    Renderer::setSpecular(0.2f, 16.0f);
    Renderer::setColor(0.72f, 0.70f, 0.66f);
    Renderer::drawCylinder(2.4f, 0.6f, 28);
    // Water surface
    Renderer::setSpecular(0.9f, 90.0f);
    Renderer::setColor(0.25f, 0.48f, 0.68f);
    glPushMatrix();
    glTranslatef(0.0f, 0.62f, 0.0f);
    Renderer::drawDiskXZ(0.0f, 2.15f, 28);
    glPopMatrix();
    // Central column and spray
    Renderer::setSpecular(0.2f, 16.0f);
    Renderer::setColor(0.72f, 0.70f, 0.66f);
    Renderer::drawCylinder(0.25f, 1.6f, 12);
    glTranslatef(0.0f, 1.6f, 0.0f);
    Renderer::drawCylinder(0.8f, 0.15f, 18);
    const float pulse = 0.9f + 0.1f * std::sin(time * 4.0f);
    Renderer::setSpecular(0.9f, 90.0f);
    Renderer::setColor(0.70f, 0.85f, 0.95f);
    glTranslatef(0.0f, 0.15f, 0.0f);
    glScalef(1.0f, pulse, 1.0f);
    Renderer::drawCone(0.35f, 1.2f, 12);
    glPopMatrix();
}

void drawParkingLot(float x0, float z0, float x1, float z1) {
    Renderer::setSpecular(0.05f, 4.0f);
    Renderer::setColor(0.26f, 0.26f, 0.28f);
    Renderer::drawQuadXZ(x0, z0, x1, z1, Config::ROAD_Y);

    // Bays along both long edges (lot is assumed longer in X).
    Renderer::setColor(0.92f, 0.92f, 0.9f);
    const float bay = 2.8f, bayDepth = 5.0f;
    for (float x = x0 + 0.5f; x <= x1 - 0.5f + 1e-3f; x += bay) {
        Renderer::drawQuadXZ(x - 0.06f, z0 + 0.3f, x + 0.06f, z0 + 0.3f + bayDepth, Config::MARKING_Y);
        Renderer::drawQuadXZ(x - 0.06f, z1 - 0.3f - bayDepth, x + 0.06f, z1 - 0.3f, Config::MARKING_Y);
    }
    // Wheel stops
    Renderer::setColor(0.7f, 0.7f, 0.68f);
    for (float x = x0 + 0.5f + bay * 0.5f; x < x1 - 0.5f; x += bay) {
        glPushMatrix(); glTranslatef(x, 0.0f, z0 + 0.9f); Renderer::drawCube(1.6f, 0.15f, 0.25f); glPopMatrix();
        glPushMatrix(); glTranslatef(x, 0.0f, z1 - 0.9f); Renderer::drawCube(1.6f, 0.15f, 0.25f); glPopMatrix();
    }
}

}  // namespace Props
