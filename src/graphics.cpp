#include <SFML/Graphics.hpp>
#include "stdlib.h" // rand()
#include "Vector2D.h"
#include "Body.h"
#include "Integrator.h"
#include "OrbitUtils.h"

const unsigned int WINDOW_WIDTH = 800;
const unsigned int WINDOW_HEIGHT = 600;


int main()
{
    sf::RenderWindow window(sf::VideoMode{sf::Vector2u{WINDOW_WIDTH, WINDOW_HEIGHT}}, "Orbit Simulation");
    srand(time(0));
    // Setting initial conditions
    float G = 100.0f;
    std::vector<Body> bodies;
    int num_of_bodies = 10; // here's where we'll change the number of bodies in simulation

    Body sun{1000.f, {WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f}, {0, 0}};
    sf::CircleShape sunShape(20.f);
    sunShape.setFillColor(sf::Color::Yellow);
    sunShape.setOrigin(sf::Vector2f{20.f, 20.f});

    std::vector<sf::CircleShape> shapes;
     
    // insert starting data for 
    for (int i = 0; i < num_of_bodies; i++) {
        //float randVel = -1.0f + static_cast<float>(rand() % 2000) / 1000.0f; // rand velocity to make it not uniform in the beginning
        Body satellite;
        satellite.mass = i * 20.0f + 1.0f; // avoid 0 mass with the 1.0f
        satellite.vel.x = 0;
        float baseVel = 15.0f; // make sure velocity y direction is not 0
        satellite.vel.y = (i % 2 != 0 ? 1 : -1) * baseVel; // this makes the starting velocity go in opposite directions
        // added randomness for starting velocities
        //satellite.pos.x = 0 + i*10;
        satellite.pos.x = sun.pos.x - 100 - i * 15; // spread them out over the distance (specifically for the fixed dimension)
        satellite.pos.y = WINDOW_HEIGHT / 2.0f;
        bodies.push_back(satellite);
    }
    shapes.reserve(bodies.size());
    for (int i = 0; i < bodies.size(); i++) {
        float radius = 5.f + bodies[i].mass * 0.05f; // size proportional to mass
        sf::CircleShape shape(radius);
        shape.setFillColor(sf::Color::Blue);
        shape.setOrigin(sf::Vector2f{radius, radius});
        shapes.push_back(shape);
    }

    //sf::Vector2f velocity{200.f, 150.f}; // pixels per second

    sf::Clock clock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        float dt = clock.restart().asSeconds(); // time since last frame in seconds
        float simulationSpeed = 8.0f; // multiplier used to speed up or slow down simulation
        dt *= simulationSpeed;

        eulerStepMultipleBodies(bodies, sun, G, dt);
        sunShape.setPosition(sf::Vector2f{sun.pos.x, sun.pos.y});
        for (size_t i = 0; i < bodies.size(); i++) {
            shapes[i].setPosition(sf::Vector2f{bodies[i].pos.x, bodies[i].pos.y});
        }

        // New drawing to window
        window.clear(sf::Color::Black);
        window.draw(sunShape);
        for (auto& shape: shapes) {
            window.draw(shape);
        }
        window.display();

    }
}

