/**
 * @file shape.cpp
 * @brief `Shape` sınıfının metotları.
 */

#include "shape.h"

Shape::Shape(float radius, sf::Vector2f position) : circle(radius) {
    circle.setOrigin(circle.getGeometricCenter());
    circle.setPosition(position);
}

const sf::CircleShape& Shape::getCircle() const {
    return circle;
}
