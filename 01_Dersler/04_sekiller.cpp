/**
 * @file 04_sekiller.cpp
 * @brief Ders 4: Koordinat sistemi, hazır şekiller, renk ve kenarlık.
 * @author Berat Kurt
 *
 * ## Koordinatlar
 *
 * Başlangıç noktası (0, 0) pencerenin **sol üst** köşesidir. x sağa, y **aşağı**
 * doğru artar; matematikteki y ekseninin tersidir.
 *
 * @image html koordinatlar.svg "Koordinatlar"
 *
 * ## Şekiller
 *
 * | Sınıf                | Oluşturma                           | Not                         |
 * |----------------------|-------------------------------------|-----------------------------|
 * | `sf::CircleShape`    | `sf::CircleShape c(50.f);`          | Yarıçap verilir             |
 * | `sf::CircleShape`    | `sf::CircleShape t(50.f, 3);`       | Nokta sayısı 3 ise üçgen, 6 ise altıgen |
 * | `sf::RectangleShape` | `sf::RectangleShape r({120.f, 60.f});` | En ve boy                |
 * | `sf::ConvexShape`    | `setPointCount`, `setPoint`         | Dışbükey herhangi bir çokgen |
 *
 * | Ortak metot            | Görevi                                              |
 * |------------------------|-----------------------------------------------------|
 * | `setPosition`          | Yerini belirler                                     |
 * | `setOrigin`            | Yerin şeklin neresini gösterdiğini belirler         |
 * | `setFillColor`         | İç renk                                             |
 * | `setOutlineThickness`  | Kenarlık kalınlığı; artı dışa, eksi içe doğru       |
 * | `setOutlineColor`      | Kenarlık rengi                                      |
 *
 * `setPosition` varsayılan olarak şeklin sol üst köşesini yerleştirir. Merkezinden
 * tutmak için `setOrigin(sekil.getGeometricCenter())` yazılır.
 *
 * ## Renk
 *
 * `sf::Color(kırmızı, yeşil, mavi, opaklık)`; hepsi 0-255 arasıdır. Opaklık 0 ise
 * görünmez, 255 ise tam kaplar. Sonra çizilen öncekinin üstünde kalır.
 *
 * ## Alıştırma
 *
 * Bir ev çizin: kare gövde, üçgen çatı, dikdörtgen kapı ve bir güneş.
 */

#include <SFML/Graphics.hpp>
#include <optional>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Sekiller"); // pencere
    window.setFramerateLimit(60);

    sf::CircleShape circle(60.f); // daire
    circle.setFillColor(sf::Color::Yellow);
    circle.setPosition({80.f, 80.f}); // dairenin sol üst köşesi

    sf::CircleShape hexagon(60.f, 6); // altıgen: 6 noktalı "daire"
    hexagon.setFillColor(sf::Color(90, 180, 120));
    hexagon.setOutlineThickness(6.f);
    hexagon.setOutlineColor(sf::Color::White);
    hexagon.setPosition({340.f, 80.f});

    sf::RectangleShape rectangle({140.f, 100.f}); // dikdörtgen
    rectangle.setFillColor(sf::Color::Transparent); // yalnızca kenarlık görünür
    rectangle.setOutlineThickness(-4.f);
    rectangle.setOutlineColor(sf::Color::Cyan);
    rectangle.setPosition({580.f, 90.f});

    sf::ConvexShape arrow(4); // ok ucu; noktalar çevre boyunca sırayla verilir
    arrow.setPoint(0, {0.f, 40.f});
    arrow.setPoint(1, {60.f, 0.f});
    arrow.setPoint(2, {120.f, 40.f});
    arrow.setPoint(3, {60.f, 140.f});
    arrow.setFillColor(sf::Color(220, 90, 90));
    arrow.setPosition({80.f, 340.f});

    // Yarı saydam üç daire üst üste gelince renkler karışır.
    sf::CircleShape glass(70.f); // cam
    const sf::Color glassColors[] = {{255, 0, 0, 130}, {0, 255, 0, 130}, {0, 0, 255, 130}};
    const sf::Vector2f glassPositions[] = {{400.f, 320.f}, {460.f, 320.f}, {430.f, 380.f}};

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Çizimler clear() ile display() arasında yapılır.
        window.clear(sf::Color(30, 30, 40));
        window.draw(circle);
        window.draw(hexagon);
        window.draw(rectangle);
        window.draw(arrow);
        for (int i = 0; i < 3; i++) { // aynı nesne farklı yer ve renkle üç kez çizilir
            glass.setFillColor(glassColors[i]);
            glass.setPosition(glassPositions[i]);
            window.draw(glass);
        }
        window.display();
    }
    return 0;
}
