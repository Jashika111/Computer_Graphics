#include <GL/freeglut.h> // Ensure this header is found by IntelliSense

void display()
{
    // Clear the screen to black
    glClear(GL_COLOR_BUFFER_BIT);

    // Start drawing a triangle
    glBegin(GL_TRIANGLES);
    glColor3f(1.0f, 1.0f, 1.0f); // White color
    glVertex2f(-0.5f, -0.5f);    // Bottom left
    glVertex2f(0.5f, -0.5f);     // Bottom right
    glVertex2f(0.0f, 0.5f);      // Top center
    glEnd();

    // Force the drawing to appear on screen
    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(500, 500);
    glutCreateWindow("My First OpenGL Window");
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}