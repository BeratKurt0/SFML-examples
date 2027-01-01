# SFML Çalışmaları

C++ ve SFML 3 ile pencere açmaktan sesli, bölümlü bir oyuna uzanan 16 ders ve dört
proje. Önce [C++](https://github.com/BeratKurt0/Cplusplus) klasöründeki 1-9. dersleri bilmek
yeterlidir. Her dersin anlatımı `.cpp` dosyasının en üstündedir.

| Tuğla kırma | Gölgelendirici |
|---|---|
| ![Tuğla kırma](Ekran_Goruntuleri/tugla_kirma.png) | ![Gölgelendirici](Ekran_Goruntuleri/golgelendirici.png) |
| **Kamera ve mini harita** | **Parçacıklar** |
| ![Kamera](Ekran_Goruntuleri/kamera.png) | ![Parçacıklar](Ekran_Goruntuleri/parcaciklar.png) |

## Dersler

| Dosya | Konu |
|---|---|
| [01_pencere_acma.cpp](01_Dersler/01_pencere_acma.cpp) | SFML nedir, pencere nasıl açılır, ana döngü nasıl çalışır? |
| [02_pencere_ozellikleri.cpp](01_Dersler/02_pencere_ozellikleri.cpp) | Pencere stili, simgesi, yeniden boyutlandırma ve pencere metotları |
| [03_olay_yonetimi.cpp](01_Dersler/03_olay_yonetimi.cpp) | Klavye ve fare olayları |
| [04_sekiller.cpp](01_Dersler/04_sekiller.cpp) | Koordinat sistemi, hazır şekiller, renk ve kenarlık |
| [05_hareket_ve_zaman.cpp](01_Dersler/05_hareket_ve_zaman.cpp) | Hız, kare süresi (delta time) ve kenardan sekme |
| [06_klavye_ve_fare.cpp](01_Dersler/06_klavye_ve_fare.cpp) | Tuşun o anki durumunu okuma, akıcı hareket ve fareyi izleme |
| [07_metin_yazdirma.cpp](01_Dersler/07_metin_yazdirma.cpp) | Yazı tipi yükleme, Türkçe metin, ortalama ve klavyeden yazı alma |
| [08_doku_ve_sprite.cpp](01_Dersler/08_doku_ve_sprite.cpp) | Resim (image), doku (texture) ve sprite |
| [09_animasyon.cpp](01_Dersler/09_animasyon.cpp) | Sprite tablosu (sprite sheet) ile animasyon |
| [10_donusumler.cpp](01_Dersler/10_donusumler.cpp) | Döndürme, ölçekleme, merkez noktası ve birbirine bağlı nesneler |
| [11_carpisma.cpp](01_Dersler/11_carpisma.cpp) | Çarpışma algılama ve duvardan geçmeyi önleme |
| [12_kamera.cpp](01_Dersler/12_kamera.cpp) | `sf::View` ile kamera, yakınlaştırma, mini harita ve sabit arayüz |
| [13_ses.cpp](01_Dersler/13_ses.cpp) | Kısa sesler, müzik ve kodla ses üretme |
| [14_parcacik_sistemi.cpp](01_Dersler/14_parcacik_sistemi.cpp) | Köşe dizileri (VertexArray) ile binlerce parçacığı hızlı çizme |
| [15_golgelendirici.cpp](01_Dersler/15_golgelendirici.cpp) | Gölgelendirici (shader): pikselleri ekran kartında hesaplama |
| [16_oyun_durumlari.cpp](01_Dersler/16_oyun_durumlari.cpp) | Menü, oyun ve duraklatma ekranlarını sınıflarla yönetme |

1-4 temel, 5-9 hareket ve görünüm, 10-13 oyun için gerekenler, 14-16 ileri konulardır.

## Projeler

| Dosya | Konu |
|---|---|
| [Sekil_Sinifi](02_Projeler/Sekil_Sinifi/main.cpp) | `Shape` sınıfıyla oluşturulan daireyi gösterir |
| [Tugla_Kirma](02_Projeler/Tugla_Kirma/main.cpp) | Tuğla Kırma: bütün dersleri birleştiren, çok dosyalı bitirme projesi |
| [pong.cpp](02_Projeler/pong.cpp) | Pong: bilgisayara veya arkadaşınıza karşı masa tenisi |
| [sekiller_oyunu.cpp](02_Projeler/sekiller_oyunu.cpp) | Farklı şekiller çizer; kare WASD tuşlarıyla hareket eder |

`Tugla_Kirma` bütün konuları birleştirir; okuma sırası ve alıştırmalar
`main.cpp` dosyasındadır.

## Çalıştırma

- **Visual Studio 2026:** `SFML.slnx` dosyasını açın, F5'e basın ve menüden
  dersi seçin.
- **VS Code:** Bu klasörü CMake Tools eklentisiyle açın ve
  "Visual Studio ... amd64" derleyicisini seçin.

`Kutuphaneler/SFML`, SFML 3.0.0'ın 64 bit Visual C++ sürümüdür; bir şey kurmak
gerekmez. Kendi projenize SFML eklemek için gereken ayarlar
`01_pencere_acma.cpp` dosyasında yazılıdır.

## Kaynaklar

- [SFML belgeleri](https://www.sfml-dev.org/documentation/3.0.0/)
- [SFML 2'den 3'e geçiş](https://www.sfml-dev.org/tutorials/3.0/getting-started/migrate/)

SFML, Laurent Gomila ve katkıda bulunanlarca geliştirilir ve zlib/png lisansıyla
dağıtılır.
