#include "point.h"

point* point::dirArr()
{
    enum Direction { UP, DOWN, LEFT, RIGHT, STAY };
    point* arr = new point[5];
    arr[UP] = point(0, -1);  // up
    arr[DOWN] = point(0, 1);   // down
    arr[LEFT] = point(-1, 0);  // left
    arr[RIGHT] = point(1, 0); // right
    arr[STAY] = point(0, 0); // stay
    return arr;
}