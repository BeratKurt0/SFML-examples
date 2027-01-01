/**
 * @file 11_carpisma.cpp
 * @brief Ders 11: Çarpışma algılama ve duvardan geçmeyi önleme.
 * @author Berat Kurt
 *
 * ## Algılama
 *
 * | Yöntem                | Koşul                                             | Ne zaman?          |
 * |-----------------------|---------------------------------------------------|--------------------|
 * | Kutu - kutu (AABB)    | `a.getGlobalBounds().findIntersection(b...)`      | Kare, duvar        |
 * | Daire - daire         | Merkezler arası uzaklık < yarıçapların toplamı    | Top, mermi         |
 * | Daire - kutu          | Kutunun daireye en yakın noktası yarıçap içinde   | Top ile duvar      |
 * | Nokta - kutu          | `bounds.contains(nokta)`                          | Düğmeye tıklama    |
 *
 * @image html carpisma.svg "Çarpışma türleri"
 *
 * `getGlobalBounds()` cismi çevreleyen **dik** dikdörtgeni verir. Dönmüş bir cisimde
 * bu dikdörtgen cisimden büyüktür; çarpışma biraz erken algılanır.
 *
 * Uzaklık karşılaştırırken karekök almak gerekmez: iki tarafın karesi
 * karşılaştırılır (`lengthSquared()`).
 *
 * ## Çözme
 *
 * Çarpışmayı bulmak yetmez, cismi duvarın dışına çıkarmak gerekir. En kolay yol
 * **eksenleri ayırmaktır**: önce yalnızca x'te hareket et ve düzelt, sonra y'de.
 * Böylece duvara çapraz giden oyuncu takılmaz, duvar boyunca kayar.
 *
 * ## Tünelleme
 *
 * Çok hızlı bir cisim bir karede duvarın öbür tarafına geçebilir. Çözüm, büyük
 * hareketi küçük adımlara bölmektir.
 *
 * ## Bu program
 *
 * Mavi kare WASD ile hareket eder, duvarlardan geçemez, sarı paraları toplar.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <optional>
#include <string>
#include <vector>

/** @brief Dairenin merkezine en yakın kutu noktasını bularak çarpışmaya bakar. */
bool circleHitsBox(sf::Vector2f center, float radius, const sf::FloatRect& box) {
    const sf::Vector2f end = box.position + box.size; // sağ alt köşe
    const sf::Vector2f nearest(std::clamp(center.x, box.position.x, end.x),
                               std::clamp(center.y, box.position.y, end.y)); // en yakın nokta
    return (center - nearest).lengthSquared() < radius * radius;
}

/** @brief Oyuncuyu tek eksende hareket ettirir ve girdiği duvardan geri çıkarır. */
void moveAndCollide(sf::RectangleShape& player, sf::Vector2f step,
                    const std::vector<sf::RectangleShape>& walls) {
    player.move(step);
    for (const sf::RectangleShape& wall : walls) {
        // Kesişim: iki kutunun üst üste gelen dikdörtgeni; yoksa boş
        const std::optional overlap = player.getGlobalBounds().findIntersection(wall.getGlobalBounds());
        if (!overlap) {
            continue;
        }
        if (step.x > 0.f) player.move({-overlap->size.x, 0.f});
        if (step.x < 0.f) player.move({overlap->size.x, 0.f});
        if (step.y > 0.f) player.move({0.f, -overlap->size.y});
        if (step.y < 0.f) player.move({0.f, overlap->size.y});
    }
}

/** @brief Yeri ve boyutu verilen duvarı oluşturur. */
sf::RectangleShape createWall(sf::Vector2f position, sf::Vector2f size) {
    sf::RectangleShape wall(size); // duvar
    wall.setPosition(position);
    wall.setFillColor(sf::Color(120, 90, 70));
    return wall;
}

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Carpisma (WASD)"); // pencere
    window.setFramerateLimit(60);

    const std::vector<sf::RectangleShape> walls = {
        createWall({0.f, 0.f}, {800.f, 20.f}),     createWall({0.f, 580.f}, {800.f, 20.f}),
        createWall({0.f, 0.f}, {20.f, 600.f}),     createWall({780.f, 0.f}, {20.f, 600.f}),
        createWall({200.f, 20.f}, {30.f, 380.f}),  createWall({400.f, 200.f}, {30.f, 380.f}),
        createWall({600.f, 20.f}, {30.f, 380.f})}; // duvarlar

    std::vector<sf::CircleShape> coins; // paralar
    for (const sf::Vector2f position : {sf::Vector2f(110.f, 500.f), {315.f, 100.f}, {315.f, 500.f},
                                        {515.f, 100.f}, {515.f, 500.f}, {705.f, 100.f}}) {
        sf::CircleShape coin(14.f); // para
        coin.setOrigin({14.f, 14.f});
        coin.setPosition(position);
        coin.setFillColor(sf::Color(255, 210, 60));
        coins.push_back(coin);
    }

    sf::RectangleShape player({40.f, 40.f}); // oyuncu
    player.setPosition({80.f, 80.f});
    player.setFillColor(sf::Color(90, 160, 255));

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.05f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (window.hasFocus()) {
            using Key = sf::Keyboard::Key;
            const float step = 280.f * deltaTime; // adım
            const float x = (sf::Keyboard::isKeyPressed(Key::D) ? step : 0.f) -
                            (sf::Keyboard::isKeyPressed(Key::A) ? step : 0.f);
            const float y = (sf::Keyboard::isKeyPressed(Key::S) ? step : 0.f) -
                            (sf::Keyboard::isKeyPressed(Key::W) ? step : 0.f);
            moveAndCollide(player, {x, 0.f}, walls);
            moveAndCollide(player, {0.f, y}, walls);
        }

        const sf::FloatRect box = player.getGlobalBounds(); // oyuncunun kutusu
        coins.erase(std::remove_if(coins.begin(), coins.end(),
                                   [&box](const sf::CircleShape& coin) {
                                       return circleHitsBox(coin.getPosition(), coin.getRadius(), box);
                                   }),
                    coins.end());
        window.setTitle(coins.empty() ? "Hepsi toplandi!" : "Kalan para: " + std::to_string(coins.size()));

        window.clear(sf::Color(35, 35, 45));
        for (const sf::RectangleShape& wall : walls) {
            window.draw(wall);
        }
        for (const sf::CircleShape& coin : coins) {
            window.draw(coin);
        }
        window.draw(player);
        window.display();
    }
    return 0;
}
