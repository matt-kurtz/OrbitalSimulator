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

void eulerStepMultipleBodies(std::vector<Body> &bodies, const Body& still, float G, float dt) {
    
    for (auto& element: bodies) {
        Vector2D total_acc{0.0f, 0.0f};
        for (const auto& other: bodies) {
            if (&element != &other) {
                total_acc = total_acc + gravitationalAcceleration(element, other, 1.0f); // NOTE: fix += operator for Vector2D
                // G_Small to have the planets pull on each other
            }
        }
        total_acc = total_acc + gravitationalAcceleration(element, still, G);

        element.vel = element.vel + total_acc * dt;
        element.pos = element.pos + element.vel * dt;
    }
    
    /*for (auto& element: bodies) {
        Vector2D acc = gravitationalAcceleration(element, still, G);

        element.vel = element.vel + acc * dt;

        element.pos = element.pos + element.vel * dt;
    } */
}