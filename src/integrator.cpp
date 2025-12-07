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

void rk4(std::vector<Body> &bodies, float G, float dt) {
    int N = bodies.size();

    std::vector<Vector2D> k1_v(N), k2_v(N), k3_v(N), k4_v(N);
    std::vector<Vector2D> k1_p(N), k2_p(N), k3_p(N), k4_p(N);

    // K1
    for (int i = 0; i < N; i++) {
        Vector2D acc{0, 0};
        for (int j = 0; j < N; j++) {
            if (i != j) {
                acc = acc + gravitationalAccelerationSmall(bodies[i], bodies[j], G);
            }
        }
        k1_v[i] = acc;
        k1_p[i] = bodies[i].vel;
    }

    // K2
    std::vector<Body> temp = bodies;
    for (int i = 0; i < N; i++) {
        temp[i].pos = bodies[i].pos + k1_p[i] * (dt * 0.5f);
        temp[i].vel = bodies[i].vel + k1_v[i] * (dt * 0.5f);
    }

    for (int i = 0; i < N; i++) {
        Vector2D acc{0, 0};
        for (int j = 0; j < N; j++) {
            if (i != j) {
                acc = acc + gravitationalAccelerationSmall(temp[i], temp[j], G);
            }
        }
        k2_v[i] = acc;
        k2_p[i] = temp[i].vel;
    }

    // K3
    temp = bodies;
    for (int i = 0; i < N; i++) {
        temp[i].pos = bodies[i].pos + k2_p[i] * (dt * 0.5f);
        temp[i].vel = bodies[i].vel + k2_v[i] * (dt * 0.5f);
    }

    for (int i = 0; i < N; i++) {
        Vector2D acc{0,0};
        for (int j = 0; j < N; j++) {
            if (i != j)
                acc = acc + gravitationalAccelerationSmall(temp[i], temp[j], G);
        }

        k3_v[i] = acc;
        k3_p[i] = temp[i].vel;
    }

    // K4
    temp = bodies;
    for (int i = 0; i < N; i++) {
        temp[i].pos = bodies[i].pos + k3_p[i] * dt;
        temp[i].vel = bodies[i].vel + k3_v[i] * dt;
    }

    for (int i = 0; i < N; i++) {
        Vector2D acc{0,0};
        for (int j = 0; j < N; j++) {
            if (i != j)
                acc = acc + gravitationalAccelerationSmall(temp[i], temp[j], G);
        }

        k4_v[i] = acc;
        k4_p[i] = temp[i].vel;
    }

    // FINAL COMBINATION
    for (int i = 0; i < N; i++) {
        bodies[i].pos = bodies[i].pos + (k1_p[i] + k2_p[i] * 2.0f + k3_p[i] * 2.0f + k4_p[i]) * (dt/6.0f);
        bodies[i].vel = bodies[i].vel + (k1_v[i] + k2_v[i] * 2.0f + k3_v[i] * 2.0f + k4_v[i]) * (dt/6.0f);
    }

}