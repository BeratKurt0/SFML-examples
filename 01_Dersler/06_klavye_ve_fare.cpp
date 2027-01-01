/**
 * @file 06_klavye_ve_fare.cpp
 * @brief Ders 6: Tuşun o anki durumunu okuma, akıcı hareket ve fareyi izleme.
 * @author Berat Kurt
 *
 * ## Olay mı, anlık durum mu?
 *
 * | | Olay (`KeyPressed`) | Anlık durum (`isKeyPressed`) |
 * |---|---|---|
 * | Sorusu | Az önce basıldı mı? | Şu anda basılı mı? |
 * | Ne sıklıkta? | Basınca bir kez, sonra tekrar | Her karede |
 * | Uygun olduğu iş | Zıplama, menü, duraklatma | Yürüme, sürekli ateş |
 *
 * Yürüme olayla yapılırsa cisim basınca bir adım atar, yarım saniye bekler, sonra
 * kesik kesik gider. Klavyede bir harfe basılı tutunca olan da budur.
 *
 * ## Çapraz hareket
 *
 * Aynı anda sağa ve aşağı basılınca yön (1, 1) olur; uzunluğu √2 ≈ 1,41'dir ve
 * cisim çaprazda daha hızlı gider. `normalized()` yönü 1 uzunluğuna indirir.
 * Uzunluğu 0 olan yön normalize edilemez, bu yüzden önce denetlenir.
 *
 * ## Fare konumu
 *
 * `sf::Mouse::getPosition(window)` pencereye göre pikseli verir. Kamera
 * kullanılıyorsa `window.mapPixelToCoords(...)` ile dünya konumuna çevrilir.
 *
 * ## Bu program
 *
 * Gemi WASD veya ok tuşlarıyla hareket eder, burnu fareye bakar. Sol tuş basılıyken
 * rengi değişir.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>

const sf::Vector2f AREA(800.f, 600.f); // oyun alanı
const float SPEED = 350.f;             // hız (saniyede piksel)

/** @brief Basılı tuşlardan yön hesaplar; hiçbiri basılı değilse (0, 0). */
sf::Vector2f readDirection() {
    using Key = sf::Keyboard::Key;
    const auto isDown = [](Key first, Key second) {
        return sf::Keyboard::isKeyPressed(first) || sf::Keyboard::isKeyPressed(second);
    };

    sf::Vector2f direction; // yön
    if (isDown(Key::A, Key::Left)) direction.x -= 1.f;
    if (isDown(Key::D, Key::Right)) direction.x += 1.f;
    if (isDown(Key::W, Key::Up)) direction.y -= 1.f;
    if (isDown(Key::S, Key::Down)) direction.y += 1.f;
    return direction.lengthSquared() > 0.f ? direction.normalized() : direction;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(AREA)), "Klavye ve Fare"); // pencere
    window.setFramerateLimit(60);

    sf::ConvexShape ship(4); // gemi; burnu sağa (0 dereceye) bakar
    ship.setPoint(0, {60.f, 25.f});
    ship.setPoint(1, {0.f, 50.f});
    ship.setPoint(2, {12.f, 25.f});
    ship.setPoint(3, {0.f, 0.f});
    ship.setOrigin({25.f, 25.f});
    ship.setPosition(AREA / 2.f);

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.1f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (window.hasFocus()) { // başka pencerede yazılan tuşlar gemiyi oynatmasın
            sf::Vector2f position = ship.getPosition() + readDirection() * SPEED * deltaTime; // konum
            position.x = std::clamp(position.x, 25.f, AREA.x - 25.f);
            position.y = std::clamp(position.y, 25.f, AREA.y - 25.f);
            ship.setPosition(position);

            const sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window)); // fare
            const sf::Vector2f toMouse = mouse - position; // gemiden fareye
            if (toMouse.lengthSquared() > 0.f) {
                ship.setRotation(toMouse.angle());
            }
        }
        const bool firing = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left); // ateş ediyor mu?
        ship.setFillColor(firing ? sf::Color(255, 140, 60) : sf::Color(120, 200, 255));

        window.clear(sf::Color(20, 20, 35));
        window.draw(ship);
        window.display();
    }
    return 0;
}
