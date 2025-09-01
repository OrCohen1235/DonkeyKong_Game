#pragma once
#include <Windows.h>
#include <iostream>
class point
{
private:
    int x, y;
public:

    // Constructor that takes two parameters
    point(int _x, int _y) : x(_x), y(_y) {}

    // Default constructor (without parameters)
    point() : x(0), y(0) {}  // Initializes x and y to default values (0)

    point operator+(const point& other)
    {
        return point(x + other.x, y + other.y);  // Returns a new point object
    }
    point operator-(const point& other)
    {
        return point(x - other.x, y - other.y);  // Returns a new point object
    }

    point& operator+=(const point& other)
    {
        this->x += other.x;
        this->y += other.y;
        return *this;  // Returns the current object after modification
    }

    point& operator=(const point& other)
    {
        this->x = other.x;
        this->y = other.y;
        return *this;  // Returns the current object after modification
    }

    bool operator<=(const point& other)
    {
        // If the x and y of the current object are less than or equal to the other object
        if ((this->x <= other.x) && (this->y <= other.y))
            return true;
        return false;
    }

    bool operator>=(const point& other)
    {
        // If the x and y of the current object are greater than or equal to the other object
        if ((this->x >= other.x) && (this->y == other.y))  // This should fix the y comparison
            return true;
        return false;
    }

    bool operator==(const point& other)
    {
        // If the x and y of the current object are equal to the other object
        if ((this->x == other.x) && (this->y == other.y))  // This should fix the y comparison
            return true;
        return false;
    }
    bool operator!=(const point& other)
    {
        // If the x and y of the current object are equal to the other object
        if ((this->x != other.x) && (this->y != other.y))  // This should fix the y comparison
            return true;
        return false;
    }

    // Function to return the direction array
    point* dirArr();

    void setPos(int start_x, int start_y)
    {
        x = start_x;
        y = start_y;
    }

    void changeX(int x1)
    {
        x += x1;
    }

    void changeY(int y1)
    {
        y += y1;
    }

    int getX() const
    {
        return x;
    }

    int getY() const
    {
        return y;
    }
};
