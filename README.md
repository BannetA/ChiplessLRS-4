# ChiplessLRS 4.1: ELRS 4 (Waveshare ESP32-S3-Zero)

[HoarderSam/ChiplessLRS](https://github.com/HoarderSam/ChiplessLRS) projesinin değiştirilmiş sürümü.
Kart, radyo çipi olmadan kendi Wi-Fi alıcısıyla ExpressLRS 2.4 GHz paketlerini alır ve CRSF ya da servo PWM olarak verir.

> Deneysel yazılım. Uçmadan önce failsafe ve menzil testi yapın.

## Aslından farkları

- Kart: Waveshare ESP32-S3-Zero (4 MB flash, 2 MB quad PSRAM, WS2812 LED)
- ExpressLRS 4.x
- PWM servo çıkışlarına ek olarak CRSF seçeneği
- 250 Hz ve 50 Hz
- Ters IQ düzeltmesi: bağlama şifresine göre sinyal ters gelebilir, alıcı artık iki yönü de dener

## Bağlantı

### CRSF (uçuş kartı)

| Zero | Uçuş kartı |
| --- | --- |
| 1 numaralı pin | UART RX |
| GND | GND |

Betaflight: o UART için "Serial RX" açın, alıcı protokolü olarak CRSF seçin.

### PWM (servo, ESC)

| Zero pini | Kanal | Sinyal kopunca |
| --- | --- | --- |
| 1 | 1 | 1500 µs |
| 2 | 2 | 1500 µs |
| 3 | 3 | 988 µs |
| 4 | 4 | 1500 µs |
| 5 | 5 | 1500 µs |
| 6 | 6 | 1500 µs |

Servoları ayrı 5 V ile besleyin, GND'lerini Zero'nun GND'sine bağlayın.

**RC araba:** Gazı 3. kanala vermeyin. İleri-geri ESC'de 988 µs tam geri demektir. Gazı 2. kanala (1500 µs = dur) bağlayın.

## Yükleme

| Sürüm | Yeni kart (şifre silinir) | Güncelleme (şifre kalır) |
| --- | --- | --- |
| CRSF, 250 Hz | `release/ChiplessLRS-CRSF-250Hz-full.bin` | `release/ChiplessLRS-CRSF-250Hz-app.bin` |
| CRSF, 50 Hz | `release/ChiplessLRS-CRSF-50Hz-full.bin` | `release/ChiplessLRS-CRSF-50Hz-app.bin` |
| PWM, 250 Hz | `release/ChiplessLRS-PWM-250Hz-full.bin` | `release/ChiplessLRS-PWM-250Hz-app.bin` |
| PWM, 50 Hz | `release/ChiplessLRS-PWM-50Hz-full.bin` | `release/ChiplessLRS-PWM-50Hz-app.bin` |

Switch mode: **Wide**.

BOOT tuşunu basılı tutarak USB'yi takın. [esptool-js](https://espressif.github.io/esptool-js/) sitesinde
`full` dosyasını `0x0`, `app` dosyasını `0x10000` adresine yükleyin.

Sonra seri monitörden (satır sonu "New Line") bağlama şifrenizi girin:

```
ELRSPHRASE sifreniz
```

## Bilinen sınırlar

- CRSF çıkışında yalnızca kanallar gider; RSSI/LQ bilgisi yok.
- Kumandaya telemetri gönderilmez.
- Model Match yok sayılır.
- Kart çalışırken ısınabilir.
- `esp32c3-reader/` klasörü aslındaki gibidir, bu sürüme uyarlanmadı.

## Derleme

ESP-IDF 6.2 (`release/v6.2`) ile `esp-sdr-main` içinde:

```
idf.py -DIDF_TARGET=esp32s3 "-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.iqb" build
```

Çıkış türü ve paket hızı `main/targets/esp32s3/elrs_config.h` içinden seçilir.
CRSF pini `elrs_crsf.h`, PWM pinleri ve sinyal kopma değerleri `elrs_servo.h` içindedir.

## Katkı ve lisans

Asıl proje: HoarderSam. Temeli: ESPARGOS [ESP-SDR](https://espargos.net/espsdr/). Protokol:
[ExpressLRS](https://github.com/ExpressLRS/ExpressLRS). ExpressLRS ile resmi bir bağı yoktur.

GPL-3.0, bkz. [LICENSE](LICENSE). Bu sürüm Aralık 2026'da değiştirildi.
