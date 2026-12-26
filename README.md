# ChiplessLRS 4.1: ELRS 4 + CRSF (Waveshare ESP32-S3-Zero)

[HoarderSam/ChiplessLRS](https://github.com/HoarderSam/ChiplessLRS) projesinin değiştirilmiş sürümü.
Kart, radyo çipi olmadan kendi Wi-Fi alıcısıyla ExpressLRS 2.4 GHz paketlerini alır ve uçuş kartına CRSF olarak verir.

> Deneysel yazılım. Uçuşta denenmedi. Failsafe ve menzil testini yapmadan uçurmayın.

## Aslından farkları

- Kart: Waveshare ESP32-S3-Zero (4 MB flash, 2 MB quad PSRAM, WS2812 LED)
- ExpressLRS 4.x
- PWM servo çıkışları yerine CRSF
- Ters IQ düzeltmesi: bağlama şifresine göre sinyal ters gelebilir, alıcı artık iki yönü de dener

## Bağlantı

| Zero | Uçuş kartı |
| --- | --- |
| 1 numaralı pin | UART RX |
| GND | GND |

Betaflight: o UART için "Serial RX" açın, alıcı protokolü olarak CRSF seçin.

## Yükleme

| Kumanda ayarı | Yeni kart (şifre silinir) | Güncelleme (şifre kalır) |
| --- | --- | --- |
| 250 Hz, telemetry 1:2 | `release/ChiplessLRS-full.bin` | `release/ChiplessLRS-app.bin` |
| 50 Hz, telemetry 1:16 | `release/ChiplessLRS-50Hz-full.bin` | `release/ChiplessLRS-50Hz-app.bin` |

Switch mode: **Wide**.

BOOT tuşunu basılı tutarak USB'yi takın. [esptool-js](https://espressif.github.io/esptool-js/) sitesinde
`full` dosyasını `0x0`, `app` dosyasını `0x10000` adresine yükleyin.

Sonra seri monitörden (satır sonu "New Line") bağlama şifrenizi girin:

```
ELRSPHRASE sifreniz
```

## Bilinen sınırlar

- 250 Hz sürümü gerçek kartta uçuş kartıyla denendi. 50 Hz sürümü kartta henüz doğrulanmadı.
- Uçuş kartına yalnızca kanallar gider; RSSI/LQ bilgisi yok.
- Kumandaya telemetri gönderilmez.
- Model Match yok sayılır.
- Kart çalışırken ısınabilir.
- `esp32c3-reader/` klasörü aslındaki gibidir, bu sürüme uyarlanmadı.

## Derleme

ESP-IDF 6.2 (`release/v6.2`) ile `esp-sdr-main` içinde:

```
idf.py -DIDF_TARGET=esp32s3 "-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.iqb" build
```

Paket hızı `main/targets/esp32s3/elrs_follow.h` içindeki `FOLLOW_AUTO_SF` ile seçilir (6 = 250 Hz, 8 = 50 Hz).
Çıkış pini `elrs_crsf.h` içindeki `CRSF_TX_PIN` değeridir.

## Katkı ve lisans

Asıl proje: HoarderSam. Temeli: ESPARGOS [ESP-SDR](https://espargos.net/espsdr/). Protokol:
[ExpressLRS](https://github.com/ExpressLRS/ExpressLRS). ExpressLRS ile resmi bir bağı yoktur.

GPL-3.0, bkz. [LICENSE](LICENSE). Bu sürüm Aralık 2026'da değiştirildi.
