// 3d transformation
#define _CRT_SECURE_NO_WARNINGS
#include <GL/freeglut.h>
#include <stdio.h>
#include <math.h>

float V[8][3];
int choice;

float tx, ty, tz;
float sx = 1, sy = 1, sz = 1;
float angle;
float rad;
// ?? Origin at center

// Draw cube using edges
void drawCube(float v[8][3])
{
    glBegin(GL_LINES);

    // front face
    glVertex3fv(v[0]);
    glVertex3fv(v[1]);
    glVertex3fv(v[1]);
    glVertex3fv(v[2]);
    glVertex3fv(v[2]);
    glVertex3fv(v[3]);
    glVertex3fv(v[3]);
    glVertex3fv(v[0]);

    // back face
    glVertex3fv(v[4]);
    glVertex3fv(v[5]);
    glVertex3fv(v[5]);
    glVertex3fv(v[6]);
    glVertex3fv(v[6]);
    glVertex3fv(v[7]);
    glVertex3fv(v[7]);
    glVertex3fv(v[4]);

    // connecting edges
    glVertex3fv(v[0]);
    glVertex3fv(v[4]);
    glVertex3fv(v[1]);
    glVertex3fv(v[5]);
    glVertex3fv(v[2]);
    glVertex3fv(v[6]);
    glVertex3fv(v[3]);
    glVertex3fv(v[7]);

    glEnd();
}

// Apply transformations manually
void transform()
{
    float T[8][3];

    for (int i = 0; i < 8; i++)
    {
        float x = V[i][0];
        float y = V[i][1];
        float z = V[i][2];

        // Translation
        if (choice == 1)
        {
            T[i][0] = x + tx;
            T[i][1] = y + ty;
            T[i][2] = z + tz;
        }

        // Scaling
        else if (choice == 2)
        {
            T[i][0] = x * sx;
            T[i][1] = y * sy;
            T[i][2] = z * sz;
        }

        // Rotation (Z-axis)
        else if (choice == 3)
        {
            rad = angle * 3.14159f / 180.0f;

            T[i][0] = (float)(x * cos(rad) - y * sin(rad));
            T[i][1] = (float)(x * sin(rad) + y * cos(rad));
            T[i][2] = z;
        }

        // Reflection (XY plane)
        else if (choice == 4)
        {
            T[i][0] = x - 2.5;
            T[i][1] = y;
            T[i][2] = -z;
        }

        // Shearing (X-shear)
        else if (choice == 5)
        {
            T[i][0] = x + 0.5f * y;
            T[i][1] = y;
            T[i][2] = z;
        }
    }

    glColor3f(1, 0, 0);
    drawCube(T);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glColor3f(0, 1, 0);
    drawCube(V); // original cube

    transform(); // transformed cube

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
    // Cube vertices
    float temp[8][3] = {
        {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1}, {-1, -1, 1}, {1, -1, 1}, {1, 1, 1}, {-1, 1, 1}};

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 3; j++)
            V[i][j] = temp[i][j];

    printf("\n1 Translation\n2 Scaling\n3 Rotation (Z-axis)\n4 Reflection\n5 Shearing");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter tx ty tz: ");
        scanf("%f%f%f", &tx, &ty, &tz);
    }
    else if (choice == 2)
    {
        printf("Enter sx sy sz: ");
        scanf("%f%f%f", &sx, &sy, &sz);
    }
    else if (choice == 3)
    {
        printf("Enter angle: ");
        scanf("%f", &angle);
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Manual Transformations");

    glEnable(GL_DEPTH_TEST);

    init();

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}