# 🚢 RC Bait Boat — ESP32 Gemi Kontrol Sistemi

> ESP32 tabanlı, WiFi üzerinden telefondan kontrol edilen RC balık yemi gemisi (bait boat) projesi.

Orijinal RF kumandası kayıp olan bir RC balık yemi gemisini, ESP32 mikrodenetleyici ile WiFi üzerinden telefon tarayıcısından kontrol eden bir sisteme dönüştürme projesidir.

---

## 📸 Proje Özeti

| Özellik | Detay |
|---------|-------|
| Platform | ESP32-WROOM-32U |
| Kontrol | Telefon tarayıcısı (web arayüzü) |
| Bağlantı | WiFi (telefon hotspot → ESP32 client) |
| Harita | OpenStreetMap (gerçek zamanlı GPS) |
| Menzil | ~150-250m (5dBi anten + Airgain) |

---

## ✨ Özellikler

- 🕹️ Joystick ile sağ/sol motor diferansiyel kontrolü (PWM hız ayarı)
- 🗺️ OpenStreetMap üzerinde gerçek zamanlı GPS konumu
- 🧭 3 eksen pusula ile yön bilgisi (QMC5883L)
- 🐟 Tek buton ile 3 yem motoru aynı anda çalıştırılır
- 💡 Tek buton ile 4 LED aç/kapat
- 📡 Telefon hotspot → ESP32 client modu (LTE internet kesilmez)
- 🌐 mDNS desteği — `http://gemi.local` adresi ile erişim

---

## 🔧 Donanım

| Parça | Model | Açıklama |
|-------|-------|----------|
| Mikrodenetleyici | ESP32-WROOM-32U | U.FL harici anten girişli |
| Motor Sürücü ×2 | L298N | #1 tahrik, #2 yem motorları |
| GPS Modülü | AT-GM098F | UART, 9600 baud |
| Pusula | GY-271 (QMC5883L) | I2C, 3 eksen |
| Batarya | 7.4V 2S LiPo | Gemide mevcut |
| Anten | 2.4GHz 5dBi + Airgain N2420 | WiFi menzil artırıcı |

→ Detaylı liste: [`docs/malzeme-listesi.md`](docs/malzeme-listesi.md)

---

## 📁 Klasör Yapısı

```
gemi-kontrol/
├── firmware/
│   └── gemi_kontrol/
│       └── gemi_kontrol.ino    ← Ana Arduino kodu (ESP32)
├── docs/
│   ├── pin-baglantilari.md     ← Tüm kablo bağlantıları
│   ├── malzeme-listesi.md      ← Kullanılan parçalar
│   ├── algoritma.md            ← Sistem nasıl çalışır
│   └── durum.md                ← Proje durumu ve yapılacaklar
├── .gitignore
├── LICENSE
└── README.md
```

---

## 🔌 Bağlantı Şeması

```
LiPo 7.4V
  ├── L298N #1 (12V) ──→ Tahrik Motorları (Sağ/Sol)
  ├── L298N #2 (12V) ──→ Yem Motorları (×3)
  └── L298N #1 (5V)  ──→ ESP32 (güç)

ESP32
  ├── GPIO32/25/26/33/27/14 → L298N #1 (tahrik)
  ├── GPIO5                 → L298N #2 (yem)
  ├── GPIO16/17             → GPS AT-GM098F (UART2)
  ├── GPIO21/22             → Pusula GY-271 (I2C)
  ├── GPIO13                → 4× LED
  └── U.FL → IPEX-SMA → Airgain → 5dBi Anten
```

→ Detay: [`docs/pin-baglantilari.md`](docs/pin-baglantilari.md)

---

## 🚀 Kurulum

### 1. Gereksinimler

- [Arduino IDE](https://www.arduino.cc/en/software) 1.8+ veya 2.x
- ESP32 Board Package (Espressif)
- USB Driver: CP2102 (Silicon Labs CP210x)

### 2. Arduino IDE Ayarları

**Board Package ekle** — Preferences → Additional Board URLs:
```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

**Kütüphaneleri yükle** (Library Manager):
```
TinyGPSPlus      → Mikal Hart
QMC5883LCompass  → MPrograms
```

### 3. Kodu Yükleme

1. `firmware/gemi_kontrol/gemi_kontrol.ino` dosyasını aç
2. WiFi bilgilerini düzenle:
```cpp
const char* WIFI_SSID = "TelefonunHotspotAdi";
const char* WIFI_PASS = "TelefonunSifresi";
```
3. **Board:** ESP32 Dev Module → **Port:** COM? seç → Yükle
4. Gerekirse yükleme sırasında BOOT butonuna bas

### 4. Kullanım

```
1. Telefondan kişisel erişim noktası (hotspot) aç
2. ESP32'yi çalıştır (LiPo tak)
3. Telefon tarayıcısında → http://gemi.local
4. Joystick ile gemiyi kontrol et!
```

---

## 🌐 Web Arayüzü

Telefon tarayıcısında çalışan kontrol paneli:

- **Harita** — OpenStreetMap üzerinde gerçek zamanlı gemi konumu
- **Joystick** — Dokunmatik motor kontrolü (diferansiyel sürücü)
- **Bilgi Çubuğu** — Uydu sayısı, hız (km/h), yön (°), koordinatlar
- **IŞIK** butonu — 4 LED aç/kapat
- **YEM AT** butonu — 3 yem motorunu çalıştır

---

## 📡 HTTP API

| Endpoint | Parametre | Açıklama |
|----------|-----------|----------|
| `GET /` | — | Web arayüzü (HTML) |
| `GET /motor` | `sol`, `sag` (-255..255) | Motor hız ve yön |
| `GET /isik` | — | LED toggle |
| `GET /yem` | — | Yem motorlarını çalıştır |
| `GET /durum` | — | GPS, pusula, hız (JSON) |

**`/durum` Yanıtı:**
```json
{
  "lat": 39.912345,
  "lon": 32.812345,
  "sats": 8,
  "speed": 2.3,
  "heading": 127,
  "led": 0
}
```

---

## 📶 Ağ Mimarisi

```
Telefon (Hotspot açık)
  ├── LTE bağlantısı → İnternet (OpenStreetMap haritası)
  └── WiFi           → ESP32 kontrolü (motor, GPS, LED...)

ESP32 → Telefon hotspot'una CLIENT olarak bağlanır
```

> **Neden bu mimari?** ESP32 kendi AP'i açınca telefon LTE'yi kaybeder, harita yüklenemez. Telefon hotspot açarsa ikisi birden çalışır.

---

## 📋 Proje Durumu

- [x] Donanım bağlantıları tamamlandı
- [x] Firmware yazıldı ve yüklendi  
- [x] Web arayüzü (harita, joystick, butonlar)
- [ ] WiFi bağlantı sorunu çözülüyor
- [ ] Açık havada GPS fix testi
- [ ] Pusula kalibrasyon testi
- [ ] Gerçek suda test

→ Detay: [`docs/durum.md`](docs/durum.md)

---

## ⚠️ Güvenlik Notu

`gemi_kontrol.ino` içindeki WiFi bilgilerini (`WIFI_SSID` / `WIFI_PASS`) gerçek değerlerle doldurursan, **commit etmeden önce tekrar placeholder'a çevir**.

---

## 📄 Lisans

Bu proje [MIT Lisansı](LICENSE) ile lisanslanmıştır.

---

## 👤 Yazar

**Hasan Sorut** — Öğrenci Projesi 🎓

> Katkı ve önerilere açıktır!
