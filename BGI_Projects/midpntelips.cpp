#include <graphics.h>
#include <stdio.h>
#include <conio.h>
#include <math.h>

/* Function to draw X and Y axes */
void drawAxes(int maxX, int maxY)
{
    /* X-axis */
    line(0, maxY / 2, maxX, maxY / 2);

    /* Y-axis */
    line(maxX / 2, 0, maxX / 2, maxY);

    /* Origin label */
    char origin[] = "O(0,0)";
    outtextxy(maxX / 2 + 5, maxY / 2 + 5, origin);
}

/* Midpoint Ellipse Drawing Algorithm */
void midpointEllipse(int h, int k, int a, int b)
{
    float p1, p2;
    int x = 0;
    int y = b;

    float dx = 2 * b * b * x;
    float dy = 2 * a * a * y;

    /* Plot initial points */
    putpixel(h + x, k + y, WHITE);
    putpixel(h - x, k + y, WHITE);
    putpixel(h + x, k - y, WHITE);
    putpixel(h - x, k - y, WHITE);

    /* Initial decision parameter for Region 1 */
    p1 = (b * b) - (a * a * b) + (0.25 * a * a);

    /* REGION 1 */
    while (dx < dy)
    {
        x++;
        dx = dx + (2 * b * b);

        if (p1 < 0)
        {
            p1 = p1 + dx + (b * b);
        }
        else
        {
            y--;
            dy = dy - (2 * a * a);
            p1 = p1 + dx - dy + (b * b);
        }

        /* Plot symmetry points */
        putpixel(h + x, k + y, WHITE);
        putpixel(h - x, k + y, WHITE);
        putpixel(h + x, k - y, WHITE);
        putpixel(h - x, k - y, WHITE);
    }

    /* Initial decision parameter for Region 2 */
    p2 = (b * b * (x + 0.5) * (x + 0.5)) +
         (a * a * (y - 1) * (y - 1)) -
         (a * a * b * b);

    /* REGION 2 */
    while (y > 0)
    {
        y--;
        dy = dy - (2 * a * a);

        if (p2 > 0)
        {
            p2 = p2 + (a * a) - dy;
        }
        else
        {
            x++;
            dx = dx + (2 * b * b);
            p2 = p2 + dx - dy + (a * a);
        }

        /* Plot symmetry points */
        putpixel(h + x, k + y, WHITE);
        putpixel(h - x, k + y, WHITE);
        putpixel(h + x, k - y, WHITE);
        putpixel(h - x, k - y, WHITE);
    }
}

int main()
{
    int gd = DETECT, gm;

    int h, k; // Center of ellipse
    int a, b; // Semi-major and semi-minor axes

    char path[] = "NULL";
    initgraph(&gd, &gm, path);

    int maxX = getmaxx();
    int maxY = getmaxy();

    /* Draw coordinate axes */
    drawAxes(maxX, maxY);

    /* Input from user */
    printf("Enter center of ellipse (h k): ");
    scanf("%d %d", &h, &k);

    printf("Enter semi-major axis (a): ");
    scanf("%d", &a);

    printf("Enter semi-minor axis (b): ");
    scanf("%d", &b);

    /*
       Convert mathematical coordinates to screen coordinates
       Screen center is treated as origin
    */
    int screenX = maxX / 2 + h;
    int screenY = maxY / 2 - k;

    /* Draw ellipse */
    midpointEllipse(screenX, screenY, a, b);

    getch();
    closegraph();

    return 0;
}