/**
 * @file main.cpp
 * @brief `Shape` sınıfıyla oluşturulan daireyi gösterir.
 *
 * P tuşu ve farenin sağ tuşu arka plan rengini değiştirir. ESC veya farenin orta
 * tuşu pencereyi kapatır.
 */

#include "shape.h"

#include <optional>

int main() {
    sf::RenderWindow window(sf::VideoMode({600, 800}), "Shape"); // pencere
    window.setFramerateLimit(60);

    const Shape shape(20.f, {200.f, 200.f}); // şekil
    sf::Color background = sf::Color::Black; // arka plan rengi

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::P) {
                    background = sf::Color(145, 56, 90);
                }
            } else if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Middle) {
                    window.close();
                } else if (mousePressed->button == sf::Mouse::Button::Right) {
                    background = sf::Color(45, 156, 110);
                }
            }
        }

        window.clear(background);
        window.draw(shape.getCircle());
        window.display();
    }
    return 0;
}
