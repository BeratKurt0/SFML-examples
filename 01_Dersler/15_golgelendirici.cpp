/**
 * @file 15_golgelendirici.cpp
 * @brief Ders 15: Gölgelendirici (shader): pikselleri ekran kartında hesaplama.
 * @author Berat Kurt
 *
 * Gölgelendirici, ekran kartında çalışan küçük bir programdır; GLSL diliyle yazılır
 * (C'ye benzer). Ekran kartı milyonlarca pikseli aynı anda hesaplar. Aynı işi
 * işlemcide `setPixel` ile yapmak yüzlerce kat yavaştır.
 *
 * | Tür                      | Ne için çalışır? | Örnek kullanım             |
 * |--------------------------|------------------|----------------------------|
 * | Köşe (vertex)            | Her köşe         | Dalgalanan bayrak          |
 * | Parça (fragment)         | Her piksel       | Renk, bulanıklık, ışık     |
 *
 * - `gl_FragCoord.xy`: Hesaplanan pikselin yeri. Burada y **yukarı** doğru artar.
 * - `gl_FragColor`: Pikselin sonucu; kırmızı, yeşil, mavi, opaklık (0-1 arası).
 * - `uniform`: C++ tarafından `setUniform` ile gönderilen değer.
 *
 * Gölgelendirici, `draw` metodunun ikinci parametresiyle verilir. Çizilen şeklin
 * kapladığı her piksel için çalışır; bütün ekran için pencere boyutunda bir
 * dikdörtgen çizilir.
 *
 * GLSL hataları derlerken değil, program çalışırken `loadFromMemory` sırasında
 * ortaya çıkar ve konsola yazılır.
 */

#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>

/** Fareden yayılan renkli halkalar. */
const char* const FRAGMENT_CODE = R"(
uniform vec2 resolution; // pencere boyutu
uniform vec2 mouse;      // fare konumu
uniform float time;      // geçen süre (saniye)

void main() {
    vec2 difference = (gl_FragCoord.xy - mouse) / resolution.y;
    float distance = length(difference);
    float wave = 0.5 + 0.5 * sin(distance * 40.0 - time * 5.0);
    vec3 color = 0.5 + 0.5 * cos(time + distance * 4.0 + vec3(0.0, 2.0, 4.0));
    gl_FragColor = vec4(color * wave * exp(-distance * 1.5), 1.0);
}
)";

int main() {
    sf::Shader shader; // gölgelendirici
    if (!sf::Shader::isAvailable() ||
        !shader.loadFromMemory(FRAGMENT_CODE, sf::Shader::Type::Fragment)) {
        std::cout << "Golgelendirici yuklenemedi.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({900, 600}), "Golgelendirici",
                            sf::Style::Titlebar | sf::Style::Close); // pencere
    window.setFramerateLimit(60);

    const sf::Vector2f size(window.getSize()); // boyut
    const sf::RectangleShape canvas(size);     // bütün pencereyi kaplar
    shader.setUniform("resolution", size);

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        const sf::Vector2f mouse(sf::Mouse::getPosition(window));                  // fare
        shader.setUniform("mouse", sf::Vector2f(mouse.x, size.y - mouse.y)); // y ekseni ters
        shader.setUniform("time", clock.getElapsedTime().asSeconds());

        window.clear();
        window.draw(canvas, &shader);
        window.display();
    }
    return 0;
}
