#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>

struct Point
{
    int x;
    int y;
};

int main()
{
    struct Point p1, p2;
    int dx, dy, step;
    float x, y, xinc, yinc;

    int gd = DETECT, gm;

    initgraph(&gd, &gm, "");

    printf("Enter first point (x1 y1): ");
    scanf("%d %d", &p1.x, &p1.y);

    printf("Enter second point (x2 y2): ");
    scanf("%d %d", &p2.x, &p2.y);

    dx = p2.x - p1.x;
    dy = p2.y - p1.y;

    step = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);

    xinc = dx / (float)step;
    yinc = dy / (float)step;

    x = p1.x;
    y = p1.y;

    for (int i = 0; i <= step; i++)
    {
        putpixel((int)round(x), (int)round(y), WHITE);
        x += xinc;
        y += yinc;
    }

    getch();
    closegraph();
    return 0;
}