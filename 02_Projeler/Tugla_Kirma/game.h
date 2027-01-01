/**
 * @file game.h
 * @brief Oyunun ana sınıfı.
 */
#pragma once

#include "level.h"
#include "sounds.h"

#include <SFML/Graphics.hpp>
#include <string>

/** Pencereyi, kuralları ve çizimi yönetir. */
class Game {
public:
    /** @param font Yazı tipi; oyundan uzun yaşamalıdır. */
    explicit Game(const sf::Font& font);

    /** @brief Pencere kapanana kadar oyunu çalıştırır. */
    void run();

private:
    /** Oyunun hangi ekranda olduğu. */
    enum class Mode {
        Ready,   ///< Top raketin üstünde, fırlatılmayı bekliyor
        Playing, ///< Top hareket ediyor
        Paused,  ///< Duraklatıldı
        Lost,    ///< Can kalmadı
        Won,     ///< Bütün bölümler bitti
    };

    void handleEvents();
    void handleKey(sf::Keyboard::Key key);
    void update(float deltaTime);
    void draw();

    void movePaddle(float deltaTime);
    void placeBallOnPaddle();
    void moveBall(float deltaTime);
    void hitWalls();
    void hitPaddle();
    void hitBricks();
    void loseLife();
    void startLevel(int number);
    void restart();
    void drawText(const std::string& utf8, unsigned int size, sf::Vector2f center);

    const sf::Font& font;      // yazı tipi
    sf::RenderWindow window;   // pencere
    Sounds sounds;             // sesler
    Level level{0};            // şimdiki bölüm
    int levelNumber = 0;       // bölüm numarası, 0'dan başlar
    int lives = 3;             // can
    int score = 0;             // puan
    Mode mode = Mode::Ready;   // ekran
    sf::RectangleShape paddle; // raket
    sf::CircleShape ball;      // top
    sf::Vector2f velocity;     // topun hızı
};
