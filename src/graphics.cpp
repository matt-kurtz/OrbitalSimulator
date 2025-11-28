#include <SFML/Graphics.hpp>
#include "Vector2D.h"
#include "Body.h"
#include "Integrator.h"
#include "OrbitUtils.h"
int main()
{
    sf::RenderWindow window(sf::VideoMode{sf::Vector2u{800, 600}}, "Orbit Simulation");

    // Setting initial conditions
    float G = 100.0f;
    std::vector<Body> bodies;
    int num_of_bodies = 10; // here's where we'll change the number of bodies in simulation

    Body sun{1000.f, {400, 300}, {0, 0}};
    sf::CircleShape sunShape(20.f);
    sunShape.setFillColor(sf::Color::Yellow);
    sunShape.setOrigin(sf::Vector2f{20.f, 20.f});

    std::vector<sf::CircleShape> shapes;
    shapes.reserve(bodies.size()); // 
    
    // insert starting data for 
    for (int i = 0; i < num_of_bodies; i++) {
        Body satellite;
        satellite.mass = i*20.0f;
        satellite.vel.x = 0;
        if (i % 2 != 0) { satellite.vel.y = i*1.5f; } else { satellite.vel.y = i*-1.5f; } // this makes the starting velocity go in opposite directions
        satellite.pos.x = 0 + i*10;
        satellite.pos.y = 300.0f;
        bodies.push_back(satellite);
    }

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

