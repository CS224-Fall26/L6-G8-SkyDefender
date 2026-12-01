// File: Coordinates.hpp | Module: Coordinate System (Supporting Class for Aircraft, Enemy, Obstacle, Projectile)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#ifndef COORDINATES_HPP
#define COORDINATES_HPP

#include <iostream>
using namespace std;

class Coordinates {
private:
    float x;
    float y;

public:
    Coordinates();
    Coordinates(float xVal, float yVal);

    float getX() const;
    float getY() const;

    void setX(float xVal);
    void setY(float yVal);
    void setPosition(float xVal, float yVal);

    Coordinates operator+(const Coordinates& other) const;
    bool operator==(const Coordinates& other) const;
};

#endif
