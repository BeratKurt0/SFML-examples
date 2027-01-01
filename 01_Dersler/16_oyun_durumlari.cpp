/**
 * @file 16_oyun_durumlari.cpp
 * @brief Ders 16: Menü, oyun ve duraklatma ekranlarını sınıflarla yönetme.
 * @author Berat Kurt
 *
 * Oyunun menüsü, kendisi ve duraklatma ekranı aynı tuşlara farklı tepki verir.
 * Hepsini `if (menuMu) ... else if (duraklatildiMi) ...` ile yazmak kısa sürede
 * içinden çıkılmaz olur.
 *
 * ## Durum yığını
 *
 * Her ekran bir sınıftır ve `State` arayüzünü uygular. Ekranlar bir **yığında**
 * durur; olaylar yalnızca en üsttekine gider.
 *
 * @image html durum_yigini.svg "Durum yığını"
 *
 * | İşlem                     | Yığın                        |
 * |---------------------------|------------------------------|
 * | Program açılır            | Menü                         |
 * | Enter: oyuna başla        | Menü, Oyun                   |
 * | P: duraklat               | Menü, Oyun, Duraklatma       |
 * | P: sürdür                 | Menü, Oyun                   |
 * | ESC: menüye dön           | Menü                         |
 *
 * Duraklatma ekranı altındaki oyunu silmediği için oyun kaldığı yerden sürer.
 *
 * ## Neden istek kuyruğu?
 *
 * Bir ekran, kendi metodu çalışırken kendini yığından silerse geri kalan satırlar
 * silinmiş bir nesnede çalışır ve program çöker. Bu yüzden değişiklik hemen
 * yapılmaz; istenir ve kare sonunda uygulanır.
 *
 * Bu ders çok biçimlilik ve `unique_ptr` kullanır
 * (`Cplusplus/03_Isaretciler_ve_OOP` 15. ve 16. dersler).
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class StateStack;

/** Oyunun bir ekranı. */
class State {
public:
    explicit State(StateStack& stack_) : stack(stack_) {}
    virtual ~State() = default;

    virtual void handleKey(sf::Keyboard::Key key) = 0;       // tuşa basıldı
    virtual void update(float deltaTime) = 0;                // her karede
    virtual void draw(sf::RenderWindow& window) const = 0;   // çizim

protected:
    StateStack& stack; // ekranı değiştirmek için
};

/** Ekranları yığında tutar; değişiklikleri kare sonunda uygular. */
class StateStack {
public:
    explicit StateStack(const sf::Font& font_) : font(font_) {}

    /** @brief Üste yeni bir ekran koymayı ister. */
    template <typename T>
    void push() {
        requests.push_back([this] { states.push_back(std::make_unique<T>(*this)); });
    }

    /** @brief En üstteki ekranı kapatmayı ister. */
    void pop() {
        requests.push_back([this] { states.pop_back(); });
    }

    /** @brief Bekleyen istekleri uygular. */
    void applyRequests() {
        for (const std::function<void()>& request : std::exchange(requests, {})) {
            request();
        }
    }

    bool isEmpty() const { return states.empty(); }

    /** @brief Tuşu yalnızca en üstteki ekrana iletir. */
    void handleKey(sf::Keyboard::Key key) {
        if (!states.empty()) {
            states.back()->handleKey(key);
        }
    }

    void update(float deltaTime) {
        if (!states.empty()) {
            states.back()->update(deltaTime);
        }
    }

    /** @brief Hepsini alttan üste çizer; duraklatmanın arkasında oyun görünür. */
    void draw(sf::RenderWindow& window) const {
        for (const std::unique_ptr<State>& state : states) {
            state->draw(window);
        }
    }

    /** @brief Ortalanmış bir yazı çizer. */
    void drawText(sf::RenderWindow& window, const std::string& utf8, unsigned int size, float y) const {
        sf::Text text(font, sf::String::fromUtf8(utf8.begin(), utf8.end()), size); // yazı
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.position + bounds.size / 2.f);
        text.setPosition({400.f, y});
        window.draw(text);
    }

private:
    const sf::Font& font;                         // yazı tipi
    std::vector<std::unique_ptr<State>> states;   // ekranlar
    std::vector<std::function<void()>> requests;  // bekleyen istekler
};

/** Oyunu donuk gösterip bekleten ekran. */
class PauseState : public State {
public:
    using State::State; // üst sınıfın kurucusunu kullanır

    void handleKey(sf::Keyboard::Key key) override {
        if (key == sf::Keyboard::Key::P) {
            stack.pop();
        }
    }

    void update(float) override {}

    void draw(sf::RenderWindow& window) const override {
        sf::RectangleShape shade({800.f, 500.f}); // karartma
        shade.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(shade);
        stack.drawText(window, "DURAKLATILDI", 50, 220.f);
        stack.drawText(window, "P: sürdür", 22, 290.f);
    }
};

/** Oyunun kendisi: sağa sola giden bir top. */
class PlayState : public State {
public:
    using State::State;

    void handleKey(sf::Keyboard::Key key) override {
        if (key == sf::Keyboard::Key::P) {
            stack.push<PauseState>();
        } else if (key == sf::Keyboard::Key::Escape) {
            stack.pop();
        }
    }

    void update(float deltaTime) override {
        x += velocity * deltaTime;
        if (x < 30.f || x > 770.f) {
            velocity = -velocity;
            x = std::clamp(x, 30.f, 770.f);
        }
    }

    void draw(sf::RenderWindow& window) const override {
        sf::RectangleShape background({800.f, 500.f}); // arkadaki menüyü örter
        background.setFillColor(sf::Color(40, 70, 60));
        window.draw(background);

        sf::CircleShape ball(30.f); // top
        ball.setOrigin({30.f, 30.f});
        ball.setPosition({x, 250.f});
        ball.setFillColor(sf::Color(255, 210, 60));
        window.draw(ball);
        stack.drawText(window, "P: duraklat   ESC: menü", 20, 460.f);
    }

private:
    float x = 100.f;         // topun yeri
    float velocity = 350.f;  // hız
};

/** Açılış menüsü. */
class MenuState : public State {
public:
    using State::State;

    void handleKey(sf::Keyboard::Key key) override {
        if (key == sf::Keyboard::Key::Enter) {
            stack.push<PlayState>();
        } else if (key == sf::Keyboard::Key::Escape) {
            stack.pop(); // yığın boşalınca program biter
        }
    }

    void update(float) override {}

    void draw(sf::RenderWindow& window) const override {
        stack.drawText(window, "OYUN MENÜSÜ", 60, 170.f);
        stack.drawText(window, "Enter: başla", 26, 280.f);
        stack.drawText(window, "ESC: çıkış", 26, 330.f);
    }
};

int main() {
    sf::Font font; // yazı tipi
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Yazi tipi acilamadi.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({800, 500}), "Oyun Durumlari",
                            sf::Style::Titlebar | sf::Style::Close); // pencere
    window.setFramerateLimit(60);

    StateStack stack(font); // ekranlar
    stack.push<MenuState>();
    stack.applyRequests();

    sf::Clock clock; // süreölçer
    while (window.isOpen() && !stack.isEmpty()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.1f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                stack.handleKey(key->code);
            }
        }

        stack.update(deltaTime);
        window.clear(sf::Color(30, 30, 50));
        stack.draw(window);
        window.display();
        stack.applyRequests();
    }
    return 0;
}
