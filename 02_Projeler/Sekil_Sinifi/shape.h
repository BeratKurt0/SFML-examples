/**
 * @file shape.h
 * @brief Çizilecek daireyi temsil eden `Shape` sınıfı.
 */

#pragma once

#include <SFML/Graphics.hpp>

/**
 * Merkezi başlangıç noktası olarak alınmış bir daire.
 *
 * İleride resimli veya metinli daire ile dikdörtgen gibi başka şekiller de
 * eklenebilir.
 */
class Shape {
public:
    /**
     * @brief Daireyi oluşturur.
     * @param radius   Dairenin yarıçapı (piksel).
     * @param position Dairenin merkezinin penceredeki yeri.
     */
    explicit Shape(float radius, sf::Vector2f position = {0.f, 0.f});

    /** @brief Çizime hazır daireyi verir. */
    const sf::CircleShape& getCircle() const;

private:
    sf::CircleShape circle; // daire
};
