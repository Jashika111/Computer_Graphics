// implementation of cohen-sutherland line clipping algorithm
#include <graphics.h>
#include <stdio.h>
#include <conio.h>

#define INSIDE 0
#define LEFT 1
#define RIGHT 2
#define BOTTOM 4
#define TOP 8

int xmin, ymin, xmax, ymax;

// Function to calculate region code
int computeCode(int x, int y)
{
    int code = INSIDE;

    if (x < xmin)
        code |= LEFT;
    else if (x > xmax)
        code |= RIGHT;

    if (y < ymin)
        code |= BOTTOM;
    else if (y > ymax)
        code |= TOP;

    return code;
}

// Cohen Sutherland Line Clipping
void cohenSutherland(int x1, int y1, int x2, int y2)
{
    int code1 = computeCode(x1, y1);
    int code2 = computeCode(x2, y2);

    int accept = 0;

    // Draw original line in RED
    setcolor(RED);
    line(x1, y1, x2, y2);

    while (1)
    {
        // Case 1: Completely Inside
        if ((code1 == 0) && (code2 == 0))
        {
            accept = 1;
            printf("\nLine is Completely Inside");
            break;
        }

        // Case 2: Completely Outside
        else if (code1 & code2)
        {
            printf("\nLine is Completely Outside");
            break;
        }

        // Case 3: Partially Inside
        else
        {
            printf("\nLine is Partially Inside");

            int x, y;

            // Select outside point
            int code_out = code1 ? code1 : code2;

            // Find intersection point
            if (code_out & TOP)
            {
                x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1);
                y = ymax;
            }

            else if (code_out & BOTTOM)
            {
                x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1);
                y = ymin;
            }

            else if (code_out & RIGHT)
            {
                y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1);
                x = xmax;
            }

            else if (code_out & LEFT)
            {
                y = y1 + (y2 - y1) * (xmin - x1) / (x2 - x1);
                x = xmin;
            }

            // Replace outside point with intersection point
            if (code_out == code1)
            {
                x1 = x;
                y1 = y;
                code1 = computeCode(x1, y1);
            }
            else
            {
                x2 = x;
                y2 = y;
                code2 = computeCode(x2, y2);
            }
        }
    }

    // Draw clipped line in GREEN if accepted
    if (accept)
    {
        setcolor(GREEN);
        line(x1, y1, x2, y2);

        printf("\nClipped Line Coordinates:");
        printf("\n(x1, y1) = (%d, %d)", x1, y1);
        printf("\n(x2, y2) = (%d, %d)", x2, y2);
    }
}

int main()
{
    int gd = DETECT, gm;
    int x1, y1, x2, y2;

    printf("===== Cohen Sutherland Line Clipping =====\n");

    // Input clipping window
    printf("\nEnter clipping window coordinates:\n");
    printf("xmin ymin xmax ymax: ");
    scanf("%d%d%d%d", &xmin, &ymin, &xmax, &ymax);

    // Input line coordinates
    printf("\nEnter line endpoints:\n");
    printf("x1 y1 x2 y2: ");
    scanf("%d%d%d%d", &x1, &y1, &x2, &y2);

    char path[] = "NULL";
    initgraph(&gd, &gm, path);

    // Draw clipping window
    setcolor(WHITE);
    rectangle(xmin, ymin, xmax, ymax);

    // Perform clipping
    cohenSutherland(x1, y1, x2, y2);

    getch();
    closegraph();

    return 0;
}