#include <SFML/Graphics.hpp>
#include "stdlib.h" // rand()
#include "Vector2D.h"
#include "Body.h"
#include "Integrator.h"
#include "OrbitUtils.h"

const unsigned int WINDOW_WIDTH = 1200;
const unsigned int WINDOW_HEIGHT = 800;


int main()
{
    sf::RenderWindow window(sf::VideoMode{sf::Vector2u{WINDOW_WIDTH, WINDOW_HEIGHT}}, "Orbit Simulation");
    srand(time(0));
    // Setting initial conditions
    float G = 100.0f;
    std::vector<Body> bodies;
    int num_of_bodies = 3; // here's where we'll change the number of bodies in simulation


    std::vector<sf::CircleShape> shapes;
    
    // Classic 3-Body Problem Below
    Body satellite1, satellite2, satellite3;
    satellite1.mass = 100.0f;
    satellite2.mass = 100.0f;
    satellite3.mass = 100.0f;
    satellite1.pos.x = WINDOW_WIDTH / 2.0f;
    satellite1.pos.y = WINDOW_HEIGHT * 0.25f;
    satellite2.pos.x = WINDOW_WIDTH / 4.0f;
    satellite2.pos.y = WINDOW_HEIGHT / 2.0f;
    satellite3.pos.x = WINDOW_WIDTH - (WINDOW_WIDTH/4.0f);
    satellite3.pos.y = WINDOW_HEIGHT / 2.0f;

    satellite1.vel =  {10.0f, 0.0f};
    satellite2.vel =  {0.0f, 10.0f};
    satellite3.vel =  {-10.0f, 0.0f};
    
    bodies.push_back(satellite1);
    bodies.push_back(satellite2);
    bodies.push_back(satellite3);

    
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
        float simulationSpeed = 4.0f; // multiplier used to speed up or slow down simulation
        dt *= simulationSpeed;

        rk4(bodies, G, dt);
        for (size_t i = 0; i < bodies.size(); i++) {
            shapes[i].setPosition(sf::Vector2f{bodies[i].pos.x, bodies[i].pos.y});
        }

        // New drawing to window
        window.clear(sf::Color::Black);
        for (auto& shape: shapes) {
            window.draw(shape);
        }
        window.display();

    }
}

