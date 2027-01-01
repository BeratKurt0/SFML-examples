/**
 * @file level.h
 * @brief Bölümler ve tuğlalar.
 */
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

/** Bir tuğla. */
struct Brick {
    sf::RectangleShape shape; ///< Yeri, boyutu ve rengi
    int hits;                 ///< Kırılması için gereken vuruş sayısı
};

/** Bir bölümün tuğlaları. */
class Level {
public:
    /** @brief Bölümü hazırlar. @param number 0'dan başlayan bölüm numarası */
    explicit Level(int number);

    /** @brief Kaç bölüm olduğunu verir. */
    static int getCount();

    /**
     * @brief Tuğlaya bir kez vurur; kırıldıysa siler.
     * @return Tuğla kırıldıysa true.
     */
    bool hit(std::size_t index);

    const std::vector<Brick>& getBricks() const { return bricks; }
    bool isCleared() const { return bricks.empty(); }

    void draw(sf::RenderWindow& window) const;

private:
    std::vector<Brick> bricks; // tuğlalar
};
