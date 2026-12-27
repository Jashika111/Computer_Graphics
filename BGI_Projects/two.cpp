// two dimensional transformation
#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>

#define MAX 20

int x[MAX], y[MAX];   // Original vertices
int tx[MAX], ty[MAX]; // Transformed vertices

// Draw polygon using setcolor
void drawPolygon(int n, int px[], int py[], int color)
{
    int i;
    setcolor(color); // Set line color
    for (i = 0; i < n; i++)
    {
        line(px[i], py[i], px[(i + 1) % n], py[(i + 1) % n]);
    }
}

int main()
{
    int gd = DETECT, gm;
    int n, i, choice;
    int tx_val, ty_val;
    float sx, sy, angle;
    int pivotX, pivotY;
    float shx, shy;

    /* Input before graphics */
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter polygon vertices (x y):\n");
    for (i = 0; i < n; i++)
        scanf("%d %d", &x[i], &y[i]);

    printf("\nChoose Transformation:\n");
    printf("1. Translation\t2. Scaling\t3. Rotation\t4. Reflection\t5. Shearing\n");
    scanf("%d", &choice);

    /* Initialize graphics */
    char path[] = "NULL";
    initgraph(&gd, &gm, path);

    /* Draw original polygon */
    drawPolygon(n, x, y, WHITE);

    switch (choice)
    {
    case 1: // Translation
        printf("Enter translation tx ty: ");
        scanf("%d %d", &tx_val, &ty_val);
        for (i = 0; i < n; i++)
        {
            tx[i] = x[i] + tx_val;
            ty[i] = y[i] + ty_val;
        }
        drawPolygon(n, tx, ty, GREEN);
        break;

    case 2: // Scaling
        printf("Enter scaling factors Sx Sy: ");
        scanf("%f %f", &sx, &sy);
        printf("Enter pivot point xp yp: ");
        scanf("%d %d", &pivotX, &pivotY);
        for (i = 0; i < n; i++)
        {
            tx[i] = sx * (x[i] - pivotX) + pivotX;
            ty[i] = sy * (y[i] - pivotY) + pivotY;
        }
        drawPolygon(n, tx, ty, GREEN);
        break;

    case 3: // Rotation
        printf("Enter rotation angle (degrees): ");
        scanf("%f", &angle);
        printf("Enter pivot point xp yp: ");
        scanf("%d %d", &pivotX, &pivotY);
        angle = angle * 3.14159265 / 180; // Convert to radians
        for (i = 0; i < n; i++)
        {
            tx[i] = (x[i] - pivotX) * cos(angle) - (y[i] - pivotY) * sin(angle) + pivotX;
            ty[i] = (x[i] - pivotX) * sin(angle) + (y[i] - pivotY) * cos(angle) + pivotY;
        }
        drawPolygon(n, tx, ty, GREEN);
        break;

    case 4: // Reflection
    {
        int axis, k;

        printf("Reflection about:\n");
        printf("1. Vertical line x = k\t");
        printf("2. Horizontal line y = k\t");
        printf("3. Line y = x\n");
        scanf("%d", &axis);

        if (axis == 1 || axis == 2)
        {
            printf("Enter value of k: ");
            scanf("%d", &k);
        }

        for (i = 0; i < n; i++)
        {
            if (axis == 1) // Vertical line x = k
            {
                tx[i] = 2 * k - x[i];
                ty[i] = y[i];
            }
            else if (axis == 2) // Horizontal line y = k
            {
                tx[i] = x[i];
                ty[i] = 2 * k - y[i];
            }
            else if (axis == 3) // Line y = x
            {
                tx[i] = y[i];
                ty[i] = x[i];
            }
            else // Invalid option
            {
                tx[i] = x[i];
                ty[i] = y[i];
            }
        }

        drawPolygon(n, tx, ty, GREEN);
        break;
    }

    case 5: // Shearing
        printf("Enter X-shear (shx) and Y-shear (shy): ");
        scanf("%f %f", &shx, &shy);
        for (i = 0; i < n; i++)
        {
            tx[i] = x[i] + shx * y[i];
            ty[i] = y[i] + shy * x[i];
        }
        drawPolygon(n, tx, ty, GREEN);
        break;

    default:
        printf("Invalid choice\n");
    }

    getch();
    closegraph();
    return 0;
}