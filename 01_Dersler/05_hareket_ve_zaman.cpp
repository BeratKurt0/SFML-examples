/**
 * @file 05_hareket_ve_zaman.cpp
 * @brief Ders 5: Hız, kare süresi (delta time) ve kenardan sekme.
 * @author Berat Kurt
 *
 * ## Sorun
 *
 * Her karede `x += 5` yazarsak hız bilgisayara bağlı olur: saniyede 60 kare çizen
 * bilgisayarda cisim 300, 144 kare çizende 720 piksel gider.
 *
 * ## Çözüm: kare süresi
 *
 * Önceki kareden bu yana geçen süre ölçülür ve hızla çarpılır:
 *
 * ```
 * yol = hız x süre
 * position += velocity * deltaTime;
 * ```
 *
 * Artık hız "kare başına piksel" değil "**saniyede piksel**" olur ve her
 * bilgisayarda aynıdır.
 *
 * @image html kare_suresi.svg "Kare süresi"
 *
 * | Sınıf / metot              | Görevi                                       |
 * |----------------------------|----------------------------------------------|
 * | `sf::Clock`                | Süreölçer; oluşturulunca başlar              |
 * | `clock.restart()`          | Geçen süreyi verir ve sıfırdan başlatır      |
 * | `clock.getElapsedTime()`   | Geçen süreyi verir, sıfırlamaz               |
 * | `time.asSeconds()`         | Süreyi saniye olarak verir (`float`)         |
 *
 * Pencere sürüklenirken program durur ve süre çok büyür; cisim duvarın içinden
 * geçebilir. Bu yüzden süreye bir üst sınır konur.
 *
 * ## Bu program
 *
 * Sarı top kare süresiyle, kırmızı top "kare başına piksel" ile hareket eder.
 * Boşluk tuşu kare hızını 60 ile 20 arasında değiştirir: yalnızca kırmızı yavaşlar.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>

const float RADIUS = 25.f; // yarıçap

/** @brief Top kenara değdiyse yönünü çevirir ve içeride tutar. */
void bounce(sf::CircleShape& ball, float& velocity, float width) {
    sf::Vector2f position = ball.getPosition(); // konum
    if (position.x < RADIUS || position.x > width - RADIUS) {
        velocity = -velocity;
        position.x = std::clamp(position.x, RADIUS, width - RADIUS);
        ball.setPosition(position);
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 400}), "Hareket (Bosluk: kare hizi)"); // pencere
    bool slow = false; // yavaş mod
    window.setFramerateLimit(60);

    sf::CircleShape timedBall(RADIUS); // süreye göre giden top
    timedBall.setOrigin({RADIUS, RADIUS});
    timedBall.setFillColor(sf::Color::Yellow);
    timedBall.setPosition({100.f, 130.f});
    float timedVelocity = 300.f; // saniyede piksel

    sf::CircleShape frameBall(RADIUS); // kareye göre giden top
    frameBall.setOrigin({RADIUS, RADIUS});
    frameBall.setFillColor(sf::Color::Red);
    frameBall.setPosition({100.f, 270.f});
    float frameVelocity = 5.f; // kare başına piksel

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.1f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Space) {
                    slow = !slow;
                    window.setFramerateLimit(slow ? 20 : 60);
                }
            }
        }

        timedBall.move({timedVelocity * deltaTime, 0.f});
        frameBall.move({frameVelocity, 0.f});
        bounce(timedBall, timedVelocity, 800.f);
        bounce(frameBall, frameVelocity, 800.f);

        window.clear(sf::Color(30, 30, 40));
        window.draw(timedBall);
        window.draw(frameBall);
        window.display();
    }
    return 0;
}
