// area filling using flood fill algorithm
#include <graphics.h>
#include <stdio.h>
#include <conio.h>

void floodFill(int x, int y, int oldcolor, int newcolor)
{
    if (getpixel(x, y) == oldcolor)
    {
        putpixel(x, y, newcolor);
        
        floodFill(x + 1, y, oldcolor, newcolor);
        floodFill(x - 1, y, oldcolor, newcolor);
        floodFill(x, y + 1, oldcolor, newcolor);
        floodFill(x, y - 1, oldcolor, newcolor);
    }
}

int main()
{
    int gd = DETECT, gm;
    int x, y;
    char path[] = "NULL";
    initgraph(&gd, &gm, path);
    rectangle(200, 200, 400, 400);
    printf("Enter seed point inside rectangle (x y): ");
    scanf("%d %d", &x, &y);
    floodFill(x, y, WHITE, BLUE);
    getch();
    closegraph();
    return 0;
}