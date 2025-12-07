#pragma once
#include <iostream>
#include "Vector2D.h"

struct Body {
    float mass; // in kg
    Vector2D pos;
    Vector2D vel;
};

Vector2D gravitationalAcceleration(const Body& satellite, const Body& planet, float G);
Vector2D gravitationalAccelerationSmall(const Body& b1, const Body& b2, float G_small); // used for 3-body