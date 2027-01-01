/**
 * @file 07_metin_yazdirma.cpp
 * @brief Ders 7: Yazı tipi yükleme, Türkçe metin, ortalama ve klavyeden yazı alma.
 * @author Berat Kurt
 *
 * `sf::Font` harflerin biçimini, `sf::Text` ekrandaki yazıyı tutar. SFML'nin hazır
 * yazı tipi yoktur; bir `.ttf` dosyası yüklenmelidir. Bu derslerde Windows'ta
 * bulunan Arial kullanılır. Yayımlayacağınız oyuna, dağıtımına izin veren bir yazı
 * tipi ekleyin (örneğin Google Fonts'takiler).
 *
 * `sf::Text` yazı tipini kopyalamaz, yalnızca gösterir. `sf::Font` nesnesi metinden
 * uzun yaşamalıdır; yoksa yazı yerine beyaz kareler çıkar.
 *
 * ## Türkçe karakterler
 *
 * Kaynak dosyalar UTF-8'dir, ama `sf::Text` düz metni Windows kod sayfasıyla
 * okur ve "ş" bozulur. Metin önce `sf::String::fromUtf8` ile çevrilir.
 *
 * ## Ortalama
 *
 * `getLocalBounds()` yazının kapladığı dikdörtgeni verir. Sol üst köşesi (0, 0)
 * değildir: harflerin üstünde boşluk vardır. Bu yüzden merkez, konum + boyut / 2
 * olarak hesaplanır.
 *
 * ## Yazı alma
 *
 * `KeyPressed` hangi tuşa, `TextEntered` hangi **harfe** basıldığını söyler; Shift
 * ve klavye düzeni hesaba katılmıştır. Geri silme tuşu 8 kodlu harf olarak gelir.
 */

#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <string>

/** @brief UTF-8 metni SFML metnine çevirir. */
sf::String toText(const std::string& text) {
    return sf::String::fromUtf8(text.begin(), text.end());
}

/** @brief Metnin merkezini, konumunun gösterdiği nokta yapar. */
void centerOrigin(sf::Text& text) {
    const sf::FloatRect bounds = text.getLocalBounds(); // sınırlar
    text.setOrigin(bounds.position + bounds.size / 2.f);
}

int main() {
    sf::Font font; // yazı tipi
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Yazi tipi acilamadi.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({800, 500}), "Metin"); // pencere
    window.setFramerateLimit(60);

    sf::Text title(font, toText("Şekilden yazıya: ğ ü ş ı ö ç"), 40); // başlık
    title.setFillColor(sf::Color(255, 210, 90));
    title.setStyle(sf::Text::Bold | sf::Text::Underlined);
    centerOrigin(title);
    title.setPosition({400.f, 100.f});

    sf::Text hint(font, toText("Adınızı yazın, silmek için geri tuşunu kullanın"), 20); // ipucu
    hint.setFillColor(sf::Color(170, 170, 180));
    centerOrigin(hint);
    hint.setPosition({400.f, 200.f});

    sf::String name;                 // girilen ad
    sf::Text nameText(font, "", 48); // ekrandaki ad
    nameText.setOutlineThickness(2.f);
    nameText.setOutlineColor(sf::Color(60, 90, 200));

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* entered = event->getIf<sf::Event::TextEntered>()) {
                if (entered->unicode == 8 && !name.isEmpty()) { // geri silme
                    name.erase(name.getSize() - 1);
                } else if (entered->unicode >= 32 && entered->unicode != 127 && name.getSize() < 20) {
                    name += entered->unicode; // 32'den küçükler Enter, ESC gibi denetim kodlarıdır
                }
            }
        }

        nameText.setString(name + "_");
        centerOrigin(nameText); // uzunluğu değiştiği için her seferinde
        nameText.setPosition({400.f, 320.f});

        window.clear(sf::Color(30, 30, 40));
        window.draw(title);
        window.draw(hint);
        window.draw(nameText);
        window.display();
    }
    return 0;
}
