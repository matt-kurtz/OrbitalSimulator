#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode{sf::Vector2u{800, 600}}, "My Window");

    sf::CircleShape circle(50.f);
    circle.setFillColor(sf::Color::Green);
    circle.setPosition(sf::Vector2f{100.f, 100.f}); // <- vector now

    sf::RectangleShape rectangle(sf::Vector2f{120.f, 60.f});
    rectangle.setFillColor(sf::Color::Red);
    rectangle.setPosition(sf::Vector2f{300.f, 200.f}); // <- vector now

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color::Black);
        window.draw(circle);
        window.draw(rectangle);
        window.display();
    }
}

