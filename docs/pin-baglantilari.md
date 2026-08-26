# Pin Bağlantıları

## Güç Devresi

```
LiPo (+) → L298N #1 (+12V)
LiPo (+) → L298N #2 (+12V)
LiPo (−) → L298N #1 (GND)
LiPo (−) → L298N #2 (GND)

L298N #1 (5V) → ESP32 (5V pini)
L298N #1 (GND) → ESP32 (GND pini)
```

> Batarya takılınca sistem açılır, çekilince kapanır. Anahtar yok.

---

## L298N #1 — Tahrik Motorları

| L298N #1 Pin | ESP32 GPIO | Açıklama |
|-------------|-----------|----------|
| ENA | GPIO32 | Sol motor hız (PWM) |
| IN1 | GPIO25 | Sol motor ileri |
| IN2 | GPIO26 | Sol motor geri |
| IN3 | GPIO27 | Sağ motor ileri |
| IN4 | GPIO14 | Sağ motor geri |
| ENB | GPIO33 | Sağ motor hız (PWM) |
| OUT1, OUT2 | — | Sol Motor |
| OUT3, OUT4 | — | Sağ Motor |

> ENA ve ENB jumper'ları çıkarılmış, GPIO'dan PWM ile kontrol ediliyor.

---

## L298N #2 — Yem Motorları

| L298N #2 Pin | Bağlantı | Açıklama |
|-------------|---------|----------|
| ENA | Jumper (5V) | Her zaman aktif |
| ENB | Jumper (5V) | Her zaman aktif |
| IN1 | GPIO5 | Aç komutu |
| IN3 | GPIO5 | Aç komutu (IN1 ile aynı pin) |
| IN2 | GND | Sabit düşük |
| IN4 | GND | Sabit düşük |
| OUT1+OUT2 | Motor 1 + Motor 2 paralel | Yem motor |
| OUT3+OUT4 | Motor 3 | Yem motor |

> 3 yem motoru aynı anda açılır. Elle kapatılıyor (tek yönlü komut).

---

## GPS — AT-GM098F

| GPS Pin | ESP32 GPIO | Açıklama |
|---------|-----------|----------|
| T (TX) | GPIO16 | UART2 RX |
| R (RX) | GPIO17 | UART2 TX |
| V (VCC) | 3.3V | Güç |
| G (GND) | GND | Toprak |
| P (PPS) | Bağlanmıyor | — |
| E (Enable) | Bağlanmıyor | — |

---

## Pusula — GY-271 (HMC5883L/QMC5883)

| GY-271 Pin | ESP32 GPIO | Açıklama |
|-----------|-----------|----------|
| SDA | GPIO21 | I2C Data |
| SCL | GPIO22 | I2C Clock |
| VCC | 3.3V | Güç |
| GND | GND | Toprak |

---

## LED — 4 Işık

```
Tüm kırmızı/pembe (+) → GPIO13 (her birine 220Ω direnç)
Tüm siyah/beyaz (−)   → GND
```

> Tek butonla hepsi açılır/kapanır.

---

## Anten Zinciri

```
ESP32 U.FL → IPEX-SMA Kablo → Airgain N2420 → 5dBi Anten
```

---

## Batarya Göstergesi

```
(+) → LiPo (+) direkt
(−) → LiPo (−) direkt
```

> ESP32'ye bağlanmıyor, bağımsız modül.
