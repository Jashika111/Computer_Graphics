#include <graphics.h>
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
    float x, y;
    int gd = DETECT, gm;
    char path[] = "NULL";
    initgraph(&gd, &gm, path);
    float xinc, yinc;
    printf("Enter the coordinates of the first point (x1 y1): ");
    scanf("%d %d", &p1.x, &p1.y);
    printf("Enter the coordinates of the second point (x2 y2): ");
    scanf("%d %d", &p2.x, &p2.y);

    dx = p2.x - p1.x;
    dy = p2.y - p1.y;

    if (abs(dx) > abs(dy))
    {
        step = abs(dx);
    }
    else
    {
        step = abs(dy);
    }
    xinc = dx / (float)step;
    yinc = dy / (float)step;

    x = p1.x;
    y = p1.y;
    for (int i = 0; i < step; i++)
    {
        putpixel(round(x), round(y), WHITE);
        x += xinc;
        y += yinc;
    }
    getch();
    closegraph();
    return 0;
}