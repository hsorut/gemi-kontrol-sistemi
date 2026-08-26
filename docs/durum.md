# Proje Durumu — 2026-08-20

## Tamamlanan Adımlar

### Donanım
- [x] Güç devresi — LiPo → L298N #1 ve #2
- [x] L298N #1 → ESP32 güç (5V ve GND)
- [x] L298N #1 tahrik motor kontrol pinleri (ENA/IN1-4/ENB → GPIO32/25/26/33/27/14)
- [x] L298N #2 yem motor kontrol pinleri (IN1+IN3 → GPIO5, IN2+IN4 → GND)
- [x] GPS AT-GM098F bağlantısı (UART2: GPIO16/17)
- [x] Pusula GY-271 bağlantısı (I2C: GPIO21/22)
- [x] 4x LED paralel bağlantısı (GPIO13, 220Ω direnç)
- [x] Anten zinciri (U.FL → IPEX-SMA → Airgain → 5dBi)
- [x] Batarya göstergesi (LiPo'ya direkt)

### Yazılım
- [x] Arduino IDE kurulumu
- [x] ESP32 board package kurulumu
- [x] TinyGPSPlus kütüphanesi kurulumu
- [x] QMC5883LCompass kütüphanesi kurulumu
- [x] CP2102 USB driver kurulumu (Silicon Labs)
- [x] Kod yazıldı ve ESP32'ye yüklendi
- [x] Web arayüzü (harita, joystick, LED, yem butonları)

## Bekleyen Sorun

### WiFi Bağlantısı
- **Hata kodu 6** (WL_DISCONNECTED) — ESP32 ağı buluyor ama bağlanamıyor
- Sebep: Büyük ihtimalle şifre hatası
- **Yapılacak:** Şifreyi doğrula, firmware'i güncelle, test et

## Sıradaki Adımlar

1. WiFi bağlantısını çöz
2. Telefon tarayıcısından `http://gemi.local` aç
3. Joystick ile motor testi
4. LED testi
5. Yem motor testi
6. GPS fix testi (açık havada)
7. Pusula kalibrasyon testi
8. Gemiye montaj
9. Su testi
