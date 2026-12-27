#define _CRT_SECURE_NO_WARNINGS
#include <GL/freeglut.h>
#include <stdio.h>
#include <math.h>

float V[8][3];
float angle;

void drawCube(float v[8][3])
{
    glBegin(GL_LINES);

    // Front face
    glVertex3fv(v[0]); glVertex3fv(v[1]);
    glVertex3fv(v[1]); glVertex3fv(v[2]);
    glVertex3fv(v[2]); glVertex3fv(v[3]);
    glVertex3fv(v[3]); glVertex3fv(v[0]);

    // Back face
    glVertex3fv(v[4]); glVertex3fv(v[5]);
    glVertex3fv(v[5]); glVertex3fv(v[6]);
    glVertex3fv(v[6]); glVertex3fv(v[7]);
    glVertex3fv(v[7]); glVertex3fv(v[4]);

    // Connecting edges
    glVertex3fv(v[0]); glVertex3fv(v[4]);
    glVertex3fv(v[1]); glVertex3fv(v[5]);
    glVertex3fv(v[2]); glVertex3fv(v[6]);
    glVertex3fv(v[3]); glVertex3fv(v[7]);

    glEnd();
}

void display()
{
    float T[8][3];
    float rad = angle * 3.14159f / 180.0f;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Original cube
    glColor3f(0, 1, 0);
    drawCube(V);

    // Rotation about Z-axis
    for (int i = 0; i < 8; i++)
    {
        float x = V[i][0];
        float y = V[i][1];
        float z = V[i][2];

        T[i][0] = x * cos(rad) - y * sin(rad);
        T[i][1] = x * sin(rad) + y * cos(rad);
        T[i][2] = z;
    }

    // Rotated cube
    glColor3f(1, 0, 0);
    drawCube(T);

    glFlush();
}

void init()
{
    glClearColor(1, 1, 1, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1, 1, 100);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(5, 5, 5, 0, 0, 0, 0, 1, 0);
}

int main(int argc, char **argv)
{
    float temp[8][3] = {
        {-1,-1,-1}, {1,-1,-1}, {1,1,-1}, {-1,1,-1},
        {-1,-1,1},  {1,-1,1},  {1,1,1},  {-1,1,1}
    };

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 3; j++)
            V[i][j] = temp[i][j];

    printf("Enter rotation angle: ");
    scanf("%f", &angle);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Rotation");

    glEnable(GL_DEPTH_TEST);

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}