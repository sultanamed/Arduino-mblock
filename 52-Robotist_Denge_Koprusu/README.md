# 52 · Mühendis Robotist — Denge Köprüsü

**Başlangıçta dengeyi keşfet, sonra joystick ile yükü taşı.** Mavi veya pembe mühendis Robotist ile **5 başlangıç + 5 orta + 5 zor, toplam 15 görev** çöz. Numaratörden hesapladığın kilogramı gir ve **#** ile deneyi başlat. Başlangıçta yüklerin yeri sabittir; orta ve zorda joystick ile uzaklığı değiştirirsin.

![Mühendis Robotist Denge Köprüsü tanıtımı](Tanitim.gif)

[Tanıtım GIF’ini indir — 19,4 saniye · 1,12 MB](Tanitim.gif) · **[Deneme paketini indir — ZIP · 2,34 MB](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/52-Robotist_Denge_Koprusu/Robotist_Denge_Koprusu_Deneme_Paketi.zip)**

ZIP yalnız **5 dosya** içerir: `Robotist_Denge_Koprusu.mblock`, çevrimdışı başlangıç rehberi ve üç bağlantı görseli. Görseller, animasyonlar ve Uno programı mBlock dosyasına gömülüdür. Ayrı Python veya seri köprü kurulumu gerekmez.

**Sürüm durumu:** Deneme sürümüdür. Gerçek Uno/joystick/numaratör/buzzer ve son mBlock uygulama oynanışı ayrıca doğrulanacaktır.

## 15 görevde ne öğrenilir?

| Seviye | Görevler | Çocuğun yapacağı |
| --- | --- | --- |
| **Başlangıç · 5 görev** | İki eş yük, daha dolu sepet, iki küçük yükü toplama, kasaları birleştirme ve eksik kütleyi tamamlama. | Yükler aynı uzaklıkta ve sabit durur. Yalnız kilogramı hesapla, gir ve dene. Joystick/ok tuşları konumu değiştirmez; yük kayıp düşmez. |
| **Orta · 5 görev** | Kütüphaneye farklı kitap kolilerini ulaştır; sonraki görevlerde eldeki blok veya yük sınırını da gözet. | Kütle ile uzaklığı birlikte düşün. Joystick ile yükü 1–3 m konumları arasında taşı. Birden fazla doğru çözüm olabilir. |
| **Zor · 5 görev** | Atölyenin birden fazla yükünü, sabit karşı yükü ve her görevde belirtilen toplam yük sınırını birlikte değerlendir. | Sol ve sağ etkileri topla; hem dengeyi sağla hem kapasite koşuluna uy. |

Kütleyi çocuk hesaplayıp girer; oyun doğru cevabı otomatik doldurmaz. **1–9 kg kısıtı kaldırıldı:** iki basamaklı pozitif tam sayılar da girilebilir. Görevde özel bir blok veya kapasite şartı varsa ekranda belirtilir. Orta seviyedeki uygun görevde **6 kg × 2 m**, **12 kg × 1 m** ile de dengelenebilir.

Aynı yerçekiminde iki tarafın **kütle × destekten uzaklık** toplamları karşılaştırılır. kg·m bir karşılaştırma değeridir; gerçek kuvvet momentinin birimi N·m'dir. Eğilme ve kayma kavramı anlatan animasyonlardır; gerçek köprü dayanım hesabı değildir.

## Malzemeler ve bağlantılar

- Arduino Uno ve USB veri kablosu
- 4×4, 16 tuşlu, 8 pinli numaratör
- İki eksenli, GND/+5V/VRx/VRy/SW pinli joystick
- Doğrudan sürülmeye uygun düşük akımlı pasif piezo buzzer
- 14 jumper kablo; breadboard zorunlu değil

**LCD ekran kullanılmıyor.** Eski ekranı USB çıkarılmışken ayır. Onun kullandığı 5V ve GND bağlantısını joystick'e ver; A4 ve A5 boş kalır. Numaratör ve D10 buzzer pinleri korunur.

| Parça | Arduino Uno bağlantısı |
| --- | --- |
| Joystick +5V | **5V** |
| Joystick GND | POWER sırasındaki **5V'nin hemen yanındaki GND** |
| Joystick VRx / VRy | **A0 / A1** |
| Joystick SW | Boş bırak |
| Numaratörün şemadaki 1–8 uçları | **D4, D5, D6, D7, D8, D9, D11, D13** |
| Buzzer + / − | **D10 / POWER sırasındaki diğer GND** |

Numaratörün tuşları sana, kablosu aşağı bakarken uçları soldan sağa say. Sekiz ucuna 5V veya GND bağlanmaz. Joystick'in sağ-sol hareketi A0'dan okunur; A1 bu oyunda hareket komutu üretmez. Joystick'i açılışta ortada bırak.

**[1 · Joystick](baglantilar/01_Joystick_Arduino_Uno.png)** · **[2 · Numaratör](baglantilar/02_Numarator_Arduino_Uno.png)** · **[3 · Buzzer](baglantilar/03_Buzzer_Son_Kontrol.png)**

![Joystick bağlantısı](baglantilar/01_Joystick_Arduino_Uno.png)

## İndir, aç, oyna

1. Bağlantıları USB çıkarılmışken yap. ZIP'i bir klasöre çıkar; resimli **BASLA_BURADAN.html** rehberini aç.
2. mBlock 5 masaüstünde **Dosya → Bilgisayarınızdan aç** ile **Robotist_Denge_Koprusu.mblock** dosyasını aç. Kart olmadan denemek için yeşil bayrak ve **KLAVYE** modunu kullan.
3. Donanım için Uno'yu USB veri kablosuyla bağla. **Arduino Uno → Bağlan → Yükle** modunda dosyaya gömülü hazır programı karta yükle. Bu işlem karttaki önceki programı değiştirir. İlk kullanımda resmi Arduino Uno ve Upload Mode Broadcast uzantılarının indirilmesi gerekebilir.
4. USB bağlı kalsın. Yeşil bayraktan sonra **ARDUINO** modunu seç. Eski uyumlu tuş eşlemesi korunur. Eşleme yoksa **bilgisayardaki oyun ekranında** gösterilen tuşlara sırayla basıp bırak: **1 2 3 A · 4 5 6 B · 7 8 9 C · * 0 # D**. Kurulum kartı tamamlanınca kapanır; ayrı ekran gerekmez.
5. Mühendisini ve seviyeyi seç. Başlangıçta kilogramı gir; orta ve zorda joystick ile konumu da ayarla. **#** ile dene; başarılı görevden sonra **#** ile devam et.

| Kontrol | İşlev |
| --- | --- |
| 0–9 tuşları | Bir veya iki basamaklı kilogramı yaz. |
| Joystick sağ-sol / klavye ← → | Orta ve zorda yükü 1–3 m arasında ilerlet; bırakınca yerinde kalır. Başlangıçta yerler sabittir. |
| # / Enter | Deneyi başlat; başarıdan sonra devam et. |
| * / X | Son rakamı sil. |
| A / B / C / D | Ayrıntı / ipucu / görevi yeniden başlat / sesi aç-kapat. |
| M | Menüye dön. |

**TUŞLAR** düğmesi numaratörün ekran karşılığını açar. Buzzer uyarısının sıklığı ve süresi değişir; ses yüksekliği ayarlanmaz.

## Doğrulama ve kod

Son sürümde **5.856 oyun kontrolü / 210 fizik durumu** ve **542 native paket, seri alıcı ve entegrasyon kontrolü** geçti. Görev geçişleri, iki basamaklı kütle girişi ve LCD olmadan ekrandan tuş eşleme doğrulandı. Uno kodu AVR için derlendi. ZIP bütünlüğü ve rehberin yerel bağlantıları kontrol edildi. Bu kontroller gerçek donanım ve native mBlock oynanışı yerine geçmez.

Uno programını incelemek için: [Robotist_Denge_Koprusu.ino](firmware/Robotist_Denge_Koprusu.ino). Oynamak için ayrıca indirmen gerekmez.
