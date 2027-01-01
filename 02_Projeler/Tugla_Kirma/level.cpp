/**
 * @file level.cpp
 * @brief Bölüm desenleri ve tuğlaların oluşturulması.
 */

#include "level.h"

#include <string>

namespace {

// Her satır 10 tuğladır. Rakam: kaç vuruşta kırılır; nokta: boş.
const std::vector<std::vector<std::string>> PATTERNS = {
    {"..........", "1111111111", "1111111111", "1111111111"},
    {"2........2", "12......21", "1121..1211", "1112222111", "..111111.."},
    {"3333333333", "3.1.11.1.3", "3.12..21.3", "3.11..11.3", "3.122221.3", "3........3"},
};

const sf::Vector2f BRICK_SIZE(72.f, 26.f); // tuğla boyutu
const float GAP = 6.f;                     // aralık
const sf::Vector2f START(13.f, 70.f);      // ilk tuğlanın yeri

/** Dayanıklılığa göre renk: 1 yeşil, 2 turuncu, 3 kırmızı. */
sf::Color getColor(int hits) {
    switch (hits) {
        case 1: return sf::Color(90, 190, 120);
        case 2: return sf::Color(240, 160, 60);
        default: return sf::Color(220, 80, 80);
    }
}

} // namespace

Level::Level(int number) {
    const std::vector<std::string>& pattern = PATTERNS.at(number); // desen
    for (std::size_t row = 0; row < pattern.size(); row++) {
        for (std::size_t column = 0; column < pattern[row].size(); column++) {
            const char symbol = pattern[row][column]; // rakam veya nokta
            if (symbol == '.') {
                continue;
            }
            Brick brick{sf::RectangleShape(BRICK_SIZE), symbol - '0'};
            brick.shape.setPosition(
                {START.x + column * (BRICK_SIZE.x + GAP), START.y + row * (BRICK_SIZE.y + GAP)});
            brick.shape.setFillColor(getColor(brick.hits));
            bricks.push_back(brick);
        }
    }
}

int Level::getCount() {
    return static_cast<int>(PATTERNS.size());
}

bool Level::hit(std::size_t index) {
    Brick& brick = bricks[index]; // vurulan tuğla
    brick.hits--;
    if (brick.hits == 0) {
        bricks.erase(bricks.begin() + static_cast<std::ptrdiff_t>(index));
        return true;
    }
    brick.shape.setFillColor(getColor(brick.hits));
    return false;
}

void Level::draw(sf::RenderWindow& window) const {
    for (const Brick& brick : bricks) {
        window.draw(brick.shape);
    }
}
