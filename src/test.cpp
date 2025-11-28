 /*
    Testing out creating classes and vectors in order to computate needed values
    Will probably have to change Vector2D for graphics
 */


#include <iostream>
#include "Vector2D.h"
#include "Body.h"
#include "Integrator.h"
#include "OrbitUtils.h"

int test_vector_init();

void euler_step_works();

int main() {

    euler_step_works();

    return 0;
}


void euler_step_works() {
    Body sun{1000.f, {300, 600}, {0, 0}};
    std::vector<Body> bodies;
    for (int i = 0; i < 5; i++) {
        Body satellite;
        satellite.mass = i*20.0f;
        satellite.vel.x = 0;
        if (i % 2 != 0) { satellite.vel.y = i*1.5f; } else { satellite.vel.y = i*-1.5f; }
        satellite.pos.x = 0 + i*10;
        satellite.pos.y = 300.0f;
        bodies.push_back(satellite);
    }
    for (int i = 0; i < 5; i++) {
        eulerStepMultipleBodies(bodies, sun, 1000.0f, 1.0f);
        for (auto& element: bodies) {
            //eulerStep(element, sun, 6.66e-11, 1.0f);
            std::cout << "x: " << element.pos.x << "\t y: " << element.pos.y << std::endl;
        }
    }
}


int test_vector_init() {
    std::cout << "Hello, world di nuovo" << std::endl;
    std::vector<Body> bodies;
    for (int i = 0; i < 5; i++) {
        Body temp;
        temp.mass = i*1000.0f;
        temp.pos.x = i;
        temp.pos.y = i;
        temp.vel.x = i+100;
        temp.vel.y = i+100;
        bodies.push_back(temp);
    }
    for (const auto& element: bodies) {
        std::cout << element.mass << std::endl;
    }

    return 0;
}