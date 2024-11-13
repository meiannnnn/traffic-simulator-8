// src/main.cpp
#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Simple SFML Scene");

    // Set up the road
    sf::RectangleShape road(sf::Vector2f(800, 100));
    road.setPosition(0, 500);
    road.setFillColor(sf::Color(50, 50, 50));

    // Set up the building
    sf::RectangleShape building(sf::Vector2f(100, 300));
    building.setPosition(600, 200);
    building.setFillColor(sf::Color(150, 75, 0));

    // Set up the car body
    sf::RectangleShape carBody(sf::Vector2f(120, 50));
    carBody.setPosition(200, 450);
    carBody.setFillColor(sf::Color::Blue);

    // Set up the car wheels
    sf::CircleShape wheel1(15);
    wheel1.setFillColor(sf::Color::Black);
    wheel1.setPosition(210, 490);

    sf::CircleShape wheel2(15);
    wheel2.setFillColor(sf::Color::Black);
    wheel2.setPosition(285, 490);

    // Main loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Clear the window
        window.clear(sf::Color::White);

        // Draw the objects
        window.draw(road);
        window.draw(building);
        window.draw(carBody);
        window.draw(wheel1);
        window.draw(wheel2);

        // Display what has been drawn
        window.display();
    }

    return 0;
}
