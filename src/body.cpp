#include <iostream>
#include "Body.h"
#include "Vector2D.h"

Vector2D gravitationalAcceleration(const Body& satellite, const Body& planet, float G) {
    // Calculates the gravitational acceleration exerted on `satellite` by `planet`.
    //
    // According to Newton's law of universal gravitation:
    //     F = G * (m1 * m2) / r² * r̂
    // where:
    //     - m1 and m2 are the masses of the two bodies,
    //     - r is the vector from the planet to the satellite,
    //     - r̂ is the unit direction vector of r (i.e., normalized r),
    //     - G is the gravitational constant.
    //
    // In simulation, acceleration (a) is computed from force (F) using a = F / m.
    // Since we ultimately want acceleration of the satellite due to the planet,
    // and force direction points from satellite toward planet, the negative sign
    // reverses the direction vector correctly.
    
    Vector2D r = satellite.pos - planet.pos;  // displacement
    float distance = r.norm();

    if (distance == 0.0f) {
        return {0.0f, 0.0f};  // avoids singularity
    }

    Vector2D r_hat = r.normalized();
    return r_hat * (-G * planet.mass / (distance * distance));
}

// New function for small-body gravitational interaction
Vector2D gravitationalAccelerationSmall(const Body& b1, const Body& b2, float G_small) {
    // Compute displacement vector
    Vector2D r = b1.pos - b2.pos;
    float distance = r.norm();

    if (distance == 0.0f) return {0.0f, 0.0f};  // avoid singularity

    Vector2D r_hat = r.normalized();
    return r_hat * (-G_small * b2.mass / (distance * distance));
}