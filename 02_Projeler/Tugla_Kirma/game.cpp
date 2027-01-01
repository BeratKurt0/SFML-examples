/**
 * @file game.cpp
 * @brief Oyunun kuralları, çarpışmaları ve çizimi.
 */

#include "game.h"

#include <algorithm>
#include <cmath>
#include <optional>

namespace {

const sf::Vector2f AREA(800.f, 600.f);      // oyun alanı
const sf::Vector2f PADDLE_SIZE(120.f, 16.f); // raket boyutu
const float PADDLE_SPEED = 600.f;           // raketin hızı (saniyede piksel)
const float BALL_RADIUS = 9.f;              // topun yarıçapı
const float BALL_SPEED = 380.f;             // topun ilk bölümdeki hızı
const float TOP = 50.f;                     // üstteki bilgi çubuğunun altı

} // namespace

Game::Game(const sf::Font& font_)
    : font(font_),
      window(sf::VideoMode(sf::Vector2u(AREA)), sf::String(L"Tuğla Kırma"),
             sf::Style::Titlebar | sf::Style::Close),
      paddle(PADDLE_SIZE),
      ball(BALL_RADIUS) {
    window.setFramerateLimit(120);
    window.setKeyRepeatEnabled(false);

    paddle.setOrigin(PADDLE_SIZE / 2.f);
    paddle.setFillColor(sf::Color(110, 170, 255));
    ball.setOrigin({BALL_RADIUS, BALL_RADIUS});
    restart();
}

void Game::run() {
    sf::Clock clock; // süreölçer
    while (window.isOpen()) {
        const float deltaTime = std::min(clock.restart().asSeconds(), 0.05f); // kare süresi
        handleEvents();
        update(deltaTime);
        draw();
    }
}

void Game::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (event->is<sf::Event::FocusLost>() && mode == Mode::Playing) {
            mode = Mode::Paused; // başka pencereye geçilince can kaybedilmesin
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            handleKey(key->code);
        }
    }
}

void Game::handleKey(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::Escape) {
        window.close();
    } else if (key == sf::Keyboard::Key::P) {
        if (mode == Mode::Playing) {
            mode = Mode::Paused;
        } else if (mode == Mode::Paused) {
            mode = Mode::Playing;
        }
    } else if (key == sf::Keyboard::Key::Space) {
        if (mode == Mode::Ready) {
            const float speed = BALL_SPEED + 60.f * levelNumber; // her bölümde hızlanır
            velocity = sf::Vector2f(speed, sf::degrees(-60.f));  // sağ yukarı
            mode = Mode::Playing;
        } else if (mode == Mode::Lost || mode == Mode::Won) {
            restart();
        }
    }
}

void Game::update(float deltaTime) {
    if (mode == Mode::Ready) {
        movePaddle(deltaTime);
        placeBallOnPaddle();
    } else if (mode == Mode::Playing) {
        movePaddle(deltaTime);
        moveBall(deltaTime);
    }
}

void Game::movePaddle(float deltaTime) {
    if (!window.hasFocus()) {
        return;
    }
    using Key = sf::Keyboard::Key;
    float x = paddle.getPosition().x; // yeni yer
    if (sf::Keyboard::isKeyPressed(Key::Left) || sf::Keyboard::isKeyPressed(Key::A)) {
        x -= PADDLE_SPEED * deltaTime;
    }
    if (sf::Keyboard::isKeyPressed(Key::Right) || sf::Keyboard::isKeyPressed(Key::D)) {
        x += PADDLE_SPEED * deltaTime;
    }
    const float half = PADDLE_SIZE.x / 2.f; // yarım en
    paddle.setPosition({std::clamp(x, half, AREA.x - half), paddle.getPosition().y});
}

void Game::placeBallOnPaddle() {
    ball.setPosition(paddle.getPosition() - sf::Vector2f(0.f, PADDLE_SIZE.y / 2.f + BALL_RADIUS));
}

/** Tünellemeyi önlemek için yolu, yarıçaptan kısa adımlara böler. */
void Game::moveBall(float deltaTime) {
    const float distance = velocity.length() * deltaTime;                             // gidilecek yol
    const int steps = std::max(1, static_cast<int>(std::ceil(distance / BALL_RADIUS))); // adım sayısı
    for (int i = 0; i < steps && mode == Mode::Playing; i++) {
        ball.move(velocity * (deltaTime / steps));
        hitWalls();
        hitPaddle();
        hitBricks();
        if (ball.getPosition().y > AREA.y + BALL_RADIUS) {
            loseLife();
        }
    }
}

void Game::hitWalls() {
    sf::Vector2f position = ball.getPosition(); // topun yeri
    const bool side = position.x < BALL_RADIUS || position.x > AREA.x - BALL_RADIUS; // yan duvar mı?
    const bool top = position.y < TOP + BALL_RADIUS;                                 // tavan mı?
    if (side) velocity.x = -velocity.x;
    if (top) velocity.y = std::abs(velocity.y);
    if (side || top) {
        position.x = std::clamp(position.x, BALL_RADIUS, AREA.x - BALL_RADIUS);
        position.y = std::max(position.y, TOP + BALL_RADIUS);
        ball.setPosition(position);
        sounds.playBounce();
    }
}

/** Topun açısı raketin neresine çarptığına bağlıdır; oyuncu böylece nişan alır. */
void Game::hitPaddle() {
    if (velocity.y < 0.f || !ball.getGlobalBounds().findIntersection(paddle.getGlobalBounds())) {
        return;
    }
    const float offset = std::clamp(
        (ball.getPosition().x - paddle.getPosition().x) / (PADDLE_SIZE.x / 2.f), -1.f, 1.f); // -1 sol, 1 sağ
    velocity = sf::Vector2f(velocity.length(), sf::degrees(-90.f + offset * 60.f)); // -90: dik yukarı
    sounds.playBounce();
}

void Game::hitBricks() {
    const std::vector<Brick>& bricks = level.getBricks(); // tuğlalar
    const sf::Vector2f center = ball.getPosition();       // topun merkezi

    for (std::size_t i = 0; i < bricks.size(); i++) {
        const sf::FloatRect box = bricks[i].shape.getGlobalBounds(); // tuğlanın kutusu
        const sf::Vector2f end = box.position + box.size;            // sağ alt köşesi
        const sf::Vector2f nearest(std::clamp(center.x, box.position.x, end.x),
                                   std::clamp(center.y, box.position.y, end.y)); // en yakın nokta
        const sf::Vector2f away = center - nearest; // tuğladan topa
        if (away.lengthSquared() >= BALL_RADIUS * BALL_RADIUS) {
            continue;
        }

        // Hangi yönde daha uzaksa o yüzeyden sekilir: yan yüz x'i, üst ve alt y'yi çevirir.
        if (std::abs(away.x) > std::abs(away.y)) {
            velocity.x = std::copysign(velocity.x, away.x);
        } else {
            velocity.y = away.y == 0.f ? -velocity.y : std::copysign(velocity.y, away.y);
        }

        if (level.hit(i)) {
            score += 10;
            sounds.playBreak();
        } else {
            sounds.playBounce();
        }
        break; // bir adımda en çok bir tuğla; hit() listeyi değiştirmiş olabilir
    }

    if (level.isCleared()) {
        if (levelNumber + 1 < Level::getCount()) {
            startLevel(levelNumber + 1);
        } else {
            mode = Mode::Won;
        }
    }
}

void Game::loseLife() {
    lives--;
    sounds.playLose();
    mode = lives > 0 ? Mode::Ready : Mode::Lost;
}

void Game::startLevel(int number) {
    levelNumber = number;
    level = Level(number);
    paddle.setPosition({AREA.x / 2.f, AREA.y - 40.f});
    placeBallOnPaddle();
    mode = Mode::Ready;
}

void Game::restart() {
    lives = 3;
    score = 0;
    startLevel(0);
}

void Game::drawText(const std::string& utf8, unsigned int size, sf::Vector2f center) {
    sf::Text text(font, sf::String::fromUtf8(utf8.begin(), utf8.end()), size); // yazı
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.position + bounds.size / 2.f);
    text.setPosition(center);
    window.draw(text);
}

void Game::draw() {
    window.clear(sf::Color(25, 25, 38));

    sf::RectangleShape bar({AREA.x, TOP}); // bilgi çubuğu
    bar.setFillColor(sf::Color(45, 45, 65));
    window.draw(bar);
    drawText("Puan: " + std::to_string(score), 22, {90.f, 25.f});
    drawText("Bölüm: " + std::to_string(levelNumber + 1), 22, {400.f, 25.f});
    drawText("Can: " + std::to_string(lives), 22, {720.f, 25.f});

    level.draw(window);
    window.draw(paddle);
    window.draw(ball);

    std::string title; // ortadaki yazı
    std::string hint;  // altındaki açıklama
    switch (mode) {
        case Mode::Ready: hint = "Boşluk: topu fırlat"; break;
        case Mode::Paused: title = "DURAKLATILDI"; hint = "P: sürdür"; break;
        case Mode::Lost: title = "OYUN BİTTİ"; hint = "Boşluk: yeniden başla"; break;
        case Mode::Won: title = "KAZANDINIZ!"; hint = "Boşluk: yeniden başla"; break;
        case Mode::Playing: break;
    }
    drawText(title, 54, {400.f, 370.f});
    drawText(hint, 24, {400.f, 430.f});
    window.display();
}
