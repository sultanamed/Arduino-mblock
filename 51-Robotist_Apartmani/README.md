# Robotist Apartmanı · Avludaki Şenlik

**Tuş takımını kullan, doğru zili bul, komşulara yardım et.** Mavi veya pembe Robotist ile üç katlı, dokuz daireli apartmanda şenlik hazırlıklarını tamamla. Doğru paketi seç; konum, sıralama ve mantık ipuçlarını çöz. Robotist merdivenlerden çıkar, kapıya gider ve teslimatı yapar.

Mavi ve pembe Robotist merdivenleri çıkarken sırtı dönük adımlarla ilerler; koridorda ve dönüş yolunda yürüyüş animasyonuna, kapıda teslimat animasyonuna geçer.

![Robotist Apartmanı oynanışı](Oynanis.gif)

**[Öğrenci paketini indir — ZIP · 9,80 MB](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/51-Robotist_Apartmani/Robotist_Apartmani_Ogrenci_Paketi.zip)**

ZIP yalnız **5 dosya** içerir: bir oyun, başlangıç rehberi ve üç bağlantı görseli. Görseller, animasyon kostümleri, sesler ve Uno programı `Robotist_Apartmani.mblock` içine gömülüdür. Ayrı Python, Arduino IDE veya seri köprü kurulumu gerekmez.

## Neler öğrenilir?

**5 temel + 5 orta + 5 zor bölüm:** önce kat ve daire konumlarını bul; sonra paketleri ve ziyaret sırasını planla; ilerleyen görevlerde ipuçlarını birleştir ve koşulları gözet. Mekânsal düşünme, yönerge takibi, çalışma belleği, sıralama ve mantıksal çıkarım çalışılır. Her bölüm yeniden oynanabilir; yanlış seçim önceki hazırlıkları silmez.

## Malzemeler ve bağlantılar

![Numaratör, I2C LCD ve Arduino Uno](Kullanilan_Malzemeler.jpg)

[Malzeme görselini indir — JPG · 447 KB](Kullanilan_Malzemeler.jpg) · 1672 × 941 piksel. LCD'nin ön ve arka yüzü aynı parçanın iki görünümüdür.

Görsel, [Parallax](https://www.parallax.com/products/4x4-matrix-membrane-keypad), [ControllersTech](https://shop.controllerstech.com/products/16x2-lcd-display-with-attached-pcf8574-i2c-module) ve [Arduino](https://store.arduino.cc/products/arduino-uno-rev3) ürün fotoğrafları temel alınarak ImageGen ile düzenlenmiştir.

- Arduino Uno ve USB **veri** kablosu
- 4×4, 16 tuşlu, 8 pinli tuş takımı
- 16×2 I2C LCD — GND, VCC, SDA, SCL
- Doğrudan sürülmeye uygun, düşük akımlı pasif piezo buzzer
- 14 jumper kablo; breadboard zorunlu değil
- mBlock 5 masaüstü uygulaması

USB kablosunu çıkararak bağlantıları yap.

| Parça | Arduino Uno bağlantısı |
| --- | --- |
| LCD GND / VCC | GND / 5V |
| LCD SDA / SCL | A4 / A5 |
| Tuş takımının şemadaki 1–8 uçları | **D4, D5, D6, D7, D8, D9, D11, D13** |
| Uygun pasif piezo + / − | D10 / GND |

Tuş takımının sekiz ucuna 5V veya GND bağlanmaz. Program ilk kullanımda tuşları öğrenir; üreticinin satır/sütun sırasını tahmin etmek gerekmez. Buzzer'ın yalnız +/− işaretli olması, doğrudan sürmeye uygun pasif piezo olduğunu göstermez.

**[1 · LCD şeması](baglantilar/01_LCD_Arduino_Uno.png)** · **[2 · Tuş takımı şeması](baglantilar/02_Numarator_Arduino_Uno.png)** · **[3 · Piezo şeması](baglantilar/03_Buzzer_Son_Kontrol.png)**

![Tuş takımı bağlantısı](baglantilar/02_Numarator_Arduino_Uno.png)

## Kur ve oyna

1. ZIP'i bir klasöre çıkar ve **BASLA_BURADAN.html** dosyasını aç. Resimli rehber çevrimdışı çalışır.
2. [mBlock 5 masaüstü uygulamasında](https://mblock.cc/pages/downloads) **Dosya → Bilgisayarınızdan aç** ile **Robotist_Apartmani.mblock** dosyasını aç. İlk kullanımda Arduino Uno ve Upload Mode Broadcast uzantılarının indirilmesi gerekebilir.
3. Uno'yu USB ile bağla. **Arduino Uno → Bağlan** altında port görünmüyorsa **Tüm bağlanabilen aygıtları göster / Show all** kutusunu işaretle. **Yükle** modunda, dosyaya gömülü Arduino C kodunu **Upload Code / Yükle** ile karta gönder. Bu işlem karttaki önceki programı değiştirir; yükleme sonrasında gerekirse yeniden **Bağlan**.
4. İlk kullanımda LCD'nin istediği 16 tuşa sırayla basıp bırak: **1 2 3 A · 4 5 6 B · 7 8 9 C · * 0 # D**. `TUSLAR HAZIR` görünür; eşleme kartta saklanır. Sonraki açılışlarda tekrar ayar gerekmez.
5. USB bağlı kalsın. **Yeşil bayrak → Arduino → zorluk → bölüm** yolunu izle. Her yeşil bayraktan sonra fiziksel tuş takımı için **Arduino** seçimini yap. Görevde daireyi gir, **#** ile zili çal.

Kart olmadan **Klavye** veya ekrandaki düğmelerle de oynanabilir.

| Tuş | İşlev |
| --- | --- |
| 1–9 | Daire seç |
| # | Zili çal / seçili işlemi yap |
| * | Seçili numarayı sil |
| A | Görevin tam ayrıntısını aç/kapat |
| B | İpucu göster |
| C | Çantadaki paket veya görüşme seçeneğini değiştir |
| D | Sesi aç/kapat |

Bilgisayarda **Enter / Boşluk = #**, **X = sil**, **M = menü**. Ses ekrandaki düğmeden de kapatılır.

## Doğrulama

Bu sürüm mBlock 5.6.0 ve gerçek Uno üzerinde denendi. Tuş aktarımını kesen zaman hesabı hatası düzeltildi; kart yazılımı yüklenip geri okunarak doğrulandı. Fiziksel tuş takımından **#** komutunun oyuna ulaştığı ve ikinci görevin **1/1** tamamlandığı gözlendi. Tüm 15 bölümün fiziksel oynanışı, buzzer'ın duyulması ve temiz Windows kurulumu ayrıca doğrulanmadı.

Uno kodunu incelemek isteyenler için: [Robotist_Apartmani.ino](firmware/Robotist_Apartmani.ino). Oynamak için bu dosyayı ayrıca indirmen gerekmez.
