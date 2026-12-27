#include <GL/freeglut.h>

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);

    // Enable transparency blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Farther rectangle (Blue)
    glColor4f(0.0, 0.0, 1.0, 0.6);

    glBegin(GL_POLYGON);
    glVertex2f(-0.8f, -0.2f);
    glVertex2f(0.0f, -0.2f);
    glVertex2f(0.0f, 0.6f);
    glVertex2f(-0.8f, 0.6f);
    glEnd();

    // Nearer rectangle (Red)
    glColor4f(1.0, 0.0, 0.0, 1.0);

    glBegin(GL_POLYGON);
    glVertex2f(-0.2f, -0.6f);
    glVertex2f(0.6f, -0.6f);
    glVertex2f(0.6f, 0.2f);
    glVertex2f(-0.2f, 0.2f);
    glEnd();

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("A-Buffer Visible Surface Detection");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}