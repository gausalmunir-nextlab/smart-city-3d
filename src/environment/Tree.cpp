#include "environment/Tree.h"

#include "core/GLHeaders.h"
#include "core/MathUtils.h"
#include "core/Renderer.h"

Tree::Tree(float x, float z, float scale, TreeStyle style, int seed)
    : x_(x), z_(z), scale_(scale), style_(style), seed_(seed) {}

void Tree::render() const {
    // Small per-tree colour variation so rows of trees do not look cloned.
    const float v = MathUtils::hash01(seed_, 7) * 0.12f - 0.06f;

    glPushMatrix();
    glTranslatef(x_, 0.0f, z_);
    glScalef(scale_, scale_, scale_);
    Renderer::setSpecular(0.02f, 4.0f);

    Renderer::setColor(0.40f, 0.27f, 0.16f);
    Renderer::drawCylinder(0.22f, style_ == TreeStyle::CONIFER ? 1.6f : 2.4f, 10);

    if (style_ == TreeStyle::ROUND) {
        Renderer::setColor(0.20f + v, 0.48f + v, 0.18f);
        glPushMatrix(); glTranslatef(0.0f, 3.2f, 0.0f); Renderer::drawSphere(1.45f, 14, 10); glPopMatrix();
        Renderer::setColor(0.24f + v, 0.54f + v, 0.20f);
        glPushMatrix(); glTranslatef(0.55f, 3.9f, 0.25f); Renderer::drawSphere(1.0f, 12, 9); glPopMatrix();
        glPushMatrix(); glTranslatef(-0.5f, 3.8f, -0.35f); Renderer::drawSphere(1.05f, 12, 9); glPopMatrix();
    } else {
        Renderer::setColor(0.13f + v, 0.36f + v, 0.17f);
        glPushMatrix(); glTranslatef(0.0f, 1.2f, 0.0f); Renderer::drawCone(1.5f, 2.6f, 14); glPopMatrix();
        Renderer::setColor(0.15f + v, 0.40f + v, 0.19f);
        glPushMatrix(); glTranslatef(0.0f, 2.5f, 0.0f); Renderer::drawCone(1.15f, 2.3f, 14); glPopMatrix();
        glPushMatrix(); glTranslatef(0.0f, 3.7f, 0.0f); Renderer::drawCone(0.8f, 1.8f, 12); glPopMatrix();
    }
    glPopMatrix();
}
