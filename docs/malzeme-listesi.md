# Malzeme Listesi

## Temin Edilenler

| Parça | Model | Adet | Açıklama |
|-------|-------|------|----------|
| Mikrodenetleyici | ESP32-WROOM-32U | 1 | U.FL harici anten girişli |
| Motor Sürücü | L298N | 2 | #1 tahrik, #2 yem motorları |
| GPS Modülü | AT-GM098F | 1 | Dahili seramik anten, UART |
| Pusula | HMC5883L/QMC5883 (GY-271) | 1 | I2C, 3 eksen |
| Tahrik Motoru | DC Motor | 2 | Sağ/Sol itme |
| Yem Motoru | DC Motor | 3 | Aynı anda açılıyor, tek yönlü |
| Anten Kablosu | IPEX-SMA RF Kablo | 1 | ESP32 U.FL → SMA |
| Anten | 2.4GHz 5dBi | 1 | WiFi menzil artırıcı |
| WiFi Amplifikatör | Airgain N2420 | 1 | Anten zincirinde |
| LED Işık | 4 adet | 2 grup | Paralel bağlı, tek GPIO |
| Batarya | 7.4V 2S LiPo | 1 | Gemide mevcut |
| Batarya Göstergesi | — | 1 | Bağımsız modül, LiPo'ya direkt |

## Kullanılmayan / İptal Edilenler

| Parça | Neden? |
|-------|--------|
| Güç Anahtarı | İptal — batarya tak/çek ile açılıp kapanıyor |
| Voltaj Bölücü Dirençleri | Bağımsız batarya göstergesi kullanıldığı için gerek kalmadı |
