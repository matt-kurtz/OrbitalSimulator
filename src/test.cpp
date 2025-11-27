 /*
    Testing out creating classes and vectors in order to computate needed values
    Will probably have to change Vector2D for graphics
 */


#include <iostream>
#include "Vector2D.h"
#include "Body.h"
#include "Integrator.h"
#include "OrbitUtils.h"



int test_vectors();
int test_gravitational_acceleration();
int test_integrator();

int main() {
    test_integrator();
    return 0;
}

int test_integrator() {
    Body satellite{1000.0f, {6.371e6f + 400e3f, 0}, {0, 0}};
    Body planet{5.97e24f, {0, 0}, {0, 0}};
    float G = 6.67430e-11f;
    float dt = 1.0f;
    
    // Now, we need to calculate tangential velocity so we can get an orbit. Explanation in OrbitUtils.cpp
    satellite.vel = circularOrbitVelocity(planet, satellite.pos, true, G);

    for (int i = 0; i < 1000; i++) {
        eulerStep(satellite, planet, G, dt);
        std::cout << "t=" << i*dt << "s: ";
        printVector(satellite.pos);
        //Vector2D r = satellite.pos - planet.pos;
        //std::cout << "r = " << r.norm() << std::endl;
    }
    std::cout << "End position of satellite: ";
    printVector(satellite.pos);    
    return 0;
}

int test_gravitational_acceleration() {
    Body satellite{1000.0f, {6.371e6f, 0.0f}, {0.0f, 0.0f}}; // mass, pos, vel
    Body planet{5.97e24f, {0.0f, 0.0f}, {0.0f, 0.0f}}; // mass, pos, vel
    float G = 6.67430e-11f;

    Vector2D acc = gravitationalAcceleration(satellite, planet, G);
    std::cout << "Gravitation acceleration acting on satellite: ";
    printVector(acc);
    return 0;
}

int test_vectors() {
    Vector2D test;
    test.x = 15.5555555;
    test.y = 16.0;

    Vector2D normalized_test = test.normalized();
    printVector(normalized_test);

    // Now, test Vector operations
    Vector2D v1{1, 2};
    Vector2D v2{3, 4};

    // Addition
    Vector2D v3 = v1 + v2;
    printVector(v3);

    // Subtraction
    Vector2D v4 = v1 - v2;
    printVector(v4);

    // Mulitiplication by Scalar
    Vector2D v5 = v1 * 5;
    printVector(v5);

    // Division by Scalar
    Vector2D v6 = v1 / 5;
    printVector(v6);

    // Normalizing by 0
    Vector2D v0{0, 0};
    Vector2D safe = v0.normalized();
    printVector(safe);

    // Division by zero test?
    Vector2D v7 = v1 / 0.00;
    printVector(v7);

    return 0;

}
