/**
 * @file sounds.cpp
 * @brief Seslerin üretilmesi (13. derste anlatıldı).
 */

#include "sounds.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

namespace {

const unsigned int SAMPLE_RATE = 44100; // saniyedeki örnek sayısı

/** Frekansı baştan sona değişen, giderek kısılan bir ses üretir. */
sf::SoundBuffer createSound(float startFrequency, float endFrequency, float seconds) {
    std::vector<std::int16_t> samples(static_cast<std::size_t>(SAMPLE_RATE * seconds)); // örnekler
    float phase = 0.f; // dalganın neresinde
    for (std::size_t i = 0; i < samples.size(); i++) {
        const float progress = static_cast<float>(i) / samples.size(); // 0'dan 1'e
        phase += 6.2831853f * (startFrequency + (endFrequency - startFrequency) * progress) / SAMPLE_RATE;
        samples[i] = static_cast<std::int16_t>(std::sin(phase) * (1.f - progress) * 8000.f);
    }

    sf::SoundBuffer buffer; // ses verisi
    if (!buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE, {sf::SoundChannel::Mono})) {
        std::cout << "Ses olusturulamadi.\n"; // oyun sessiz sürer
    }
    return buffer;
}

} // namespace

Sounds::Sounds()
    : bounceBuffer(createSound(330.f, 330.f, 0.07f)),
      crackBuffer(createSound(700.f, 1100.f, 0.1f)),
      loseBuffer(createSound(400.f, 90.f, 0.5f)),
      bounce(bounceBuffer),
      crack(crackBuffer),
      lose(loseBuffer) {}
