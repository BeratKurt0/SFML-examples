/**
 * @file sekiller_oyunu.cpp
 * @brief Farklı şekiller çizer; kare WASD tuşlarıyla hareket eder.
 *
 * Kare, dönen üçgene değdiği sürece sarı olur. Çarpışma, şekilleri çevreleyen
 * dikdörtgenlerle hesaplanır; bu yüzden üçgenin köşelerinde biraz erken algılanır.
 * ESC pencereyi kapatır.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>

/** Ekrandaki şekiller ve hareketleri. */
class Shapes {
public:
    Shapes();

    /** @brief Kareyi basılı tuşlara göre taşır, üçgeni döndürür. */
    void update(sf::Vector2f windowSize);

    /** @brief Bütün şekilleri pencereye çizer. */
    void draw(sf::RenderWindow& window) const;

private:
    static constexpr float PIXELS_PER_FRAME = 3.f; ///< Kare başına piksel

    sf::CircleShape circle{50.f, 300};            // 300 noktalı çokgen daire gibi görünür
    sf::CircleShape triangle{50.f, 3};            // 3 noktalı "daire" üçgendir
    sf::RectangleShape square{{100.f, 100.f}};    // kare
    sf::RectangleShape rectangle{{100.f, 200.f}}; // dikdörtgen
    sf::ConvexShape convex{6};                    // konveks çokgen
};

Shapes::Shapes() {
    circle.setOrigin(circle.getGeometricCenter());
    circle.setFillColor(sf::Color::Blue);
    circle.setPosition({300.f, 300.f});
    circle.setOutlineThickness(2.f);
    circle.setOutlineColor(sf::Color::Red);

    square.setOrigin(square.getGeometricCenter());
    square.setFillColor(sf::Color::Green);
    square.setPosition({600.f, 300.f});
    square.setOutlineThickness(5.f);
    square.setOutlineColor(sf::Color::Magenta);

    rectangle.setOrigin(rectangle.getGeometricCenter());
    rectangle.setFillColor(sf::Color::Yellow);
    rectangle.setPosition({300.f, 600.f});
    rectangle.setOutlineThickness(5.f);
    rectangle.setOutlineColor(sf::Color::Cyan);

    triangle.setOrigin(triangle.getGeometricCenter());
    triangle.setFillColor(sf::Color::Blue);
    triangle.setPosition({600.f, 600.f});
    triangle.setOutlineThickness(7.f);
    triangle.setOutlineColor(sf::Color::Red);

    // ConvexShape yalnızca dışbükey çokgenleri doğru çizer. Noktalar çevre
    // boyunca sırayla verilmelidir.
    const sf::Vector2f points[] = {
        {9.f, 15.f}, {49.f, 3.f}, {77.f, 12.f}, {79.f, 60.f}, {55.f, 90.f}, {5.f, 90.f}};
    for (std::size_t i = 0; i < convex.getPointCount(); i++) {
        convex.setPoint(i, points[i]);
    }
    convex.setOrigin(convex.getGeometricCenter());
    convex.setFillColor(sf::Color(22, 22, 202));
    convex.setPosition({900.f, 300.f});
    convex.setOutlineThickness(3.f);
    convex.setOutlineColor(sf::Color(0xFF8888FF)); // RRGGBBAA
}

void Shapes::update(sf::Vector2f windowSize) {
    using Key = sf::Keyboard::Key;

    sf::Vector2f step; // adım
    if (sf::Keyboard::isKeyPressed(Key::A)) step.x -= PIXELS_PER_FRAME;
    if (sf::Keyboard::isKeyPressed(Key::D)) step.x += PIXELS_PER_FRAME;
    if (sf::Keyboard::isKeyPressed(Key::W)) step.y -= PIXELS_PER_FRAME;
    if (sf::Keyboard::isKeyPressed(Key::S)) step.y += PIXELS_PER_FRAME;

    // Karenin merkezi, yarım kenar kadar içeride tutulur; pencereden çıkmaz.
    const sf::Vector2f half = square.getGlobalBounds().size / 2.f; // yarı boyut
    sf::Vector2f position = square.getPosition() + step;           // konum
    position.x = std::clamp(position.x, half.x, windowSize.x - half.x);
    position.y = std::clamp(position.y, half.y, windowSize.y - half.y);
    square.setPosition(position);

    triangle.rotate(sf::degrees(1.f));

    const bool collision = square.getGlobalBounds().findIntersection(triangle.getGlobalBounds()).has_value();
    square.setFillColor(collision ? sf::Color::Yellow : sf::Color::Green);
}

void Shapes::draw(sf::RenderWindow& window) const {
    window.draw(circle);
    window.draw(rectangle);
    window.draw(triangle);
    window.draw(convex);
    window.draw(square); // hareketli şekil en üstte görünsün
}

/** Pencereyi ve ana döngüyü yöneten sınıf. */
class Game {
public:
    Game() : window(sf::VideoMode({1280, 800}), "Hydra", sf::Style::Titlebar | sf::Style::Close) {
        window.setFramerateLimit(60);
    }

    /** @brief Pencere kapanana kadar oyunu çalıştırır. */
    void run() {
        while (window.isOpen()) {
            handleEvents();
            // Pencere arka plandayken basılan tuşlar kareyi oynatmasın.
            if (window.hasFocus()) {
                shapes.update(sf::Vector2f(window.getSize()));
            }
            window.clear(sf::Color::Black);
            shapes.draw(window);
            window.display();
        }
    }

private:
    void handleEvents() {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyReleased>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
        }
    }

    sf::RenderWindow window; // pencere
    Shapes shapes;           // şekiller
};

int main() {
    Game game; // oyun
    game.run();
    return 0;
}
