/**
 * @file 10_donusumler.cpp
 * @brief Ders 10: Döndürme, ölçekleme, merkez noktası ve birbirine bağlı nesneler.
 * @author Berat Kurt
 *
 * | Metot                              | Görevi                                   |
 * |------------------------------------|------------------------------------------|
 * | `setPosition`, `move`              | Yerini belirler; şimdiki yerine ekler    |
 * | `setRotation`, `rotate`            | Açısını belirler; şimdiki açısına ekler  |
 * | `setScale`, `scale`                | Ölçeğini belirler; şimdikiyle çarpar     |
 * | `setOrigin`                        | Üçünün de merkezini belirler             |
 *
 * - Açı `sf::degrees(90.f)` veya `sf::radians(1.57f)` ile verilir. y ekseni aşağı
 *   baktığı için artı açı **saat yönünde** döndürür.
 * - `setOrigin` verilmezse cisim sol üst köşesi etrafında döner.
 *
 * @image html donusum_merkezi.svg "Merkez noktasının etkisi"
 *
 * ## Birbirine bağlı nesneler
 *
 * Ay dünyanın, dünya güneşin çevresinde döner. Her birinin ekrandaki yerini
 * trigonometriyle hesaplamak yerine **dönüşümler çarpılır**:
 *
 * ```
 * ayın dönüşümü = güneş x dünya yörüngesi x ay yörüngesi
 * ```
 *
 * `sf::Transform` bu işi yapar. Sıra önemlidir: önce döndürüp sonra ötelemek ile
 * önce öteleyip sonra döndürmek farklı sonuç verir. Çizerken dönüşüm, `draw`
 * metodunun ikinci parametresiyle verilir.
 */

#include <SFML/Graphics.hpp>
#include <optional>

/** @brief Merkezi (0, 0) olan bir gök cismi oluşturur. */
sf::CircleShape createBody(float radius, sf::Color color) {
    sf::CircleShape body(radius); // cisim
    body.setOrigin({radius, radius});
    body.setFillColor(color);
    return body;
}

/** @brief Yörünge çizgisi. */
sf::CircleShape createOrbit(float radius) {
    sf::CircleShape orbit(radius, 80); // yörünge
    orbit.setOrigin({radius, radius});
    orbit.setFillColor(sf::Color::Transparent);
    orbit.setOutlineThickness(1.f);
    orbit.setOutlineColor(sf::Color(255, 255, 255, 60));
    return orbit;
}

int main() {
    sf::ContextSettings settings; // çizim ayarları
    settings.antiAliasingLevel = 4; // kenarlar daha yumuşak görünür
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Donusumler", sf::Style::Default,
                            sf::State::Windowed, settings); // pencere
    window.setFramerateLimit(60);

    const sf::CircleShape sun = createBody(60.f, sf::Color(255, 200, 60));    // güneş
    const sf::CircleShape earth = createBody(25.f, sf::Color(80, 150, 255));  // dünya
    const sf::CircleShape moon = createBody(9.f, sf::Color(200, 200, 200));   // ay
    const sf::CircleShape earthOrbit = createOrbit(260.f);                    // dünyanın yörüngesi
    const sf::CircleShape moonOrbit = createOrbit(60.f);                      // ayın yörüngesi

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        const float time = clock.getElapsedTime().asSeconds(); // geçen süre

        sf::Transform sunTransform; // güneş ekranın ortasında
        sunTransform.translate({400.f, 400.f});

        sf::Transform earthTransform = sunTransform; // güneşe göre
        earthTransform.rotate(sf::degrees(time * 30.f)).translate({260.f, 0.f});

        sf::Transform moonTransform = earthTransform; // dünyaya göre
        moonTransform.rotate(sf::degrees(time * 120.f)).translate({60.f, 0.f});

        window.clear(sf::Color(10, 10, 25));
        window.draw(earthOrbit, sunTransform);
        window.draw(moonOrbit, earthTransform);
        window.draw(sun, sunTransform);
        window.draw(earth, earthTransform);
        window.draw(moon, moonTransform);
        window.display();
    }
    return 0;
}
