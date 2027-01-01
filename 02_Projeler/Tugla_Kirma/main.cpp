/**
 * @file main.cpp
 * @brief Tuğla Kırma: bütün dersleri birleştiren, çok dosyalı bitirme projesi.
 * @author Berat Kurt
 *
 * | Dosya                     | Görevi                                             |
 * |---------------------------|----------------------------------------------------|
 * | `main.cpp`                | Oyunu başlatır                                     |
 * | `game.h`, `game.cpp`      | Pencere, ana döngü, kurallar ve çizim              |
 * | `level.h`, `level.cpp`    | Bölümler ve tuğlalar                               |
 * | `sounds.h`, `sounds.cpp`  | Kodla üretilen sesler                              |
 *
 * `.h` dosyası "ne yapabilir?", `.cpp` dosyası "nasıl yapar?" sorusunu yanıtlar.
 * `main.cpp` kısa kalır; oyunun ayrıntıları kendi sınıflarındadır.
 *
 * | Tuş               | Görevi                         |
 * |-------------------|--------------------------------|
 * | Sol, sağ ok (A, D) | Raket                         |
 * | Boşluk            | Topu fırlatır, oyunu başlatır  |
 * | P                 | Duraklatır, sürdürür           |
 * | ESC               | Çıkış                          |
 *
 * ## Okuma sırası
 *
 * 1. `level.h` ve `level.cpp`: en basit sınıf.
 * 2. `game.h`: oyunun hangi parçalardan oluştuğu.
 * 3. `game.cpp` içinde `run()`, sonra `update()` ve `hitBricks()`.
 *
 * ## Alıştırma
 *
 * 1. `level.cpp` içindeki desenlere yeni bir bölüm ekleyin.
 * 2. Tuğla kırılınca parçacık saçın (14. ders).
 * 3. Bazı tuğlalardan raketi genişleten bir ödül düşürün.
 * 4. En yüksek puanı dosyaya kaydedin.
 */

#include "game.h"

#include <iostream>

int main() {
    sf::Font font; // yazı tipi
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Yazi tipi acilamadi.\n";
        return 1;
    }

    Game game(font); // oyun
    game.run();
    return 0;
}
