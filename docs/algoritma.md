# Sistem Algoritması

## Genel Akış

```
Batarya tak → Sistem açılır
      ↓
ESP32 telefon hotspot'una bağlanır (WiFi STA modu)
      ↓
Telefon tarayıcısında http://gemi.local aç
      ↓
┌─────────────────────────────────────────┐
│ Joystick → Sol/Sağ motor PWM kontrolü  │ Anlık
│ IŞIK butonu → 4 LED aynı anda aç/kapat │ Toggle
│ YEM AT butonu → 3 yem motoru açılır    │ Elle kapatılıyor
│ GPS → Haritada gerçek zamanlı konum    │ Her 1 sn
│ Pusula → Yön açısı (°)                │ Her 1 sn
│ Hız → km/h                            │ Her 1 sn
│ Uydu sayısı → GPS sinyal kalitesi     │ Her 1 sn
└─────────────────────────────────────────┘
      ↓
Batarya çek → Sistem kapanır
```

## WiFi Bağlantı Mimarisi

```
Telefon → Kişisel Erişim Noktası (hotspot) açar
               ↓
         ESP32 bu hotspot'a client olarak bağlanır
               ↓
Telefon hem LTE internete hem ESP32'ye aynı anda bağlı
               ↓
Harita (OpenStreetMap) LTE'den yüklenir ✅
Gemi kontrolü ESP32'den gelir ✅
```

> **Neden bu mimari?**  
> Telefon ESP32'nin kendi AP'ine bağlandığında LTE kesilir, harita yüklenemez.  
> Telefon hotspot açarsa LTE'yi kaybetmez.

## Motor Kontrol Algoritması

```
Joystick (x, y) → diferansiyel motor hesabı:
  Sol Motor  = (y + x) × 255
  Sağ Motor  = (y - x) × 255
  
  İleri: y > 0
  Geri:  y < 0
  Sağa:  x > 0 (sağ motor yavaşlar)
  Sola:  x < 0 (sol motor yavaşlar)
```

## HTTP Endpoint'leri

| Endpoint | Parametre | Açıklama |
|----------|-----------|----------|
| GET / | — | Web arayüzü |
| GET /motor | sol, sag (-255..255) | Motor hız/yön |
| GET /isik | — | LED toggle |
| GET /yem | — | Yem motorları aç |
| GET /durum | — | GPS, pusula, hız JSON |

## /durum JSON Yanıtı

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
