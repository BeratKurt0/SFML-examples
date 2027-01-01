/**
 * @file sounds.h
 * @brief Oyunun sesleri.
 */
#pragma once

#include <SFML/Audio.hpp>

/** Sesleri açılışta üretir ve çalar. */
class Sounds {
public:
    Sounds();

    void playBounce() { bounce.play(); } ///< Duvar ve raket
    void playBreak() { crack.play(); }   ///< Tuğla
    void playLose() { lose.play(); }     ///< Can kaybı

private:
    // Üyeler yazıldıkları sırayla oluşur; veriler seslerden önce gelmelidir.
    sf::SoundBuffer bounceBuffer; // sekme sesinin verisi
    sf::SoundBuffer crackBuffer;  // kırılma sesinin verisi
    sf::SoundBuffer loseBuffer;   // can kaybı sesinin verisi
    sf::Sound bounce;             // sekme
    sf::Sound crack;              // kırılma
    sf::Sound lose;               // can kaybı
};
