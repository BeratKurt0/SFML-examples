/**
 * @file 13_ses.cpp
 * @brief Ders 13: Kısa sesler, müzik ve kodla ses üretme.
 * @author Berat Kurt
 *
 * | Sınıf             | Görevi                                                    |
 * |-------------------|-----------------------------------------------------------|
 * | `sf::SoundBuffer` | Sesin verisi; tamamı bellekte durur (dokuya benzer)       |
 * | `sf::Sound`       | Çalan ses; ses düzeyi, perde (sprite'a benzer)            |
 * | `sf::Music`       | Uzun müzik; dosyadan parça parça okunur                   |
 *
 * ```cpp
 * sf::SoundBuffer buffer;
 * if (!buffer.loadFromFile("zipla.wav")) return 1; // WAV, OGG, FLAC, MP3
 * sf::Sound sound(buffer);
 * sound.play();
 *
 * sf::Music music;
 * if (music.openFromFile("muzik.ogg")) { music.setLooping(true); music.play(); }
 * ```
 *
 * - `play()` beklemez, program sürer. `sf::Sound` nesnesi silinirse ses kesilir.
 * - Aynı `sf::Sound` yeniden çalınırsa baştan başlar. Üst üste çalması için ayrı
 *   nesneler gerekir.
 *
 * ## Ses nedir?
 *
 * Bilgisayarda ses, saniyede 44100 kez ölçülen bir sayı dizisidir (**örnek**).
 * Sayılar düzenli olarak inip çıkarsa bir nota duyulur; saniyedeki iniş çıkış
 * sayısı **frekanstır** (Hz). La notası 440 Hz'dir; iki katı bir oktav incedir.
 *
 * @image html ses_dalgasi.svg "Ses dalgası"
 *
 * ## Bu program
 *
 * 1-8 tuşları Do'dan ince Do'ya notaları çalar; boşluk tuşu lazer sesi çıkarır.
 */

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

const unsigned int SAMPLE_RATE = 44100; // saniyedeki örnek sayısı

/**
 * @brief Frekansı baştan sona düzgün değişen bir ses üretir.
 * @param startFrequency Başlangıç frekansı (Hz).
 * @param endFrequency   Bitiş frekansı (Hz); aynı verilirse tek nota duyulur.
 * @param seconds        Süre.
 */
sf::SoundBuffer createSound(float startFrequency, float endFrequency, float seconds) {
    const auto count = static_cast<std::size_t>(SAMPLE_RATE * seconds); // örnek sayısı
    std::vector<std::int16_t> samples(count);                           // örnekler
    float phase = 0.f;                                                  // dalganın neresinde

    for (std::size_t i = 0; i < count; i++) {
        const float progress = static_cast<float>(i) / count; // 0'dan 1'e
        const float frequency = startFrequency + (endFrequency - startFrequency) * progress;
        phase += 2.f * 3.14159265f * frequency / SAMPLE_RATE;
        const float volume = 1.f - progress; // giderek azalır; sonda "tık" sesi olmaz
        samples[i] = static_cast<std::int16_t>(std::sin(phase) * volume * 12000.f);
    }

    sf::SoundBuffer buffer; // ses verisi
    if (!buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE, {sf::SoundChannel::Mono})) {
        std::cout << "Ses olusturulamadi.\n";
    }
    return buffer;
}

int main() {
    const float frequencies[] = {261.6f, 293.7f, 329.6f, 349.2f, 392.f, 440.f, 493.9f, 523.3f}; // Do ... Do
    const int KEY_COUNT = 8; // tuş sayısı

    std::vector<sf::SoundBuffer> buffers; // ses verileri
    for (const float frequency : frequencies) {
        buffers.push_back(createSound(frequency, frequency, 0.6f));
    }
    buffers.push_back(createSound(1200.f, 150.f, 0.25f)); // lazer

    // Önce bütün veriler hazırlanır: vector büyürken veriler taşınsaydı sesler
    // geçersiz bir yeri gösterirdi.
    std::vector<sf::Sound> sounds; // sesler
    for (const sf::SoundBuffer& buffer : buffers) {
        sounds.emplace_back(buffer);
    }

    sf::RenderWindow window(sf::VideoMode({820, 300}), "Ses (1-8, bosluk)"); // pencere
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                // Num1 ... Num8 art arda sıralandığı için fark, tuşun sırasını verir.
                const int index = static_cast<int>(key->code) - static_cast<int>(sf::Keyboard::Key::Num1);
                if (index >= 0 && index < KEY_COUNT) {
                    sounds[index].play();
                } else if (key->code == sf::Keyboard::Key::Space) {
                    sounds[KEY_COUNT].play();
                }
            }
        }

        window.clear(sf::Color(30, 30, 40));
        for (int i = 0; i < KEY_COUNT; i++) {
            sf::RectangleShape key({90.f, 240.f}); // piyano tuşu
            key.setPosition({15.f + i * 100.f, 30.f});
            const bool playing = sounds[i].getStatus() == sf::Sound::Status::Playing; // çalıyor mu?
            key.setFillColor(playing ? sf::Color(255, 200, 90) : sf::Color::White);
            window.draw(key);
        }
        window.display();
    }
    return 0;
}
