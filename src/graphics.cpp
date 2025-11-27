#include <SFML/Graphics.hpp>
#include "Vector2D.h"
#include "Body.h"
#include "Integrator.h"
#include "OrbitUtils.h"
int main()
{
    sf::RenderWindow window(sf::VideoMode{sf::Vector2u{800, 600}}, "Orbit Simulation");

    Body sun{1000.0f, {400, 300}, {0, 0}};
    Body earth{1.0f, {200, 300}, {0, 20}};
    Body moon{0.1f, {earth.pos.x + 30, earth.pos.y}, {1.0f, 1.0f}};
    float G = 100.0f;
    //float dt = 0.01f;
    //std::vector<Body> bodies{sun, earth};
    
    // Sun
    sf::CircleShape sunShape(20.f);
    sunShape.setFillColor(sf::Color::Yellow);
    sunShape.setOrigin(sf::Vector2f{20.f, 20.f});
    // Earth
    sf::CircleShape earthShape(10.f);
    earthShape.setFillColor(sf::Color::Blue);
    earthShape.setOrigin(sf::Vector2f{10.f, 10.f});
    // Moon
    sf::CircleShape moonShape(5.f);
    moonShape.setFillColor(sf::Color::White);
    moonShape.setOrigin(sf::Vector2f{5.f, 5.f});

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
        eulerStep(earth, sun, G, dt);
        eulerStep(moon, earth, 10000.f, dt);
        eulerStep(moon, sun, G, dt);
        sunShape.setPosition(sf::Vector2f{sun.pos.x, sun.pos.y});
        earthShape.setPosition(sf::Vector2f{earth.pos.x, earth.pos.y});
        moonShape.setPosition(sf::Vector2f{moon.pos.x, moon.pos.y});
        

        window.clear(sf::Color::Black);
        window.draw(sunShape);
        window.draw(earthShape);
        window.draw(moonShape);
        window.display();
    }
}

