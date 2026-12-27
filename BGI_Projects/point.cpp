// implementation of point clipping
#include <graphics.h>
#include <stdio.h>

int main()
{
    int gd = DETECT, gm;
    int xmin, ymin, xmax, ymax;
    int x, y;

    printf("Enter clipping window (xmin ymin xmax ymax): ");
    scanf("%d%d%d%d", &xmin, &ymin, &xmax, &ymax);

    printf("Enter point (x y): ");
    scanf("%d%d", &x, &y);

    initgraph(&gd, &gm, NULL);

    // Draw clipping window
    rectangle(xmin, ymin, xmax, ymax);

    // Point Clipping condition
    if (x >= xmin && x <= xmax && y >= ymin && y <= ymax)
    {
        printf("Point is INSIDE the window\n");
        putpixel(x, y, WHITE);
    }
    else
    {
        printf("Point is OUTSIDE the window\n");
        putpixel(x, y, RED);
    }

    getch();
    closegraph();
    return 0;
}