/**
 * @file pong.cpp
 * @brief Pong: bilgisayara veya arkadaşınıza karşı masa tenisi.
 * @author Berat Kurt
 *
 * Kullanılan konular: kare süresi (5), klavye (6), metin (7), çarpışma (11).
 *
 * | Tuş               | Görevi                                   |
 * |-------------------|------------------------------------------|
 * | W, S              | Soldaki raket                            |
 * | Yukarı, aşağı ok  | Sağdaki raket (iki kişilik oyunda)       |
 * | T                 | Tek kişilik / iki kişilik                |
 * | Boşluk            | Topu başlatır                            |
 * | ESC               | Çıkış                                    |
 *
 * Top raketin ucuna çarparsa daha dik bir açıyla döner. Her vuruşta biraz
 * hızlanır. 7 sayıya ulaşan kazanır.
 *
 * ## Alıştırma
 *
 * 1. Bilgisayarın hızını değiştirerek zorluk düzeyleri ekleyin.
 * 2. 13. dersteki `createSound` ile vuruş sesi ekleyin.
 */

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include <optional>
#include <string>

const sf::Vector2f AREA(900.f, 600.f);        // oyun alanı
const sf::Vector2f PADDLE_SIZE(16.f, 100.f);  // raket boyutu
const float PADDLE_SPEED = 450.f;             // raketin hızı (saniyede piksel)
const float COMPUTER_SPEED = 330.f;           // bilgisayar biraz yavaş ki yenilebilsin
const float BALL_RADIUS = 10.f;               // topun yarıçapı
const float START_SPEED = 420.f;              // topun ilk hızı
const float MAX_SPEED = 900.f;                // topun en yüksek hızı
const int WINNING_SCORE = 7;                  // kazandıran sayı

/** Oyunun bütün durumu ve kuralları. */
class Pong {
public:
    explicit Pong(const sf::Font& font);

    /** @brief Bir kez basılan tuşlar. */
    void handleKey(sf::Keyboard::Key key);

    /** @brief Raketleri ve topu ilerletir. */
    void update(float deltaTime);

    void draw(sf::RenderWindow& window) const;

private:
    void movePaddle(sf::RectangleShape& paddle, float distance);
    void hitPaddle(const sf::RectangleShape& paddle, float direction);
    void resetBall();
    void updateTexts();

    sf::RectangleShape left{PADDLE_SIZE};    // soldaki raket
    sf::RectangleShape right{PADDLE_SIZE};   // sağdaki raket
    sf::CircleShape ball{BALL_RADIUS};       // top
    sf::Vector2f velocity;                   // topun hızı; (0, 0) ise bekliyor
    float serveDirection = 1.f;              // başlama yönü: 1 sağ, -1 sol
    int leftScore = 0;                       // soldakinin sayısı
    int rightScore = 0;                      // sağdakinin sayısı
    bool twoPlayers = false;                 // iki kişilik mi?
    sf::Text scoreText;                      // skor yazısı
    sf::Text hintText;                       // alttaki yazı
};

Pong::Pong(const sf::Font& font) : scoreText(font, "", 60), hintText(font, "", 20) {
    left.setOrigin(PADDLE_SIZE / 2.f);
    right.setOrigin(PADDLE_SIZE / 2.f);
    left.setPosition({40.f, AREA.y / 2.f});
    right.setPosition({AREA.x - 40.f, AREA.y / 2.f});
    ball.setOrigin({BALL_RADIUS, BALL_RADIUS});
    hintText.setFillColor(sf::Color(160, 160, 170));
    resetBall();
}

void Pong::handleKey(sf::Keyboard::Key key) {
    const bool waiting = velocity == sf::Vector2f(); // top ortada bekliyor mu?
    if (key == sf::Keyboard::Key::T) {
        twoPlayers = !twoPlayers;
    } else if (key == sf::Keyboard::Key::Space && waiting) {
        if (std::max(leftScore, rightScore) == WINNING_SCORE) {
            leftScore = rightScore = 0; // yeni oyun
        }
        velocity = {serveDirection * START_SPEED, START_SPEED * 0.3f};
    }
    updateTexts();
}

/** Raketi dikeyde taşır, alanın dışına çıkarmaz. */
void Pong::movePaddle(sf::RectangleShape& paddle, float distance) {
    const float half = PADDLE_SIZE.y / 2.f; // yarım boy
    const float y = std::clamp(paddle.getPosition().y + distance, half, AREA.y - half);
    paddle.setPosition({paddle.getPosition().x, y});
}

/**
 * @brief Topu raketten sektirir.
 * @param paddle    Topun çarptığı raket.
 * @param direction Topun yeni yönü: 1 sağ, -1 sol.
 */
void Pong::hitPaddle(const sf::RectangleShape& paddle, float direction) {
    // -1: raketin üst ucu, 0: ortası, 1: alt ucu
    const float offset =
        std::clamp((ball.getPosition().y - paddle.getPosition().y) / (PADDLE_SIZE.y / 2.f), -1.f, 1.f);
    const float speed = std::min(velocity.length() * 1.05f, MAX_SPEED); // yeni hız
    velocity = sf::Vector2f(direction, offset).normalized() * speed;
}

void Pong::resetBall() {
    ball.setPosition(AREA / 2.f);
    velocity = {};
    updateTexts();
}

void Pong::update(float deltaTime) {
    using Key = sf::Keyboard::Key;
    const float step = PADDLE_SPEED * deltaTime; // raketin bu karede gidebileceği yol
    if (sf::Keyboard::isKeyPressed(Key::W)) movePaddle(left, -step);
    if (sf::Keyboard::isKeyPressed(Key::S)) movePaddle(left, step);
    if (twoPlayers) {
        if (sf::Keyboard::isKeyPressed(Key::Up)) movePaddle(right, -step);
        if (sf::Keyboard::isKeyPressed(Key::Down)) movePaddle(right, step);
    } else {
        // Bilgisayar topu izler; bir karede en çok hızının izin verdiği kadar gider.
        const float limit = COMPUTER_SPEED * deltaTime;
        movePaddle(right, std::clamp(ball.getPosition().y - right.getPosition().y, -limit, limit));
    }

    ball.move(velocity * deltaTime);
    sf::Vector2f position = ball.getPosition(); // topun yeri

    // Üst ve alt duvar
    if (position.y < BALL_RADIUS || position.y > AREA.y - BALL_RADIUS) {
        velocity.y = -velocity.y;
        position.y = std::clamp(position.y, BALL_RADIUS, AREA.y - BALL_RADIUS);
        ball.setPosition(position);
    }

    // Yalnızca rakete doğru giderken sekmeli; yoksa top raketin içinde titrer.
    if (velocity.x < 0.f && ball.getGlobalBounds().findIntersection(left.getGlobalBounds())) {
        hitPaddle(left, 1.f);
    } else if (velocity.x > 0.f && ball.getGlobalBounds().findIntersection(right.getGlobalBounds())) {
        hitPaddle(right, -1.f);
    }

    if (position.x < 0.f || position.x > AREA.x) {
        const bool leftScored = position.x > AREA.x; // sayıyı soldaki mi aldı?
        (leftScored ? leftScore : rightScore)++;
        serveDirection = leftScored ? 1.f : -1.f; // top, sayıyı yiyene doğru başlar
        resetBall();
    }
}

void Pong::updateTexts() {
    scoreText.setString(std::to_string(leftScore) + "   " + std::to_string(rightScore));
    scoreText.setPosition({(AREA.x - scoreText.getLocalBounds().size.x) / 2.f, 20.f});

    std::string hint = "Boşluk: başlat    T: "; // alttaki yazı
    hint += twoPlayers ? "tek kişilik" : "iki kişilik";
    if (leftScore == WINNING_SCORE) hint = "SOLDAKİ KAZANDI!    Boşluk: yeniden";
    if (rightScore == WINNING_SCORE) hint = "SAĞDAKİ KAZANDI!    Boşluk: yeniden";
    hintText.setString(sf::String::fromUtf8(hint.begin(), hint.end()));
    hintText.setPosition({(AREA.x - hintText.getLocalBounds().size.x) / 2.f, AREA.y - 45.f});
}

void Pong::draw(sf::RenderWindow& window) const {
    for (float y = 10.f; y < AREA.y - 60.f; y += 30.f) { // ortadaki kesikli çizgi
        sf::RectangleShape dash({4.f, 15.f});
        dash.setPosition({AREA.x / 2.f - 2.f, y});
        dash.setFillColor(sf::Color(80, 80, 90));
        window.draw(dash);
    }
    window.draw(scoreText);
    window.draw(left);
    window.draw(right);
    window.draw(ball);
    if (velocity == sf::Vector2f()) {
        window.draw(hintText);
    }
}

int main() {
    sf::Font font; // yazı tipi
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Yazi tipi acilamadi.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(AREA)), "Pong",
                            sf::Style::Titlebar | sf::Style::Close); // pencere
    window.setFramerateLimit(120);
    window.setKeyRepeatEnabled(false);

    Pong game(font);  // oyun
    sf::Clock clock;  // süreölçer
    while (window.isOpen()) {
        // Üst sınır küçük: 900 piksel/saniye hızdaki top bile raketin içinden geçemez.
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.025f); // kare süresi

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else {
                    game.handleKey(key->code);
                }
            }
        }

        if (window.hasFocus()) { // başka pencereye geçilince oyun bekler
            game.update(deltaTime);
        }

        window.clear(sf::Color(20, 20, 30));
        game.draw(window);
        window.display();
    }
    return 0;
}
