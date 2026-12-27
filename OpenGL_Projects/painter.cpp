#include <GL/freeglut.h>

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw farthest object first (Blue Rectangle)
    glColor3f(0.0, 0.0, 1.0);

    glBegin(GL_POLYGON);
    glVertex2f(-0.8f, -0.2f);
    glVertex2f(0.2f, -0.2f);
    glVertex2f(0.2f, 0.7f);
    glVertex2f(-0.8f, 0.7f);
    glEnd();

    // Draw middle object (Green Rectangle)
    glColor3f(0.0, 1.0, 0.0);

    glBegin(GL_POLYGON);
    glVertex2f(-0.4f, -0.6f);
    glVertex2f(0.6f, -0.6f);
    glVertex2f(0.6f, 0.3f);
    glVertex2f(-0.4f, 0.3f);
    glEnd();

    // Draw nearest object last (Red Rectangle)
    glColor3f(1.0, 0.0, 0.0);

    glBegin(GL_POLYGON);
    glVertex2f(-0.1f, -0.4f);
    glVertex2f(0.8f, -0.4f);
    glVertex2f(0.8f, 0.5f);
    glVertex2f(-0.1f, 0.5f);
    glEnd();

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Painter's Algorithm");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}