#include <SFML/Graphics.hpp>
#include <iostream>

void add(sf::RenderWindow& window, float x, float y, float g) {
    sf::CircleShape Red(50.f), White(20.f);
    Red.setPosition(x, y);
    Red.setFillColor(sf::Color(204, 40, 40));

    White.setFillColor(sf::Color::White);
    White.setPosition(x + 30.f, y + 30.f);
    White.setOutlineColor(sf::Color::Black);
    White.setOutlineThickness(6.f);

    sf::RectangleShape rectangle(sf::Vector2f(120.f, 15.f));
    rectangle.setFillColor(sf::Color(75, 75, 75));
    rectangle.setOrigin(0.f, 7.5f);
    rectangle.setPosition(325.f, 300.f);
    rectangle.setRotation(g);

	window.draw(rectangle);
    window.draw(Red);
    window.draw(White);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(650, 600), "SFML drawing");
    window.setFramerateLimit(60);

    sf::CircleShape circle(35.f), White(18.f);
    circle.setPosition(293.f, 270.f);
    circle.setFillColor(sf::Color(50, 50, 50));

    White.setFillColor(sf::Color::White);
    White.setPosition(310.5f, 287.5f);


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) 
                window.close();
        }
        window.clear(sf::Color(210, 210, 210));

        add(window, 215.f, 146.f, -120.f);
		add(window, 395.f, 250.f, 0.f);
        add(window, 215.f, 354.f, 128.f);
		window.draw(circle);
		window.draw(White);

        window.display();
    }
    return 0;
}
