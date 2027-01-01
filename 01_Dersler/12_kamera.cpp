/**
 * @file 12_kamera.cpp
 * @brief Ders 12: sf::View ile kamera, yakınlaştırma, mini harita ve sabit arayüz.
 * @author Berat Kurt
 *
 * Oyun dünyası pencereden büyük olabilir. `sf::View`, dünyanın hangi bölümünün
 * görüneceğini söyler. Cisimler yerinde durur, **kamera** hareket eder.
 *
 * | Metot                     | Görevi                                               |
 * |---------------------------|------------------------------------------------------|
 * | `setCenter`, `move`       | Kameranın baktığı yer                                |
 * | `setSize`, `zoom`         | Görünen alan; küçülürse yakınlaşır                   |
 * | `setRotation`             | Kamerayı döndürür                                    |
 * | `setViewport`             | Pencerenin hangi bölümüne çizileceği (0-1 arası oran) |
 *
 * @image html kamera.svg "Dünya, kamera ve pencere"
 *
 * - `window.setView(view)` kopyasını alır. Kamera değişince yeniden çağrılmalıdır.
 * - Puan, can gibi arayüz öğeleri kamerayla kaymamalıdır. Önce dünya kendi
 *   kamerasıyla, sonra arayüz `getDefaultView()` ile çizilir.
 * - Kamera varken fare pikseli dünya konumu değildir; `mapPixelToCoords` çevirir.
 *
 * ## Yumuşak izleme
 *
 * Kamera oyuncuya yapışık değil, her saniye aradaki farkın bir bölümünü kapatacak
 * biçimde ilerlerse hareket daha doğal görünür.
 *
 * ## Bu program
 *
 * WASD ile gezin, tekerlekle yakınlaşın. Sağ üstte dünyanın tamamı görünür.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <vector>

const sf::Vector2f WORLD(3000.f, 2000.f); // dünya boyutu

/** @brief Dünyaya rastgele ağaçlar yerleştirir. */
std::vector<sf::CircleShape> createTrees(int count) {
    std::mt19937 engine(7); // sabit başlangıç: her açılışta aynı orman
    std::uniform_real_distribution<float> x(0.f, WORLD.x), y(0.f, WORLD.y), radius(12.f, 40.f);

    std::vector<sf::CircleShape> trees; // ağaçlar
    for (int i = 0; i < count; i++) {
        sf::CircleShape tree(radius(engine)); // ağaç
        tree.setOrigin({tree.getRadius(), tree.getRadius()});
        tree.setPosition({x(engine), y(engine)});
        tree.setFillColor(sf::Color(40, 120, 60));
        trees.push_back(tree);
    }
    return trees;
}

/** @brief Dünyadaki her şeyi, o an seçili kamerayla çizer. */
void drawWorld(sf::RenderWindow& window, const std::vector<sf::CircleShape>& trees,
               const sf::CircleShape& player) {
    sf::RectangleShape ground(WORLD); // zemin
    ground.setFillColor(sf::Color(110, 170, 90));
    window.draw(ground);
    for (const sf::CircleShape& tree : trees) {
        window.draw(tree);
    }
    window.draw(player);
}

int main() {
    sf::Font font; // yazı tipi
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Yazi tipi acilamadi.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({1000, 700}), "Kamera (WASD, tekerlek)",
                            sf::Style::Titlebar | sf::Style::Close); // pencere
    window.setFramerateLimit(60);

    const std::vector<sf::CircleShape> trees = createTrees(250); // ağaçlar
    sf::CircleShape player(20.f);                                // oyuncu
    player.setOrigin({20.f, 20.f});
    player.setPosition(WORLD / 2.f);
    player.setFillColor(sf::Color(230, 70, 70));

    sf::View camera(WORLD / 2.f, {1000.f, 700.f}); // kamera
    float zoom = 1.f;                              // yakınlık

    sf::View miniMap(WORLD / 2.f, WORLD); // mini harita bütün dünyaya bakar
    miniMap.setViewport(sf::FloatRect({0.74f, 0.02f}, {0.24f, 0.2286f}));

    sf::Text info(font, "", 20); // bilgi yazısı
    info.setPosition({15.f, 12.f});
    info.setOutlineThickness(2.f);

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.1f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                zoom = std::clamp(zoom - wheel->delta * 0.1f, 0.4f, 2.f);
                camera.setSize(sf::Vector2f(1000.f, 700.f) * zoom);
            }
        }

        if (window.hasFocus()) {
            using Key = sf::Keyboard::Key;
            sf::Vector2f direction; // yön
            if (sf::Keyboard::isKeyPressed(Key::A)) direction.x -= 1.f;
            if (sf::Keyboard::isKeyPressed(Key::D)) direction.x += 1.f;
            if (sf::Keyboard::isKeyPressed(Key::W)) direction.y -= 1.f;
            if (sf::Keyboard::isKeyPressed(Key::S)) direction.y += 1.f;
            sf::Vector2f position = player.getPosition() + direction * 450.f * deltaTime; // konum
            position.x = std::clamp(position.x, 20.f, WORLD.x - 20.f);
            position.y = std::clamp(position.y, 20.f, WORLD.y - 20.f);
            player.setPosition(position);
        }

        const sf::Vector2f gap = player.getPosition() - camera.getCenter(); // kameranın uzaklığı
        camera.move(gap * std::min(5.f * deltaTime, 1.f));

        window.clear(sf::Color(30, 60, 90));
        window.setView(camera); // 1. dünya
        drawWorld(window, trees, player);
        window.setView(miniMap); // 2. mini harita
        sf::CircleShape marker = player; // küçük haritada görünsün diye büyütülmüş oyuncu
        marker.setScale({4.f, 4.f});
        drawWorld(window, trees, marker);
        window.setView(window.getDefaultView()); // 3. kamerayla kaymayan arayüz
        info.setString("x: " + std::to_string(static_cast<int>(player.getPosition().x)) +
                       "  y: " + std::to_string(static_cast<int>(player.getPosition().y)));
        window.draw(info);
        window.display();
    }
    return 0;
}
