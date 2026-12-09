# Arduino & mBlock Eğitim Serisi 🚀

Bu depo, Arduino programlamayı hem görsel blok tabanlı **mBlock** ile hem de geleneksel **Arduino C/C++ (CC)** kodları ile öğrenmek isteyenler için hazırlanmış kapsamlı bir eğitim serisidir.

Her ders; konu anlatımı, devre şeması (Tinkercad/Görsel), Arduino C/C++ kodları ve mBlock blok diyagramlarını içerir. Dileyen Tinkercad simülasyonu üzerinden, dileyen doğrudan kodlarla, dileyen de mBlock bloklarıyla projeleri takip edebilir.

---

## ⚖️ 52 · Mühendis Robotist — Denge Köprüsü

[![Mühendis Robotist: yükü seç, konumu değiştir, dengeyi keşfet](./52-Robotist_Denge_Koprusu/Tanitim.gif)](./52-Robotist_Denge_Koprusu)

**Arduino Uno + joystick + numaratör + D10 buzzer.** Beş başlangıç, beş orta ve beş zor görevde dengeyi keşfet. Başlangıçta yüklerin yeri sabittir; orta ve zorda joystick ile yükü ilerlet. Numaratörle hesapladığın kilogramı gir, **#** ile deneyini başlat. LCD gerekmez; kart olmadan klavyeyle de oynanır.

**[Deneme paketini indir (ZIP · 2,34 MB)](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/52-Robotist_Denge_Koprusu/Robotist_Denge_Koprusu_Deneme_Paketi.zip)** · **[52 · Oyun, bağlantılar ve kurulum](./52-Robotist_Denge_Koprusu)**

Otomatik testler geçti; son mBlock oynanışı ve gerçek donanım denemesi bekliyor.

---

<details>
<summary><strong>Önceki oyunlar · 49–51</strong></summary>

### 📬 51 · Robotist Apartmanı — Avludaki Şenlik

[![Robotist Apartmanı: doğru zili bul ve komşulara yardım et](./51-Robotist_Apartmani/Oynanis.gif)](./51-Robotist_Apartmani)

**Arduino Uno + 4×4 tuş takımı + 16×2 LCD + pasif piezo.** Mavi veya pembe Robotist ile dokuz daireli apartmanda görevleri çöz, doğru paketi seç ve zili çal. **5 temel, 5 orta, 5 zor bölümde** konum, sıralama ve mantık çalış; Robotist'i merdivenlerden komşularına ulaştır.

**[Öğrenci paketini indir (ZIP · 9,80 MB)](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/51-Robotist_Apartmani/Robotist_Apartmani_Ogrenci_Paketi.zip)** · **[Bağlantılar ve kurulum](./51-Robotist_Apartmani)**

---

### 👨‍🍳 50 · Robotist Şef — Kesir Mutfağı

[![Robotist Şef: sensörle miktar seç, kesirleri hesapla](./50-Robotist_Sef_Kesir_Mutfagi/Oynanis.png)](https://github.com/sultanamed/Arduino-mblock/tree/main/50-Robotist_Sef_Kesir_Mutfagi)

**Tek oyun, iki bağlantı seçeneği:** HC-SR04 mesafe sensörüyle ölçüyü seç; **D4 ayrı buton** veya **D12 joystick düğmesi** ile ekle. Mavi/pembe şeflerle beş tarifte kesirleri öğren, kişi sayısına göre miktarları büyüt ve kurabiyeleri hazırla. Kart olmadan klavyeyle de oynanır.

**[D4 buton ZIP’i](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/50-Robotist_Sef_Kesir_Mutfagi/Robotist_Sef_Ogrenci_Paketi.zip)** · **[D12 joystick ZIP’i](https://raw.githubusercontent.com/sultanamed/Arduino-mblock/main/50-Robotist_Sef_Kesir_Mutfagi/Robotist_Sef_D12_Ogrenci_Paketi.zip)** · **[Bağlantılar ve kurulum](https://github.com/sultanamed/Arduino-mblock/tree/main/50-Robotist_Sef_Kesir_Mutfagi)**

---

### 🐦 49 · Fıstık'ın İlk Uçuşu

[![Fıstık'ın İlk Uçuşu: gündüz, gün batımı ve gece rotalarında sensörle uçuş](./49-Fistikin_Ilk_Ucusu/tanitim/Fistikin_Ilk_Ucusu_Afis.png)](./49-Fistikin_Ilk_Ucusu)

**Fıstık ilk kez uçuyor.** Avucunu mesafe sensörünün üzerinde kaldırınca küçük kuş yükselir, indirince alçalır. Gündüz, gün batımı veya gece rotasını seç; üç canla kemerlerin arasından geç. Her kemerde puan zili çalar; puanın arttıkça geçitler hızlanır. Öğrenciler Arduino Uno ile sensörü bağlayabilir ya da kart olmadan **Boşluk** tuşuyla oynayabilir.

**[Öğrenci paketini indir (ZIP)](./49-Fistikin_Ilk_Ucusu/Fistikin_Ilk_Ucusu_Ogrenci_Paketi.zip?raw=true)** · **[Oyun, kurulum ve bağlantı şeması](./49-Fistikin_Ilk_Ucusu)**

---

</details>

## 📚 Ders İçeriği (Müfredat)

| Ders No | Proje / Konu Adı | Zorluk Derecesi | Bağlantılar |
| :---: | :--- | :---: | :---: |
| **01** | [Blink (Göz Kırpan LED)](./01-Blink) | 🟢 Başlangıç | [İncele](./01-Blink) |
| **02** | [Trafik Lambası](./02-Trafik_Lambasi) | 🟢 Başlangıç | [İncele](./02-Trafik_Lambasi) |
| **03** | [Blink Buzzer (Flaşör Buzzer)](./03-Blink_Buzzer) | 🟢 Başlangıç | [İncele](./03-Blink_Buzzer) |
| **04** | [RGB LED](./04-RGB_Led) | 🟢 Başlangıç | [İncele](./04-RGB_Led) |
| **05** | [Yürüyen Işık Devresi](./05-Yuruyen_Isik) | 🟢 Başlangıç | [İncele](./05-Yuruyen_Isik) |
| **06** | [PWM Sinyali ile LED Parlaklığı Ayarlama](./06-PWM_Led) | 🟢 Başlangıç | [İncele](./06-PWM_Led) |
| **07** | [Potansiyometre ile LED Parlaklığı Ayarlama](./07-Potansiyometre_LED) | 🟢 Başlangıç | [İncele](./07-Potansiyometre_LED) |
| **08** | [mBlock ile Değişken Oluşturma](./08-Degisken_Olusturma) | 🟢 Başlangıç | [İncele](./08-Degisken_Olusturma) |
| **09** | [Potansiyometre ile Flip Flop Devresi](./09-Potansiyometre_Flip_Flop) | 🟢 Başlangıç | [İncele](./09-Potansiyometre_Flip_Flop) |
| **10** | [Bir Buton ile LED Yakma Söndürme](./10-Buton_Toggle_LED) | 🟢 Başlangıç | [İncele](./10-Buton_Toggle_LED) |
| **11** | [Seri Port Ekranı Kullanımı](./11-Seri_Port) | 🟢 Başlangıç | [İncele](./11-Seri_Port) |
| **12** | [LDR ile LED Alarm (Sokak Lambası)](./12-LDR_LED_Alarm) | 🟡 Orta Seviye | [İncele](./12-LDR_LED_Alarm) |
| **13** | [LDR ile Canlı Mod (Live Mode)](./13-LDR_Canli_Mod) | 🟡 Orta Seviye | [İncele](./13-LDR_Canli_Mod) |
| **14** | [HC-SR04 Mesafe Ölçümü](./14-Mesafe_Sensoru) | 🟡 Orta Seviye | [İncele](./14-Mesafe_Sensoru) |
| **15** | [Araç Park Sensörü Yapımı](./15-Park_Sensoru) | 🟡 Orta Seviye | [İncele](./15-Park_Sensoru) |
| **16** | [HC-SR501 PIR Sensörü ile Hırsız Alarmı](./16-PIR_Hirsiz_Alarm) | 🟡 Orta Seviye | [İncele](./16-PIR_Hirsiz_Alarm) |
| **17** | [Alev Sensörü ile Yangın Alarmı](./17-Alev_Sensoru) | 🟡 Orta Seviye | [İncele](./17-Alev_Sensoru) |
| **18** | [MAX7219 Entegresi ile 8x8 LED Matris](./18-8x8_Matrix) | 🔴 İleri Seviye | [İncele](./18-8x8_Matrix) |
| **19** | [Potansiyometre ile RGB LED Kontrolü](./19-Potansiyometre_RGB_LED) | 🟢 Başlangıç | [İncele](./19-Potansiyometre_RGB_LED) |
| **20** | [LDR ile Işık Seviyesi Ölçümü](./20-LDR_Isik_Seviyesi) | 🟢 Başlangıç | [İncele](./20-LDR_Isik_Seviyesi) |
| **21** | [I2C LCD Ekran Kullanımı](./21-LCD_I2C_Ekran) | 🟡 Orta Seviye | [İncele](./21-LCD_I2C_Ekran) |
| **22** | [I2C LCD Türkçe Karakter Uygulaması](./22-LCD_I2C_Turkce) | 🟡 Orta Seviye | [İncele](./22-LCD_I2C_Turkce) |
| **23** | [Su Seviyesi ve Yağmur Alarmı](./23-Su_Seviye_Yagmur_Alarmi) | 🟡 Orta Seviye | [İncele](./23-Su_Seviye_Yagmur_Alarmi) |
| **24** | [Su Seviyesi LCD Ekran Göstergesi](./24-Su_Seviyesi_LCD_Ekran) | 🟡 Orta Seviye | [İncele](./24-Su_Seviyesi_LCD_Ekran) |
| **25** | [Toprak Nem Seviyesi LED Kontrolü](./25-Toprak_Nem_LED_Kontrol) | 🟡 Orta Seviye | [İncele](./25-Toprak_Nem_LED_Kontrol) |
| **26** | [Toprak Nemi LCD Ekran Göstergesi](./26-Toprak_Nemi_LCD_Ekran) | 🟡 Orta Seviye | [İncele](./26-Toprak_Nemi_LCD_Ekran) |
| **27** | [7 Segment Display 0-9 Sayıcı](./27-7_Segment_Sayici) | 🟡 Orta Seviye | [İncele](./27-7_Segment_Sayici) |
| **28** | [7 Segment Display Scoreboard Butonlu](./28-7_Segment_Scoreboard) | 🟡 Orta Seviye | [İncele](./28-7_Segment_Scoreboard) |
| **29** | [MQ-5 Gaz Sensörü ile Doğal Gaz Alarmı](./29-Gaz_Alarmi_MQ5) | 🟡 Orta Seviye | [İncele](./29-Gaz_Alarmi_MQ5) |
| **30** | [Servo Motor Uygulamaları](./30-Servo_Motor_Uygulamalari) | 🟡 Orta Seviye | [İncele](./30-Servo_Motor_Uygulamalari) |
| **31** | [LDR ile Servo Motor Kontrolü](./31-LDR_ile_Servo_Motor) | 🟡 Orta Seviye | [İncele](./31-LDR_ile_Servo_Motor) |
| **32** | [Mesafe Sensörlü Servo (Akıllı Bariyer)](./32-Mesafe_Sensorlu_Servo) | 🟡 Orta Seviye | [İncele](./32-Mesafe_Sensorlu_Servo) |
| **33** | [mBlock Canlı Çalıştırma Modu ve Kukla Etkileşimi](./33-Canli_Calistirma_Modu) | 🟢 Başlangıç | [İncele](./33-Canli_Calistirma_Modu) |
| **34** | [Bir Buton ile LED Yakma (Anlık Kontrol)](./34-Bir_Buton_LED_Basili) | 🟢 Başlangıç | [İncele](./34-Bir_Buton_LED_Basili) |
| **35** | [İki Buton ile LED Yakma Söndürme (Set-Reset)](./35-Iki_Buton_LED_Yakma_Sondurme) | 🟢 Başlangıç | [İncele](./35-Iki_Buton_LED_Yakma_Sondurme) |
| **36** | [Joystick ile Servo Motor Kontrolü](./36-Joystick_Servo_Motor) | 🟡 Orta Seviye | [İncele](./36-Joystick_Servo_Motor) |
| **37** | [Joystick ile Sıralı LED Yakma](./37-Joystick_Sirali_LED) | 🟡 Orta Seviye | [İncele](./37-Joystick_Sirali_LED) |
| **38** | [Röle ile Ev Elektriğinde Lamba Çalıştırma](./38-Role_Ev_Elektrigi_Lamba) | 🟡 Orta Seviye | [İncele](./38-Role_Ev_Elektrigi_Lamba) |
| **39** | [Röle ve Buton ile Lamba Yakma Söndürme](./39-Role_ve_Buton_Lamba) | 🟡 Orta Seviye | [İncele](./39-Role_ve_Buton_Lamba) |
| **40** | [Röle ve LDR ile Akşam Yanan Sokak Lambası](./40-Role_ve_LDR_Sokak_Lambasi) | 🟡 Orta Seviye | [İncele](./40-Role_ve_LDR_Sokak_Lambasi) |
| **41** | [Röle ve PIR Sensörlü Hırsız Alarmı](./41-Role_ve_PIR_Alarm) | 🟡 Orta Seviye | [İncele](./41-Role_ve_PIR_Alarm) |
| **42** | [LCD Ekranlı ve Toprak Nem Sensörlü Akıllı Sulama](./42-Sulama_Sistemi_Toprak_Nem_LCD) | 🔴 İleri Seviye | [İncele](./42-Sulama_Sistemi_Toprak_Nem_LCD) |
| **43** | [Ses ile Servo Motor ve Lamba Kontrolü](./43-Ses_ile_Servo_Lamba) | 🔴 İleri Seviye | [İncele](./43-Ses_ile_Servo_Lamba) |
| **44** | [Bluetooth Modülü (HC-05) ile LED Yakma](./44-Bluetooth_HC05_LED) | 🔴 İleri Seviye | [İncele](./44-Bluetooth_HC05_LED) |
| **45** | [Bluetooth ile LED Parlaklığı Ayarlama (PWM)](./45-Bluetooth_HC05_LED_PWM) | 🔴 İleri Seviye | [İncele](./45-Bluetooth_HC05_LED_PWM) |
| **46** | [Bluetooth ile RGB LED Kontrolü](./46-Bluetooth_RGB_LED) | 🔴 İleri Seviye | [İncele](./46-Bluetooth_RGB_LED) |
| **47** | [IR Kumanda ile Kapı Kontrolü](./47-IR_Kumanda_Kapi_Kontrol) | 🟡 Orta Seviye | [İncele](./47-IR_Kumanda_Kapi_Kontrol) |
| **48** | [Bulut Pilotu — Joystick ile Uçak Oyunu](./48-Bulut_Pilotu_Joystick_Ucak_Oyunu) | 🔴 İleri Seviye | [İncele](./48-Bulut_Pilotu_Joystick_Ucak_Oyunu) |
| **49** | [Fıstık'ın İlk Uçuşu — Mesafe Sensörlü Kuş Oyunu](./49-Fistikin_Ilk_Ucusu) | 🟡 Orta Seviye | [İncele](./49-Fistikin_Ilk_Ucusu) |
| **50** | [Robotist Şef — Kesir Mutfağı · D4 / D12](https://github.com/sultanamed/Arduino-mblock/tree/main/50-Robotist_Sef_Kesir_Mutfagi) | 🟡 Orta Seviye | [İncele](https://github.com/sultanamed/Arduino-mblock/tree/main/50-Robotist_Sef_Kesir_Mutfagi) |
| **51** | [Robotist Apartmanı — Avludaki Şenlik](./51-Robotist_Apartmani) | 🟢🟡🔴 3 Seviye | [İncele](./51-Robotist_Apartmani) |
| **52** | [Mühendis Robotist — Denge Köprüsü](./52-Robotist_Denge_Koprusu) | 🟢🟡🔴 15 Görev | [İncele](./52-Robotist_Denge_Koprusu) |

*Yeni dersler düzenli olarak eklenecektir!* 🎛️

---

## 🛠️ Kullanılan Araçlar

*   **Donanım:** Arduino Uno, Breadboard, LED, Direnç (220Ω), Jumper Kablolar.
*   **Yazılım & Simülasyon:**
*   [mBlock 5](https://www.mblock.cc/en/download/) (Blok Tabanlı Kodlama)
*   [Arduino IDE](https://www.arduino.cc/en/software) (C/C++ Kodlama)
*   [Tinkercad Circuits](https://www.tinkercad.com/) (Çevrimiçi Devre Simülasyonu)

---

## 🤝 Katkıda Bulunma

Eğer bu seriye katkıda bulunmak isterseniz, lütfen bir Pull Request (PR) açın veya hata/önerilerinizi Issues kısmından bildirin.

---

**Hazırlayan:** [sultanamed](https://github.com/sultanamed) 💻  
www.robotist.fun  
Hayal gücünü kodla, geleceği robotla!
