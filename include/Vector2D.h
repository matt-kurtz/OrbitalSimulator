#pragma once
#include <iostream>

struct Vector2D {
    float x;
    float y;

    float norm();
    Vector2D normalized();
};

void printVector(Vector2D& vec);

// Now, we need to add operators to make vector manipulation easy

Vector2D operator+(const Vector2D& a, const Vector2D& b);
Vector2D operator-(const Vector2D& a, const Vector2D& b);
Vector2D operator*(const Vector2D& v, float k);
Vector2D operator/(const Vector2D& v, float k);