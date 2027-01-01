/**
 * @file 08_doku_ve_sprite.cpp
 * @brief Ders 8: Resim (image), doku (texture) ve sprite.
 * @author Berat Kurt
 *
 * | Sınıf         | Nerede durur?       | Ne için?                                     |
 * |---------------|---------------------|----------------------------------------------|
 * | `sf::Image`   | RAM                 | Pikselleri okuma ve değiştirme               |
 * | `sf::Texture` | Ekran kartı belleği | Çizmek için; değiştirmesi yavaştır           |
 * | `sf::Sprite`  | -                   | Dokunun ekrandaki yeri, boyutu, rengi, açısı |
 *
 * Doku ağır, sprite hafiftir. Yüz ağaç çizmek için **bir** doku ve yüz sprite
 * kullanılır.
 *
 * ## Dosyadan yükleme
 *
 * ```cpp
 * sf::Texture texture;
 * if (!texture.loadFromFile("agac.png")) return 1; // PNG, JPG, BMP ...
 * sf::Sprite sprite(texture);
 * ```
 *
 * Dosya yolu, programın **çalıştığı** klasöre göredir. "Resim bulunamadı" hatasının
 * en yaygın nedeni budur. Bu derste dosya gerekmesin diye resim kodla çizilir.
 *
 * ## Beyaz kare sorunu
 *
 * Sprite dokuyu kopyalamaz, yalnızca gösterir. Doku bir fonksiyonun yerel değişkeni
 * ise fonksiyon bitince silinir ve sprite beyaz bir kare olur.
 *
 * ## Piksel sanatı
 *
 * `setSmooth(false)` (varsayılan) büyütülen pikselleri keskin, `true` bulanık
 * gösterir.
 */

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

/**
 * @brief Harflerle çizilmiş bir desenden resim oluşturur.
 *
 * `K` kırmızı, `B` beyaz, `S` siyah, `T` ten rengi; öteki harfler saydamdır.
 */
sf::Image createImage(const std::vector<std::string>& rows) {
    const auto height = static_cast<unsigned int>(rows.size());   // yükseklik
    const auto width = static_cast<unsigned int>(rows[0].size()); // genişlik
    sf::Image image({width, height}, sf::Color::Transparent);     // resim

    for (unsigned int y = 0; y < height; y++) {
        for (unsigned int x = 0; x < width; x++) {
            switch (rows[y][x]) {
                case 'K': image.setPixel({x, y}, sf::Color(220, 50, 50)); break;
                case 'B': image.setPixel({x, y}, sf::Color::White); break;
                case 'S': image.setPixel({x, y}, sf::Color(30, 30, 30)); break;
                case 'T': image.setPixel({x, y}, sf::Color(240, 210, 170)); break;
                default: break;
            }
        }
    }
    return image;
}

int main() {
    const std::vector<std::string> mushroom = {
        "....KKKK....", "..KKKKBBKK..", ".KBBKKBBKKK.", ".KBBKKKKKBK.", "KKKKKKKKKBBK", "KKBBKKKKKKKK",
        "KKBBTTTTTKKK", "..TTSTTSTT..", "..TTSTTSTT..", "..TTTTTTTT..", "...TTTTTT..."}; // mantar

    sf::Texture texture; // doku
    if (!texture.loadFromImage(createImage(mushroom))) {
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({800, 500}), "Doku ve Sprite"); // pencere
    window.setFramerateLimit(60);

    sf::Sprite big(texture); // büyük
    big.setScale({20.f, 20.f});
    big.setPosition({60.f, 120.f});

    std::vector<sf::Sprite> small; // küçükler: hepsi aynı dokuyu paylaşır
    for (int i = 0; i < 9; i++) {
        sf::Sprite sprite(texture);
        sprite.setScale({6.f, 6.f});
        sprite.setPosition({400.f + (i % 3) * 120.f, 90.f + (i / 3) * 110.f});
        // setColor dokunun renklerini çarpar: beyaz değiştirmez, ötekiler tonlar.
        const auto tone = static_cast<std::uint8_t>(255 - i * 20); // ton
        sprite.setColor(sf::Color(tone, 255, static_cast<std::uint8_t>(i * 28), 255));
        small.push_back(sprite);
    }

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color(100, 150, 220));
        window.draw(big);
        for (const sf::Sprite& sprite : small) {
            window.draw(sprite);
        }
        window.display();
    }
    return 0;
}
