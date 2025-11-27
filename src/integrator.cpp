#include <iostream>
#include "Body.h"
#include "Vector2D.h"
#include "Integrator.h"

void eulerStep(Body& satellite, const Body& planet, float G, float dt) {
    // Euler's step is as follows:
    // v_new = v_old + a * dt
    // p_new = p_old + v_new * dt


    // 1. Compute acceleration
    Vector2D acc = gravitationalAcceleration(satellite, planet, G);


    // 2. Update velocity (calculate v_new)
    satellite.vel = satellite.vel + acc * dt;

    // 3. Update position (calculate p_new)
    satellite.pos = satellite.pos + satellite.vel * dt;
}