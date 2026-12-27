#include <stdio.h>

struct point
{
    int x_coordinate;
    int y_coordinate;
};

int main()
{
    struct point p1, p2;

    printf("Enter the coordinates of starting point:\n");
    printf("x-coordinate: ");
    scanf("%d", &p1.x_coordinate);

    printf("y-coordinate: ");
    scanf("%d", &p1.y_coordinate);

    printf("Enter the coordinates of ending point:\n");
    printf("x-coordinate: ");
    scanf("%d", &p2.x_coordinate);

    printf("y-coordinate: ");
    scanf("%d", &p2.y_coordinate);

    printf("\nStarting Point: (%d, %d)", p1.x_coordinate, p1.y_coordinate);
    printf("\nEnding Point: (%d, %d)", p2.x_coordinate, p2.y_coordinate);

    return 0;
}