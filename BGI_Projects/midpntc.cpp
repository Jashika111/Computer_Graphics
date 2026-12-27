#include <graphics.h>
#include <stdio.h>
#include <conio.h>

void drawAxes()
{
    int midx = getmaxx() / 2;
    int midy = getmaxy() / 2;

    // X-axis
    line(0, midy, getmaxx(), midy);

    // Y-axis
    line(midx, 0, midx, getmaxy());

    // Labels
    char xLabel[] = "X";
    char yLabel[] = "Y";

    outtextxy(getmaxx() - 20, midy + 10, xLabel);
    outtextxy(midx + 10, 10, yLabel);
}

void drawCircle(int xc, int yc, int x, int y)
{
    int midx = getmaxx() / 2;
    int midy = getmaxy() / 2;

    // Convert mathematical coordinates to screen coordinates
    putpixel(midx + xc + x, midy - (yc + y), WHITE);
    putpixel(midx + xc - x, midy - (yc + y), WHITE);
    putpixel(midx + xc + x, midy - (yc - y), WHITE);
    putpixel(midx + xc - x, midy - (yc - y), WHITE);

    putpixel(midx + xc + y, midy - (yc + x), WHITE);
    putpixel(midx + xc - y, midy - (yc + x), WHITE);
    putpixel(midx + xc + y, midy - (yc - x), WHITE);
    putpixel(midx + xc - y, midy - (yc - x), WHITE);
}

void midpointCircle(int xc, int yc, int r)
{
    int x = 0;
    int y = r;

    int p = 1 - r;

    drawCircle(xc, yc, x, y);

    while (x < y)
    {
        x++;

        if (p < 0)
        {
            p = p + 2 * x + 1;
        }
        else
        {
            y--;
            p = p + 2 * (x - y) + 1;
        }

        drawCircle(xc, yc, x, y);
    }
}

int main()
{
    int gd = DETECT, gm;
    int xc, yc, r;

    char path[] = "NULL";
    initgraph(&gd, &gm, path);

    // Draw coordinate axes
    drawAxes();

    printf("Enter center coordinates (xc, yc): ");
    scanf("%d%d", &xc, &yc);

    printf("Enter radius: ");
    scanf("%d", &r);

    // Draw circle
    midpointCircle(xc, yc, r);

    getch();
    closegraph();

    return 0;
}