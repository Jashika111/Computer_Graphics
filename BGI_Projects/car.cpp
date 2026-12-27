// Simple Moving Car
#include <graphics.h>
#include <conio.h>
#include <dos.h>

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int x = 50, y = 300;

    while (x < getmaxx() - 120)
    {
        cleardevice();

        // Road
        line(0, 350, getmaxx(), 350);

        // Car body
        rectangle(x, y, x + 100, y + 30);

        // Car roof
        rectangle(x + 20, y - 20, x + 70, y);

        // Wheels
        circle(x + 20, y + 35, 10);
        circle(x + 80, y + 35, 10);

        delay(50);

        x += 5;
    }

    getch();
    closegraph();
    return 0;
}