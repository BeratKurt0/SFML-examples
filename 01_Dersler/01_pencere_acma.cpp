/**
 * @file 01_pencere_acma.cpp
 * @brief Ders 1: SFML nedir, pencere nasıl açılır, ana döngü nasıl çalışır?
 * @author Berat Kurt
 *
 * ## SFML nedir?
 *
 * SFML (Simple and Fast Multimedia Library), C++ ile pencere, çizim, ses ve ağ
 * programları yazmayı kolaylaştıran ücretsiz bir kütüphanedir. Beş modülü vardır:
 *
 * | Modül    | Başlık               | İçinde ne var?                              |
 * |----------|----------------------|---------------------------------------------|
 * | System   | `SFML/System.hpp`    | Zaman, vektör, metin                        |
 * | Window   | `SFML/Window.hpp`    | Pencere, klavye, fare, oyun kolu            |
 * | Graphics | `SFML/Graphics.hpp`  | Şekil, resim, yazı, kamera (Window dahil)   |
 * | Audio    | `SFML/Audio.hpp`     | Ses ve müzik                                |
 * | Network  | `SFML/Network.hpp`   | İnternet üzerinden haberleşme               |
 *
 * Bu derslere başlamadan önce C++'ta döngüleri, fonksiyonları ve sınıfları bilmek
 * yeterlidir (`Cplusplus` klasöründeki 1-9. dersler).
 *
 * ## Ana döngü
 *
 * Pencereli bir program bitene kadar aynı üç işi tekrarlar. Her tura **kare**
 * (frame) denir; saniyede 60 kare akıcı görünür.
 *
 * 1. **Olayları işle:** Tuşa basıldı mı, pencere kapatıldı mı?
 * 2. **Güncelle:** Nesneleri hareket ettir, çarpışmalara bak.
 * 3. **Çiz:** Ekranı temizle, her şeyi yeniden çiz, göster.
 *
 * @image html pencere_dongusu.svg "Ana döngü"
 *
 * ## clear, draw, display
 *
 * Çizimler doğrudan ekrana değil, görünmeyen ikinci bir yüzeye yapılır.
 * `display()` bu yüzeyi ekrandakiyle değiştirir (**çift tampon**). Böylece yarım
 * çizilmiş bir kare hiç görünmez. `clear()` unutulursa eski karelerin izi kalır.
 *
 * ## Kurulum
 *
 * Bu depoda SFML hazırdır, bir şey kurmak gerekmez. Kendi projenizde Visual Studio
 * ayarları şöyledir:
 *
 * | Ayar                                | Değer                                      |
 * |-------------------------------------|--------------------------------------------|
 * | C/C++ > Ek içerme dizinleri         | `SFML/include`                             |
 * | Bağlayıcı > Ek kitaplık dizinleri   | `SFML/lib`                                 |
 * | Bağlayıcı > Ek bağımlılıklar (Debug)   | `sfml-graphics-d.lib` `sfml-window-d.lib` `sfml-system-d.lib` |
 * | Bağlayıcı > Ek bağımlılıklar (Release) | `sfml-graphics.lib` `sfml-window.lib` `sfml-system.lib` |
 *
 * `SFML/bin` içindeki aynı adlı DLL'ler programın yanında bulunmalıdır. Debug ile
 * Release dosyaları karıştırılırsa program açılırken çöker. Ses için `sfml-audio`
 * da eklenir.
 *
 * ## Alıştırma
 *
 * 1. Pencerenin boyutunu ve başlığını değiştirin.
 * 2. `clear` içindeki rengi değiştirin. Renkler 0-255 arası kırmızı, yeşil, mavidir.
 */

#include <SFML/Graphics.hpp>
#include <optional>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Pencere"); // pencere
    window.setFramerateLimit(60); // saniyede en çok 60 kare

    while (window.isOpen()) {
        // 1. Kuyrukta bekleyen bütün olaylar tek tek işlenir. Bu döngü olmazsa
        // Windows, pencerenin "yanıt vermediğini" düşünür.
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // 2. Güncellenecek bir şey yok.

        // 3. Çiz
        window.clear(sf::Color(34, 34, 34));
        window.display(); // çizilenler ancak bu çağrıyla ekrana yansır
    }
    return 0;
}
