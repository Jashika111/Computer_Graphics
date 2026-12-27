// area filling using boundary fill algorithm
#include <graphics.h>
#include <stdio.h>
#include <conio.h>

/* Boundary Fill Function */
void boundaryFill(int x, int y, int boundaryColor, int fillColor)
{
    int currentColor;

    /* Get current pixel color */
    currentColor = getpixel(x, y);

    /*
       Fill only if current pixel is not
       boundary color and not already fill color
    */
    if (currentColor != boundaryColor &&
        currentColor != fillColor)
    {
        /* Fill current pixel */
        putpixel(x, y, fillColor);

        /* Recursive calls for 4-connected neighbors */
        boundaryFill(x + 1, y, boundaryColor, fillColor);
        boundaryFill(x - 1, y, boundaryColor, fillColor);
        boundaryFill(x, y + 1, boundaryColor, fillColor);
        boundaryFill(x, y - 1, boundaryColor, fillColor);
    }
}

int main()
{
    int gd = DETECT, gm;
    int x, y;

    /* Initialize graphics mode */
    char path[] = "NULL";
    initgraph(&gd, &gm, path);

    /* Draw a circle */
    circle(250, 250, 100);

    /* Read seed point */
    printf("Enter seed point inside circle (x y): ");
    scanf("%d %d", &x, &y);

    /* Apply boundary fill */
    boundaryFill(x, y, WHITE, RED);

    getch();
    closegraph();

    return 0;
}