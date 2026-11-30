// Smart City 3D Simulation
// C++17 / OpenGL fixed pipeline / FreeGLUT / GLU

#include "core/Application.h"

int main(int argc, char** argv) {
    Application& app = Application::getInstance();
    app.initialize(argc, argv);
    app.run();
    app.shutdown();
    return 0;
}
