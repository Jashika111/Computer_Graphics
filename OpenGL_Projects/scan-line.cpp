#include <GL/glut.h>
#include <stdlib.h>

struct Polygon
{
    float x1, y1, x2, y2, x3, y3, x4, y4;
    float r, g, b;
    struct Polygon *next;
};

struct Polygon *head = NULL;

// Insert polygon at the end of the linked list
void insertPolygon(float x1, float y1, float x2, float y2,
                   float x3, float y3, float x4, float y4,
                   float r, float g, float b)
{
    struct Polygon *newNode = (struct Polygon *)malloc(sizeof(struct Polygon));

    newNode->x1 = x1;
    newNode->y1 = y1;
    newNode->x2 = x2;
    newNode->y2 = y2;
    newNode->x3 = x3;
    newNode->y3 = y3;
    newNode->x4 = x4;
    newNode->y4 = y4;

    newNode->r = r;
    newNode->g = g;
    newNode->b = b;
    newNode->next = NULL;

    if (head == NULL)
        head = newNode;
    else
    {
        struct Polygon *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    struct Polygon *temp = head;

    while (temp != NULL)
    {
        glColor3f(temp->r, temp->g, temp->b);

        glBegin(GL_POLYGON);
        glVertex2f(temp->x1, temp->y1);
        glVertex2f(temp->x2, temp->y2);
        glVertex2f(temp->x3, temp->y3);
        glVertex2f(temp->x4, temp->y4);
        glEnd();

        temp = temp->next;
    }

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 500);
    glutCreateWindow("Scan-Line Visible Surface Detection");

    glClearColor(1, 1, 1, 1);

    // Back surface (Blue)
    insertPolygon(-0.7, -0.2,
                  0.4, -0.2,
                  0.4, 0.6,
                  -0.7, 0.6,
                  0, 0, 1);

    // Front surface (Red)
    insertPolygon(-0.2, -0.6,
                  0.8, -0.6,
                  0.8, 0.2,
                  -0.2, 0.2,
                  1, 0, 0);

    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}