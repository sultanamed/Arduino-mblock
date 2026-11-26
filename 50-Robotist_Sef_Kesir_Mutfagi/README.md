# Robotist Şef · Kesir Mutfağı

**Tek oyun, iki bağlantı seçeneği.** Elini mesafe sensörünün üzerinde hareket ettir, miktarı seç ve düğmeyle malzemeyi ekle. Mavi veya pembe Robotist Şef ile beş tarif hazırla; değişen kişi sayılarına göre çeyrek, yarım ve bütün miktarları hesapla. Son tarifte kurabiyeler pişsin!

![Robotist Şef oynanışı](Oynanis.gif)

## Bağlantını seç ve paketi indir

İki pakette de aynı oyun, sesler, şefler ve tarifler bulunur. Yalnızca onay düğmesinin bağlantısı değişir. **Birini seçmen yeterli.**

| Elindeki parça | Öğrenci ZIP’i | Yalnız oyun | Bağlantı şeması |
| --- | --- | --- | --- |
| Ayrı buton + breadboard · **D4** | [D4 buton paketini indir](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/50-Robotist_Sef_Kesir_Mutfagi/Robotist_Sef_Ogrenci_Paketi.zip) | [Robotist_Sef.mblock](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/50-Robotist_Sef_Kesir_Mutfagi/Robotist_Sef.mblock) | [D4 şeması](Baglanti.png) · [Buton yakın görünümü](Buton_Detay.png) |
| Joystick’in basmalı düğmesi · **D12** | [D12 joystick paketini indir](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/50-Robotist_Sef_Kesir_Mutfagi/Robotist_Sef_D12_Ogrenci_Paketi.zip) | [Robotist_Sef_D12.mblock](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/50-Robotist_Sef_Kesir_Mutfagi/Robotist_Sef_D12.mblock) | [D12 şeması](Baglanti_D12.png) |

## 1 · Önce bağlantıları yap

USB kablosunu Uno’dan çıkar. Her iki seçenekte sensör bağlantısı aynıdır:

| HC-SR04 | Arduino Uno |
| --- | --- |
| VCC | 5V |
| GND | GND |
| TRIG | D3 |
| ECHO | D2 |

**D4 ayrı buton:** Breadboard üzerinde butonun karşı çapraz kontaklarını D4 ve GND’ye bağla. Delik delik bağlantı için [büyük şemayı](Baglanti.png) ve [buton detayını](Buton_Detay.png) izle.

**D12 joystick:** Joystick **SW → D12**, **GND → Uno’nun diğer GND pini**. Yalnız basmalı düğmeyi kullanıyoruz; VRx, VRy ve +5V bağlantısı gerekmez. Sensörün 5V bağlantısı yine gereklidir. Bu seçenek için breadboard gerekmez.

![D12 joystick ve HC-SR04 bağlantıları](Baglanti_D12.png)

İki hazır program da `INPUT_PULLUP` kullanır; harici direnç gerekmez. Joystick düğmesine aşağı doğru bas; sağa sola yatırmak miktarı değiştirmez. Miktarı el yüksekliğin belirler.

## 2 · Paketi aç ve mBlock’u kur

1. Yukarıdan bağlantına uygun **tek ZIP’i** indir ve bir klasöre çıkar.
2. [mBlock 5 masaüstü uygulamasını](https://mblock.cc/pages/downloads) kur. İlk açılışta Arduino Uno ve Upload Mode Broadcast uzantıları için internet gerekebilir.
3. D4 için `BASLA_BURADAN.html`, D12 için `D12_BASLA_BURADAN.html` dosyasını tarayıcıda aç. Resimli adımlar ZIP’in içinde bulunur.
4. mBlock’ta **Dosya → Aç** ile D4 için `Robotist_Sef.mblock`, D12 için `Robotist_Sef_D12.mblock` dosyasını aç. Görseller, sesler ve Uno programı içine gömülüdür.

## 3 · USB’yi tak, yükle ve oyna

1. Uno’yu USB veri kablosuyla bağla. **Arduino Uno → Yükle modu → Bağlan** ile doğru portu seç.
2. Arduino C düzenleyicisindeki hazır kodu değiştirmeden **Yükle** düğmesine bas. Bu, karttaki önceki programı değiştirir. D4/D12 seçeneğini değiştirirsen yeni seçeneğin kodunu tekrar yükle.
3. USB bağlı kalsın. **Yeşil bayrak → S** ile sensör modunu başlat. Avucunu sensörün **6–30 cm** üzerinde tut; ölçü kararlı olunca düğmeye basıp bırak.
4. Kartın yoksa **K** ile klavyeyi seç; **← →** ile miktarı ayarla, **Boşluk** veya **EKLE** ile onayla.

## Tarifleri nasıl hesaplarsın?

Soldaki **KİŞİ BAŞINA TARİF** miktarını siparişin kişi sayısıyla çarp. Sağdaki **SEÇTİĞİN TOPLAM** alanında sonucu seç. Örneğin **1/4 × 4 = 1**, **1/2 muz × 4 = 2 muz**. Muz adet ve kesirli muz olarak gösterilir; bardak birimi kullanılmaz.

Beş tarif: **meyveli yoğurt, yulaf kasesi, mini pankek, ince krep ve muzlu yulaf kurabiyesi**. İlk denemeden sonra sürpriz sipariş gelir; daha fazla kişiye göre miktarları yeniden hesapla. Yanlışta can kaybı yoktur, tekrar deneyebilirsin.

Üstte **MESAFE**, altta **MİKTAR** mesajı bulunur. Sensör seçimi kısa süre kararlı kaldığında güncellenir. Düğmeye basınca ekranda görünen miktar değerlendirilir; basılı tutmak tekrar eklemez. **M** veya ses düğmesiyle bilgisayar seslerini aç/kapat; **R** ile başa dön.

## Öğretmen notu

Öğrenme hedefleri: çeyrek–yarım–bütün ilişkisi, kesirlerde eşdeğerlik, miktar karşılaştırma ve kişi sayısıyla çarpma. Oyun ölçme etkinliğidir; gerçek mutfak uygulamasında bıçak, fırın ve sıcak yüzeyleri yetişkin kullanır.

**Kontroller:** 597 oyun senaryosu ve 19 seri alıcı kontrolü benzetimle geçti. D12 düğmesi ve sensör, Uno ile önceki canlı denemede çalıştı; son düzeltmenin tüm tarifleri fiziksel olarak yeniden oynanmadı. D4 devresi ve Windows kurulumu için gerçek cihaz testi tamamlanmadı.
