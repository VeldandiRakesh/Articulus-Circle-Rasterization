
#include "MyCanvas.h"

int main(int argc, char** argv)
{
    // Initialize GLUT
    glutInit(&argc, argv);

    // Create canvas
    MyCanvas* canvas = new MyCanvas();

    canvas->create(400, 400, "C++ Coding Challenge");

    // Start GLUT event loop
    glutMainLoop();

    return 0;
}
