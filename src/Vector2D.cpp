#include <iostream>
#include "Vector2D.h"

float Vector2D::norm() { return std::sqrt(x*x + y*y); }
Vector2D Vector2D::normalized() {
    float n = norm();
    if (n == 0.0f) {
        return {0.0f, 0.0f};
    }
    return {x/n, y/n};
}
void printVector(Vector2D& vec) {
    std::cout << "x: " << vec.x << "\t y: " << vec.y << std::endl;
}

// Now, we need to add operators to make vector manipulation easy

Vector2D operator+(const Vector2D& a, const Vector2D& b) {
    return {a.x + b.x, a.y + b.y};
}

Vector2D operator-(const Vector2D& a, const Vector2D& b) {
    return {a.x - b.x, a.y - b.y};
}

Vector2D operator*(const Vector2D& v, float k) {
    return {k*v.x, k*v.y};
}

Vector2D operator/(const Vector2D& v, float k) {
    if (k == 0.0f) {
        throw std::runtime_error("Division by zero in Vector2D");
    }
    return {v.x / k, v.y / k};
}