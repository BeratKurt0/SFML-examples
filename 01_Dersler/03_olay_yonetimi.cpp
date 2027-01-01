/**
 * @file 03_olay_yonetimi.cpp
 * @brief Ders 3: Klavye ve fare olayları.
 * @author Berat Kurt
 *
 * **Olay** (event), pencerede bir kez olan şeydir: tuşa basılması, farenin
 * oynaması, pencerenin kapatılması. Olaylar bir kuyrukta birikir; `pollEvent()`
 * sıradakini verir.
 *
 * | Olay                             | İçindeki bilgi                          |
 * |----------------------------------|-----------------------------------------|
 * | `sf::Event::Closed`              | Yok                                     |
 * | `sf::Event::Resized`             | `size`                                  |
 * | `sf::Event::KeyPressed`, `KeyReleased` | `code`, `control`, `shift`, `alt` |
 * | `sf::Event::TextEntered`         | `unicode` (yazılan harf)                |
 * | `sf::Event::MouseButtonPressed`, `MouseButtonReleased` | `button`, `position` |
 * | `sf::Event::MouseMoved`          | `position`                              |
 * | `sf::Event::MouseWheelScrolled`  | `delta` (yukarı artı, aşağı eksi)       |
 * | `sf::Event::FocusLost`, `FocusGained` | Yok                                |
 *
 * - `event->is<T>()`: Olay bu türden mi?
 * - `event->getIf<T>()`: Bu türdense bilgisini, değilse `nullptr` verir.
 *
 * SFML 2'deki `event.type == sf::Event::KeyPressed` yazımı SFML 3'te yoktur.
 * İnternetteki eski örnekler bu yüzden derlenmeyebilir.
 *
 * ## Bu program
 *
 * | Giriş             | Sonuç                          |
 * |-------------------|--------------------------------|
 * | P tuşu            | Kiremit rengi                  |
 * | Farenin orta tuşu | Pembe                          |
 * | Sol tuş           | Tıklanan yere daire koyar      |
 * | Tekerlek          | Dairenin boyutunu değiştirir   |
 * | ESC veya sağ tuş  | Pencereyi kapatır              |
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Olaylar"); // pencere
    window.setFramerateLimit(60);

    sf::Color background = sf::Color(30, 30, 40); // arka plan rengi
    float radius = 40.f;                          // yarıçap
    sf::CircleShape circle(radius);               // daire
    circle.setOrigin({radius, radius});
    circle.setPosition({400.f, 300.f});

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::P) {
                    background = sf::Color(145, 71, 66);
                }
            } else if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Right) {
                    window.close();
                } else if (mousePressed->button == sf::Mouse::Button::Middle) {
                    background = sf::Color(255, 110, 199);
                } else if (mousePressed->button == sf::Mouse::Button::Left) {
                    circle.setPosition(sf::Vector2f(mousePressed->position));
                }
            } else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                radius = std::clamp(radius + wheel->delta * 5.f, 5.f, 200.f);
                circle.setRadius(radius);
                circle.setOrigin({radius, radius}); // merkez yerinde kalsın
            }
        }

        window.clear(background);
        window.draw(circle);
        window.display();
    }
    return 0;
}
