# Otonom Mobil Robot & Uzaktan Kontrol Sistemi 🤖

*Bunu [İngilizce (English)](README.md) olarak okuyun*

Bu depo (repository), otonom olarak ve uzaktan kontrolle çalışabilen bir mobil robotun tüm kaynak kodlarını, donanım tasarım belgelerini, 3D mekanik modellerini ve algoritmalarını içermektedir. Gerçek zamanlı sensör veri işleme ve dinamik yol bulma algoritmaları kullanan bu robot, 30 cm genişliğindeki engelli labirentlerde kendi başına navigasyon yapabilmektedir.

| Robot ve kumanda | CAD modeli |
|---|---|
| <img src="photos/Autonomous_Robot_Hardware.jpeg" height="300" alt="Mobil robot ve kumandası"> | <img src="photos/Autonomous_Robot_CAD_Model.png" height="300" alt="Robotun CAD modeli"> |

## 🌟 Anahtar Özellikler

* **Otonom Labirent Navigasyonu:** Canlı sensör verilerine dayanarak bilinmeyen ortamların haritasını çıkarmak ve gezinmek için özel `Flood Fill` (Taşma/Yayılma) ve `Sağ El Kuralı` algoritmaları uygulanmıştır.
* **Özel 3D Baskı Şasi (Chassis):** Elektronik bileşenleri ve motorları verimli bir şekilde barındırmak için tamamen özel tasarlanmış, çok katmanlı 3D mekanik yapı (sensör tutucular ve plakalar dahil) içerir.
* **TCP/IP Wi-Fi Haberleşmesi:** Uzaktan kumanda ile robot arasında özel olarak paketlenmiş seri verileri iletmek için iki ESP8266-01 modülü arasında İstemci-Sunucu (Client-Server) mimarisi kurulmuştur.
* **Akıllı PID Kontrolü:** Ultrasonik ve IR sensörlerinden alınan verilerle Oransal-Türevsel (PD) mantık kullanılarak robot dar koridorlarda tam merkezde tutulur.
* **Güvenli Mantık Seviyesi Entegrasyonu:** 5V mantık (Arduino Nano) ile 3.3V mantığı (ESP8266) güvenli bir şekilde birbirine bağlamak için özel tasarlanmış bir Voltaj Seviye Kaydırıcı (Gerilim Bölücü) devresi içerir.

## 🛠️ Donanım ve Mekanik Mimarisi

### Mekanik Tasarım (CAD)
Robotun şasisi tamamen bilgisayar ortamında tasarlanmış ve 3D yazıcı ile üretilmiştir. Üretime hazır `.stl` ve `.step` dosyaları repoda yer almaktadır:
* Yapısal bütünlük ve elektronik montajı için **Alt ve Üst Plakalar** (Under & Upper plates).
* HC-SR04 ve Sharp IR modüllerinin milimetrik hizalanması için özel **Sensör Tutucular** (Sensors holder).
* Katmanlar arası boşluğu sağlayan özel yapısal **Ayaklar** (Plate leg).

### Elektronik Bileşenler
* **Ana Mikrodenetleyici:** Arduino Nano (Mantık, sensör işleme, motor kontrolü)
* **Wi-Fi / İletişim Modülü:** ESP8266-01 (TCP Bouncer)
* **Sensors:** 
  * HC-SR04 (Ultrasonik - Ön mesafe)
  * Sharp IR GP2Y0A41SK0F (Kızılötesi - Yan mesafeler)
  * DHT11 (Sıcaklık / Nem telemetri verisi)
* **Motor & Sürücü:** TB6612FNG Modülü ile sürülen Çift TT DC Redüktörlü Motorlar
* **Güç Yönetimi:** ESP8266 için LD1117V33 Voltaj Regülatörü

### Voltaj Seviyesi Kaydırma (5V ↔ 3.3V)
ESP8266 kesinlikle 3.3V ile çalıştığı için, Arduino'nun 5V TX pinini doğrudan ona bağlamak çipe zarar verecektir. Bu sebeple `1kΩ` ve `2kΩ` dirençler kullanılarak bir gerilim bölücü (voltage divider) uygulanmıştır:
`Arduino TX (5V) → [1kΩ] → ESP RX → [2kΩ] → GND` işlemi güvenli bir `3.33V` sinyali üretir.

## 💻 Yazılım Mimarisi (OOP)

Kod altyapısı **PlatformIO** ortamında **C++** ile yazılmış olup, temiz bir mimari sağlamak için yoğun olarak Nesne Yönelimli Programlama (OOP) kullanılmıştır:
* `Communication.cpp`: TCP bağlantısı için seri veri paketleme ve çözümleme (parsing) işlemlerini yönetir.
* `Sensors.cpp`: ADC okuma, Sharp IR sensörleri için medyan filtreleme (bubble sort) ve ultrasonik sinyal süre hesaplamalarını yapar.
* `Motors.cpp`: Yüksek frekanslı motor kontrolü için `Timer0` ve `Timer2` Fast PWM register'larını doğrudan değiştirir, ancak Arduino'nun varsayılan `millis()` fonksiyonunu bozmamak için Prescaler değerlerini özenle korur.
* `FloodFill.cpp`: Dinamik uzaklık haritaları çıkaran ana algoritma.

## 🚀 Nasıl Kurulur ve Yüklenir (Flashing)

1. **Gereksinimler:** [VS Code](https://code.visualstudio.com/) ve [PlatformIO Eklentisini](https://platformio.org/) bilgisayarınıza kurun.
2. **Arduino Nano Yüklemesi:**
   * PlatformIO'da `Platformio_folder/arduino_nano` klasörünü açın.
   * Arduino Nano'yu USB ile bilgisayarınıza bağlayın.
   * **Upload (Yükle)** butonuna tıklayın.
3. **ESP8266-01 Yüklemesi:**
   * PlatformIO'da `Platformio_folder/esp-01` klasörünü açın.
   * *Önemli:* Kendi ağınıza bağlanması için `src/main.cpp` içindeki `ssid` ve `password` değişkenlerini güncelleyin.
   * ESP8266'yı bir FTDI programlayıcı (veya Arduino üzerinden bypass) ile bağlayın.
   * **Upload (Yükle)** butonuna tıklayın.

---
