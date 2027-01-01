/**
 * @file 14_parcacik_sistemi.cpp
 * @brief Ders 14: Köşe dizileri (VertexArray) ile binlerce parçacığı hızlı çizme.
 * @author Berat Kurt
 *
 * Her `draw` çağrısı ekran kartına ayrı bir istektir. 5000 daire için 5000 çağrı
 * yapmak yavaştır. `sf::VertexArray` bütün köşeleri tek seferde gönderir.
 *
 * | Tür (`sf::PrimitiveType`) | Kaç köşe?         | Sonuç                       |
 * |---------------------------|-------------------|-----------------------------|
 * | `Points`                  | Her biri 1        | Noktalar                    |
 * | `Lines`                   | Her ikisi         | Ayrı çizgiler               |
 * | `LineStrip`               | Art arda          | Birbirine bağlı çizgi       |
 * | `Triangles`               | Her üçü           | Ayrı üçgenler               |
 * | `TriangleStrip`           | Son ikisi + yeni  | Şerit                       |
 *
 * Her köşenin (`sf::Vertex`) konumu, **kendi rengi** ve doku konumu vardır. Renkler
 * köşeler arasında yumuşakça geçiş yapar. Bir kare iki üçgenden, yani 6 köşeden
 * oluşur.
 *
 * ## Kendi çizilebilir sınıfımız
 *
 * `sf::Drawable`'dan türeyip `draw` metodunu yazan bir sınıf, hazır şekiller gibi
 * `window.draw(nesne)` ile çizilir.
 *
 * ## Bu program
 *
 * Fareyi gezdirin; kıvılcımlar fareden çıkar. Sol tuş patlama yapar.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cstdint>
#include <optional>
#include <random>
#include <string>
#include <vector>

/** Bütün parçacıkları tek çizim çağrısıyla çizen sistem. */
class ParticleSystem : public sf::Drawable {
public:
    /** @brief Verilen noktadan rastgele yönlere parçacık saçar. */
    void emit(sf::Vector2f position, int count, float maxSpeed) {
        std::uniform_real_distribution<float> angle(0.f, 360.f), speed(maxSpeed * 0.2f, maxSpeed),
            life(0.5f, 1.5f);
        for (int i = 0; i < count; i++) {
            const float lifetime = life(engine); // ömür
            const sf::Vector2f velocity(speed(engine), sf::degrees(angle(engine))); // uzunluk ve açı
            particles.push_back({position, velocity, lifetime, lifetime});
        }
    }

    /** @brief Parçacıkları ilerletir, ömrü bitenleri siler, köşeleri hazırlar. */
    void update(float deltaTime) {
        for (Particle& particle : particles) {
            particle.velocity.y += 250.f * deltaTime; // yer çekimi
            particle.position += particle.velocity * deltaTime;
            particle.life -= deltaTime;
        }
        particles.erase(std::remove_if(particles.begin(), particles.end(),
                                       [](const Particle& particle) { return particle.life <= 0.f; }),
                        particles.end());

        vertices.clear();
        for (const Particle& particle : particles) {
            const float rest = particle.life / particle.fullLife; // kalan ömür, 1'den 0'a
            const sf::Color color(255, static_cast<std::uint8_t>(80 + 170 * rest), 60,
                                  static_cast<std::uint8_t>(255 * rest)); // söndükçe kızarır ve saydamlaşır
            const float half = 1.f + 3.f * rest; // yarım kenar

            const sf::Vector2f p = particle.position;
            const sf::Vector2f a = p + sf::Vector2f(-half, -half), b = p + sf::Vector2f(half, -half);
            const sf::Vector2f c = p + sf::Vector2f(half, half), d = p + sf::Vector2f(-half, half);
            for (const sf::Vector2f corner : {a, b, c, a, c, d}) { // iki üçgen
                vertices.append(sf::Vertex{corner, color});
            }
        }
    }

    std::size_t getCount() const { return particles.size(); }

private:
    /** Bir kıvılcım. */
    struct Particle {
        sf::Vector2f position; // konum
        sf::Vector2f velocity; // hız
        float life;            // kalan ömür (saniye)
        float fullLife;        // başlangıçtaki ömür
    };

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
        states.blendMode = sf::BlendAdd; // renkler toplanır; üst üste binen yerler parlar
        target.draw(vertices, states);
    }

    std::vector<Particle> particles;                            // parçacıklar
    sf::VertexArray vertices{sf::PrimitiveType::Triangles};     // köşeler
    std::mt19937 engine{std::random_device{}()};                // rastgele sayı motoru
};

int main() {
    sf::RenderWindow window(sf::VideoMode({900, 600}), "Parcaciklar"); // pencere
    window.setFramerateLimit(60);

    ParticleSystem particles;             // parçacıklar
    particles.emit({450.f, 250.f}, 1500, 350.f); // açılış patlaması

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.05f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
                particles.emit(window.mapPixelToCoords(moved->position), 6, 120.f);
            } else if (const auto* pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                particles.emit(window.mapPixelToCoords(pressed->position), 1500, 350.f);
            }
        }

        particles.update(deltaTime);
        window.setTitle(std::to_string(particles.getCount()) + " parcacik, 1 cizim cagrisi");

        window.clear(sf::Color(12, 12, 24));
        window.draw(particles);
        window.display();
    }
    return 0;
}
