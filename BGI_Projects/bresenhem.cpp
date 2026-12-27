#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
void bresenhamLine(int x1, int y1, int x2, int y2)
{
    int dx, dy, p, x, y, i;
    dx = abs(x2 - x1);
    dy = abs(y2 - y1);
    x = x1;
    y = y1;
    // Plot first point
    putpixel(x, y, WHITE);
    // Case 1: slope |m| < 1
    if (dy < dx)
    {
        p = 2 * dy - dx;
        for (i = 0; i < dx; i++)
        {
            x++;
            if (p < 0)
            {
                p = p + 2 * dy;
            }
            else
            {
                if ((x2 - x1 > 0 && y2 - y1 > 0) || (x2 - x1 < 0 && y2 - y1 < 0))
                    y++;
                else
                    y--;

                p = p + 2 * dy - 2 * dx;
            }

            putpixel(x, y, WHITE);
        }
    }
    // Case 2: slope |m| >= 1
    else
    {
        p = 2 * dx - dy;

        for (i = 0; i < dy; i++)
        {
            y++;

            if (p < 0)
            {
                p = p + 2 * dx;
            }
            else
            {
                if ((x2 - x1 > 0 && y2 - y1 > 0) || (x2 - x1 < 0 && y2 - y1 < 0))
                    x++;
                else
                    x--;

                p = p + 2 * dx - 2 * dy;
            }

            putpixel(x, y, WHITE);
        }
    }
}
int main()
{
    int gd = DETECT, gm;
    int x1, y1, x2, y2;
    char path[] = "NULL";
    initgraph(&gd, &gm, path);
    printf("Enter x1 y1: ");
    scanf("%d %d", &x1, &y1);
    printf("Enter x2 y2: ");
    scanf("%d %d", &x2, &y2);
    bresenhamLine(x1, y1, x2, y2);
    getch();
    closegraph();
    return 0;
}