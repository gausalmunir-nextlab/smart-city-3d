#include "environment/Sky.h"

#include "core/GLHeaders.h"

void Sky::render(const Color& top, const Color& horizon, float nightFactor) const {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_POINT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glDepthMask(GL_FALSE);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glBegin(GL_QUADS);
    glColor3f(horizon.r, horizon.g, horizon.b);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(1.0f, 0.0f);
    glColor3f(top.r, top.g, top.b);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(0.0f, 1.0f);
    glEnd();

    if (nightFactor > 0.05f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        for (int i = 0; i < 160; ++i) {
            const float x = MathUtils::hash01(i, 11);
            const float y = 0.35f + 0.65f * MathUtils::hash01(i, 23);
            const float b = 0.5f + 0.5f * MathUtils::hash01(i, 37);
            glColor4f(1.0f, 1.0f, 0.95f, b * nightFactor);
            glVertex2f(x, y);
        }
        glEnd();
    }

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}
