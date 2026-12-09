# 52 · Mühendis Robotist — Denge Köprüsü

**Yükü seç, yerini değiştir, dengeyi keşfet.** Mavi veya pembe mühendis Robotist ile köyün üç taşıma sorununu çöz. Numaratörden kilogramı gir, joystick ile yükü adım adım ilerlet, **#** ile deneyi başlat. Dengesiz düzenekte tabliye eğilir; hareketli yük güvenlik ağına kayabilir. Buzzer, dengesizlik arttıkça daha sık uyarır.

![Mühendis Robotist Denge Köprüsü: yükü ilerlet ve dengeyi dene](Tanitim.gif)

**Yükü ilerlet → kilogramı gir → # ile dengeyi dene.** Tanıtımda oyunun yük hareketi ve denge animasyonları gösterilir. [Tanıtım GIF’ini indir — 14,5 saniye · 0,64 MB](Tanitim.gif).

**[Deneme paketini indir — ZIP · 2,38 MB](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/52-Robotist_Denge_Koprusu/Robotist_Denge_Koprusu_Deneme_Paketi.zip)**

ZIP yalnız **6 dosya** içerir: `Robotist_Denge_Koprusu.mblock`, çevrimdışı başlangıç rehberi ve dört bağlantı görseli. Oyun görselleri, animasyonlar ve Uno programı mBlock dosyasına gömülüdür. Ayrı Python veya seri köprü kurulumu gerekmez.

**Sürüm durumu:** Otomatik oyun ve seri iletişim testleri geçti. Son sürümün mBlock uygulamasındaki oynanışı ve gerçek Uno/joystick/numaratör/LCD/buzzer denemesi henüz tamamlanmadı; bu paket deneme sürümüdür.

## Üç bölümde ne öğrenilir?

| Bölüm | Gerçek hayat sorunu | Öğrenme hedefi |
| --- | --- | --- |
| **Kolay · Fidanlar karşıya geçsin** | Köy bahçesine fidan kasaları aktarılacak. Karşı yükün kütlesini ve konumunu seç. | Kütle ve destek noktasına uzaklık birlikte dengeyi etkiler. Birden fazla doğru çözüm olabilir. |
| **Orta · Kütüphane için kitaplar** | Elinde yalnızca 4 kg karşı yük var; kitapları dengeleyerek aktar. | Daha küçük kütle, destekten daha uzağa konularak daha büyük kütleyi dengeleyebilir. |
| **Zor · Atölyenin son sevkiyatı** | Birden fazla yükü dengele ve sağ taraftaki toplam 7 kg sınırını aşma. | Etkileri topla; denge ve taşıma sınırı koşullarını birlikte değerlendir. |

Her deneyden önce hangi tarafın aşağı ineceğini tahmin et; sonucu inceleyip yeniden dene. Aynı yerçekiminde iki tarafın **kütle × destekten uzaklık** toplamları karşılaştırılır. Ekrandaki **kg·m**, bu karşılaştırmanın birimidir; gerçek kuvvet momentinin birimi N·m'dir. Eğilme ve kayma, kavramı anlatan animasyonlardır; gerçek köprü dayanım hesabı değildir.

## Malzemeler ve hazır Apartmanı bağlantısı

Arduino Uno, USB veri kablosu, 4×4 numaratör, 16×2 I2C LCD, iki eksenli joystick, doğrudan sürülmeye uygun düşük akımlı pasif piezo buzzer ve jumper kablolar gerekir. LCD ve joystick için ortak 5V/GND dağıtımında breadboard veya uygun Y dağıtıcı kullanılır.

**[51 · Robotist Apartmanı](../51-Robotist_Apartmani) kurulumu korunur.** LCD, numaratör ve buzzer kablolarını değiştirme; joystick'i ekle. Bağlantıları USB çıkarılmışken yap.

| Parça | Arduino Uno bağlantısı |
| --- | --- |
| Numaratörün şemadaki 1–8 uçları | **D4, D5, D6, D7, D8, D9, D11, D13** |
| LCD GND / VCC | Ortak GND / 5V |
| LCD SDA / SCL | **A4 / A5** |
| Buzzer + / − | **D10 / GND** |
| Joystick GND / +5V | Ortak GND / 5V |
| Joystick VRx / VRy | **A0 / A1** |
| Joystick SW | Kullanılmıyor; boş bırak |

Numaratörün tuşları sana, kablosu aşağı bakarken uçları soldan sağa say. Sekiz ucuna 5V veya GND bağlanmaz. Joystick'in sağ-sol hareketi A0'dan okunur; A1 bu oyunda hareket komutu üretmez. Uno'nun tek 5V soketini ortak güç hattına bağla; LCD ve joystick'i bu hattan ayrı jumperlarla besle.

**[1 · LCD](baglantilar/01_LCD_Arduino_Uno.png)** · **[2 · Numaratör](baglantilar/02_Numarator_Arduino_Uno.png)** · **[3 · Buzzer](baglantilar/03_Buzzer_Son_Kontrol.png)** · **[4 · Joystick ve ortak güç](baglantilar/04_Joystick_Ortak_Guc.png)**

![Joystick ve ortak güç bağlantısı](baglantilar/04_Joystick_Ortak_Guc.png)

İlk üç şema Apartmanı projesindeki görsellerle aynıdır. Dördüncü şema joystick'i ve ortak güç bağlantısını ekler.

## İndir, aç, oyna

1. ZIP'i bir klasöre çıkar; **BASLA_BURADAN.html** dosyasını aç. Dört bağlantı görseli bu rehberde bulunur.
2. mBlock 5 masaüstünde **Dosya → Bilgisayarınızdan aç** ile **Robotist_Denge_Koprusu.mblock** dosyasını aç. Yeşil bayrağa bas; önce **KLAVYE** modunda mühendisini ve bölümünü seç.
3. Donanımla oynamak için bağlantıları tamamla, joystick'i ortada bırak ve Uno'yu USB veri kablosuyla bağla. mBlock'ta **Arduino Uno → Bağlan → Yükle** modunda dosyaya gömülü hazır programı karta yükle. İlk kullanımda resmi Arduino Uno ve Upload Mode Broadcast uzantılarının indirilmesi gerekebilir.
4. Bu yükleme, karttaki Apartmanı programının yerine Denge Köprüsü programını koyar. Önceki uyumlu tuş eşlemesi korunur. Eşleme yoksa LCD'nin istediği 16 tuşa sırayla basıp bırak: **1 2 3 A · 4 5 6 B · 7 8 9 C · * 0 # D**.
5. USB bağlı kalsın. Yeşil bayraktan sonra menüde **ARDUINO** modunu seç. Numaratörle kütleyi yaz, joystick ile konumu seç ve **#** ile dene.

| Kontrol | İşlev |
| --- | --- |
| 0–9 | Kütleyi kilogram olarak gir; sayı ekranda görünür. |
| Joystick sağ-sol / klavye ← → | Yükü 1–3 m konumları arasında ilerlet; bırakınca yerinde kalır. |
| # / Enter | Deneyi başlat; başarıdan sonra devam et. |
| * / X | Son rakamı sil. |
| A / B / C / D | Ayrıntı / ipucu / bölümü yeniden başlat / sesi aç-kapat. |
| M | Menüye dön. |

Ekrandaki **TUŞLAR** düğmesi numaratörün ekran karşılığını açar. Buzzer'ın uyarı sıklığı ve süresi değişir; ses yüksekliği ayarlanmaz.

## Doğrulama ve kod

Son oyun motorunda **810 Scratch VM kontrolü ve 42 fizik durumu**, native mBlock paketinde **465 seri alıcı ve içerik koruma kontrolü** geçti. Uno kodu AVR için derlendi. ZIP bütünlüğü, gömülü oyun ve rehberin yerel bağlantıları doğrulandı. Gerçek donanım ve son mBlock oynanış kontrolü bekliyor.

Uno programını incelemek için: [Robotist_Denge_Koprusu.ino](firmware/Robotist_Denge_Koprusu.ino). Oynamak için ayrıca indirmen gerekmez.
