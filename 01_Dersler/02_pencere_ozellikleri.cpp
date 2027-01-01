/**
 * @file 02_pencere_ozellikleri.cpp
 * @brief Ders 2: Pencere stili, simgesi, yeniden boyutlandırma ve pencere metotları.
 * @author Berat Kurt
 *
 * `sf::RenderWindow`, pencere için `sf::Window` ve `sf::WindowBase`, çizim için
 * `sf::RenderTarget` sınıfının metotlarını kullanır.
 *
 * ## Pencere ve olaylar
 *
 * | Metot                              | Döndürdüğü                 | Görevi                            |
 * |------------------------------------|----------------------------|-----------------------------------|
 * | `create(mode, title, style, state)` | `void`                    | Pencereyi oluşturur               |
 * | `isOpen()`                         | `bool`                     | Pencere açık mı?                  |
 * | `close()`                          | `void`                     | Pencereyi kapatır                 |
 * | `pollEvent()`                      | `std::optional<sf::Event>` | Sıradaki olayı verir; yoksa boş   |
 * | `waitEvent(timeout)`               | `std::optional<sf::Event>` | Olay gelene kadar bekler          |
 * | `handleEvents(handlers...)`        | `void`                     | Her olayı uygun fonksiyona verir  |
 * | `hasFocus()`                       | `bool`                     | Pencere etkin mi?                 |
 *
 * ## Görünüm ve ayarlar
 *
 * | Metot                    | Parametre      | Görevi                                |
 * |--------------------------|----------------|---------------------------------------|
 * | `setTitle`               | `sf::String`   | Başlığı değiştirir                    |
 * | `setPosition`            | `sf::Vector2i` | Masaüstündeki yerini değiştirir       |
 * | `setSize`                | `sf::Vector2u` | Boyutunu değiştirir                   |
 * | `setIcon`                | `sf::Image`    | Simgesini değiştirir                  |
 * | `setVisible`             | `bool`         | Pencereyi gösterir veya gizler        |
 * | `setMouseCursorVisible`  | `bool`         | Fare imlecini gösterir veya gizler    |
 * | `setKeyRepeatEnabled`    | `bool`         | Basılı tuşun olayı tekrarlasın mı?    |
 * | `setFramerateLimit`      | `unsigned int` | Saniyedeki kare sayısını sınırlar     |
 * | `setVerticalSyncEnabled` | `bool`         | Ekranın yenileme hızına uyar          |
 *
 * `setFramerateLimit` ile `setVerticalSyncEnabled` birlikte kullanılmamalıdır;
 * ikisinden biri seçilir.
 *
 * ## Çizim
 *
 * | Metot                    | Görevi                                        |
 * |--------------------------|-----------------------------------------------|
 * | `clear(color)`           | Tek renge boyar; varsayılan siyahtır          |
 * | `draw(drawable, states)` | Şekli, metni veya görseli çizer               |
 * | `display()`              | Çizilenleri ekrana yansıtır                   |
 * | `setView(view)`, `getView()` | Kamerayı değiştirir, verir (12. ders)     |
 *
 * ## Stil ve durum
 *
 * - `sf::Style`: `None` (çerçevesiz), `Titlebar`, `Resize`, `Close`, `Default` (üçü).
 *   `Titlebar` ve `Close` olmadan pencerenin kapatma düğmesi bulunmaz.
 * - `sf::State::Fullscreen`: tam ekran açar. Boyut olarak
 *   `sf::VideoMode::getDesktopMode()` verilmesi en güvenlisidir.
 *
 * ## İleri düzey: OpenGL ve Vulkan
 *
 * | Metot                               | Görevi                                       |
 * |-------------------------------------|----------------------------------------------|
 * | `setActive(active)`                 | OpenGL bağlamını etkinleştirir               |
 * | `getSettings()`                     | OpenGL bağlamının ayarlarını verir           |
 * | `pushGLStates()`, `popGLStates()`   | OpenGL durumunu saklar, geri yükler          |
 * | `resetGLStates()`                   | Durumu SFML'nin beklediği hâle getirir       |
 * | `createVulkanSurface(...)`          | Vulkan için çizim yüzeyi oluşturur           |
 * | `getNativeHandle()`                 | İşletim sisteminin pencere tanıtıcısını verir |
 */

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <optional>
#include <string>

/** Bir pencereyi oluşturmak için gereken ayarlar. */
struct WindowSettings {
    sf::Vector2u size;                        // boyut
    std::string title;                        // başlık
    std::uint32_t style = sf::Style::Default; // stil

    /** @brief Bu ayarlarla bir pencere oluşturur. */
    sf::RenderWindow createWindow() const {
        return sf::RenderWindow(sf::VideoMode(size), title, style);
    }
};

int main() {
    const WindowSettings settings{
        {600, 500}, "Pencere Ozellikleri", sf::Style::Titlebar | sf::Style::Resize | sf::Style::Close};

    sf::RenderWindow window = settings.createWindow(); // pencere
    window.setFramerateLimit(60);
    window.setMinimumSize(sf::Vector2u(300, 250)); // bundan küçük yapılamaz

    // Simge kodla oluşturulur: mavi zemin üzerinde sarı bir kare
    sf::Image icon({32, 32}, sf::Color(40, 90, 200)); // simge
    for (unsigned int y = 8; y < 24; y++) {
        for (unsigned int x = 8; x < 24; x++) {
            icon.setPixel({x, y}, sf::Color::Yellow);
        }
    }
    window.setIcon(icon);

    // Yeniden boyutlandırmanın etkisi görünsün diye ortada bir kare durur.
    sf::RectangleShape square({100.f, 100.f}); // kare
    square.setOrigin({50.f, 50.f});
    square.setFillColor(sf::Color::Yellow);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                // Görüş alanı güncellenmezse çizimler pencereyle birlikte esner.
                window.setView(sf::View(sf::FloatRect({0.f, 0.f}, sf::Vector2f(resized->size))));
                window.setTitle(std::to_string(resized->size.x) + " x " + std::to_string(resized->size.y));
            }
        }

        square.setPosition(sf::Vector2f(window.getSize()) / 2.f);

        window.clear(sf::Color(34, 34, 34));
        window.draw(square);
        window.display();
    }
    return 0;
}
