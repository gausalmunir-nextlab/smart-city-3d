#include "core/Renderer.h"

#include "core/GLHeaders.h"

namespace {
GLUquadric* g_quadric = nullptr;

GLUquadric* quadric() {
    if (!g_quadric) {
        g_quadric = gluNewQuadric();
        gluQuadricNormals(g_quadric, GLU_SMOOTH);
    }
    return g_quadric;
}

void emitBox(float x0, float y0, float z0, float x1, float y1, float z1) {
    glBegin(GL_QUADS);
    // +Z (front)
    glNormal3f(0, 0, 1);
    glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    // -Z (back)
    glNormal3f(0, 0, -1);
    glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    // +X (right)
    glNormal3f(1, 0, 0);
    glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
    // -X (left)
    glNormal3f(-1, 0, 0);
    glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    // +Y (top)
    glNormal3f(0, 1, 0);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
    // -Y (bottom)
    glNormal3f(0, -1, 0);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0); glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glEnd();
}
}  // namespace

void Renderer::initialize() { quadric(); }

void Renderer::shutdown() {
    if (g_quadric) {
        gluDeleteQuadric(g_quadric);
        g_quadric = nullptr;
    }
}

void Renderer::drawCube(float width, float height, float depth) {
    const float hw = width * 0.5f, hd = depth * 0.5f;
    emitBox(-hw, 0.0f, -hd, hw, height, hd);
}

void Renderer::drawBoxCentered(float width, float height, float depth) {
    const float hw = width * 0.5f, hh = height * 0.5f, hd = depth * 0.5f;
    emitBox(-hw, -hh, -hd, hw, hh, hd);
}

void Renderer::drawSphere(float radius, int slices, int stacks) {
    gluSphere(quadric(), radius, slices, stacks);
}

void Renderer::drawCylinder(float radius, float height, int slices) {
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);   // GLU cylinders run along +Z; rotate to +Y
    gluCylinder(quadric(), radius, radius, height, slices, 1);
    // bottom cap
    glPushMatrix();
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(quadric(), 0.0, radius, slices, 1);
    glPopMatrix();
    // top cap
    glTranslatef(0.0f, 0.0f, height);
    gluDisk(quadric(), 0.0, radius, slices, 1);
    glPopMatrix();
}

void Renderer::drawCone(float radius, float height, int slices) {
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric(), radius, 0.0, height, slices, 1);
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(quadric(), 0.0, radius, slices, 1);
    glPopMatrix();
}

void Renderer::drawDiskXZ(float innerRadius, float outerRadius, int slices) {
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(quadric(), innerRadius, outerRadius, slices, 1);
    glPopMatrix();
}

void Renderer::drawGround(float width, float depth) {
    const int cells = 40;
    const float x0 = -width * 0.5f, z0 = -depth * 0.5f;
    const float dx = width / cells, dz = depth / cells;
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < cells; ++i) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= cells; ++j) {
            glVertex3f(x0 + j * dx, 0.0f, z0 + i * dz);
            glVertex3f(x0 + j * dx, 0.0f, z0 + (i + 1) * dz);
        }
        glEnd();
    }
}

void Renderer::drawQuadXZ(float x0, float z0, float x1, float z1, float y) {
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(x0, y, z0);
    glVertex3f(x0, y, z1);
    glVertex3f(x1, y, z1);
    glVertex3f(x1, y, z0);
    glEnd();
}

void Renderer::setColor(const Color& c) { glColor4f(c.r, c.g, c.b, c.a); }

void Renderer::setColor(float r, float g, float b, float a) { glColor4f(r, g, b, a); }

void Renderer::setSpecular(float intensity, float shininess) {
    const GLfloat spec[4] = {intensity, intensity, intensity, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void Renderer::setEmission(const Color& c) {
    const GLfloat em[4] = {c.r, c.g, c.b, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
}

void Renderer::clearEmission() {
    const GLfloat none[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none);
}

void Renderer::drawText2D(float x, float y, const std::string& text, void* font) {
    if (!font) font = GLUT_BITMAP_HELVETICA_12;
    glRasterPos2f(x, y);
    glutBitmapString(font, reinterpret_cast<const unsigned char*>(text.c_str()));
}

int Renderer::textWidth(const std::string& text, void* font) {
    if (!font) font = GLUT_BITMAP_HELVETICA_12;
    return glutBitmapLength(font, reinterpret_cast<const unsigned char*>(text.c_str()));
}
