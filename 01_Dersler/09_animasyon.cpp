/**
 * @file 09_animasyon.cpp
 * @brief Ders 9: Sprite tablosu (sprite sheet) ile animasyon.
 * @author Berat Kurt
 *
 * Animasyon, birbirine yakın resimleri art arda göstermektir. Bütün resimler tek
 * dokuda yan yana durur; `setTextureRect` ile her seferinde bir parçası gösterilir.
 *
 * @image html sprite_tablosu.svg "Sprite tablosu"
 *
 * ```
 * parça.x = kare numarası x kare genişliği
 * ```
 *
 * ## Zamanlama
 *
 * Kare numarası her çizimde değil, belirli bir süre dolunca değişir. `timer -= süre`
 * yazmak, `timer = 0` yazmaktan iyidir: artan süre sonraki kareye aktarılır ve
 * animasyon yavaşlamaz.
 *
 * ## Yön değiştirme
 *
 * Sola bakan resimler için ayrı çizim gerekmez. x ölçeği eksi yapılırsa sprite
 * ayna gibi ters döner; merkezinden dönmesi için `setOrigin` ortada olmalıdır.
 *
 * ## Bu program
 *
 * Sağ ve sol ok tuşlarıyla yürüyen bir çöp adam. Durunca animasyon da durur.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <optional>

/** Bir dokudaki kareleri sırayla gösteren animasyon. */
class Animation {
public:
    Animation(sf::Vector2i frameSize_, int frameCount_, float frameTime_)
        : frameSize(frameSize_), frameCount(frameCount_), frameTime(frameTime_) {}

    /** @brief Geçen süreyi ekler; gerekiyorsa sonraki kareye geçer. */
    void update(float deltaTime) {
        timer += deltaTime;
        while (timer >= frameTime) {
            timer -= frameTime;
            frame = (frame + 1) % frameCount; // sondan sonra başa döner
        }
    }

    /** @brief İlk kareye döner. */
    void reset() {
        frame = 0;
        timer = 0.f;
    }

    /** @brief Dokunun o anda gösterilecek parçası. */
    sf::IntRect getRect() const {
        return sf::IntRect({frame * frameSize.x, 0}, frameSize);
    }

private:
    sf::Vector2i frameSize; // kare boyutu
    int frameCount;         // kare sayısı
    float frameTime;        // bir karenin süresi (saniye)
    int frame = 0;          // şimdiki kare
    float timer = 0.f;      // karede geçen süre
};

const sf::Vector2i FRAME_SIZE(100, 160); // kare boyutu
const int FRAME_COUNT = 8;               // kare sayısı

/** @brief İki nokta arasına kalın çizgi çizer. */
void drawLimb(sf::RenderTarget& target, sf::Vector2f start, sf::Vector2f end) {
    const sf::Vector2f difference = end - start; // fark
    sf::RectangleShape limb({difference.length(), 10.f}); // uzuv
    limb.setOrigin({0.f, 5.f});
    limb.setPosition(start);
    limb.setRotation(difference.angle());
    target.draw(limb);
}

/**
 * @brief Yürüyen çöp adamın bütün karelerini yan yana çizer.
 *
 * `sf::RenderTexture` pencere yerine dokuya çizer. Gerçek oyunda bu tablo bir çizim
 * programında hazırlanır ve dosyadan yüklenir.
 */
sf::Texture createSpriteSheet() {
    sf::RenderTexture sheet(sf::Vector2u(FRAME_SIZE.x * FRAME_COUNT, FRAME_SIZE.y)); // tablo
    sheet.clear(sf::Color::Transparent);
    for (int i = 0; i < FRAME_COUNT; i++) {
        const float swing = std::sin(i * 2.f * 3.14159f / FRAME_COUNT) * 28.f; // salınım
        const float x = FRAME_SIZE.x * (i + 0.5f);                            // karenin ortası

        sf::CircleShape head(18.f); // baş
        head.setPosition({x - 18.f, 6.f});
        sheet.draw(head);
        drawLimb(sheet, {x, 40.f}, {x, 95.f});            // gövde
        drawLimb(sheet, {x, 50.f}, {x + swing, 85.f});    // kollar
        drawLimb(sheet, {x, 50.f}, {x - swing, 85.f});
        drawLimb(sheet, {x, 93.f}, {x - swing, 150.f});   // bacaklar
        drawLimb(sheet, {x, 93.f}, {x + swing, 150.f});
    }
    sheet.display();
    return sheet.getTexture();
}

int main() {
    const sf::Texture texture = createSpriteSheet(); // doku

    sf::RenderWindow window(sf::VideoMode({900, 450}), "Animasyon (sol ve sag ok)"); // pencere
    window.setFramerateLimit(60);

    Animation walk(FRAME_SIZE, FRAME_COUNT, 0.08f); // yürüyüş
    sf::Sprite person(texture, walk.getRect());     // kişi
    person.setOrigin(sf::Vector2f(FRAME_SIZE) / 2.f);
    person.setPosition({450.f, 320.f});

    sf::Sprite preview(texture); // tablonun tamamı, küçük
    preview.setScale({0.5f, 0.5f});
    preview.setPosition({250.f, 20.f});

    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.1f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        float direction = 0.f; // yön: -1 sol, 1 sağ
        if (window.hasFocus()) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) direction -= 1.f;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) direction += 1.f;
        }
        if (direction != 0.f) {
            walk.update(deltaTime);
            person.setScale({direction, 1.f}); // -1 ayna görüntüsüdür
            const float x = person.getPosition().x + direction * 200.f * deltaTime;
            person.setPosition({std::clamp(x, 50.f, 850.f), 320.f});
        } else {
            walk.reset();
        }
        person.setTextureRect(walk.getRect());

        window.clear(sf::Color(40, 60, 80));
        window.draw(preview);
        window.draw(person);
        window.display();
    }
    return 0;
}
