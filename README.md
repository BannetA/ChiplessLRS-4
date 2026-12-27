# ChiplessLRS 4: ELRS 4 (ESP32-S3-Zero ve ESP32-C3 SuperMini)

[HoarderSam/ChiplessLRS](https://github.com/HoarderSam/ChiplessLRS) projesinin değiştirilmiş sürümü.
Kart, radyo çipi olmadan kendi Wi-Fi alıcısıyla ExpressLRS 2.4 GHz paketlerini alır ve CRSF ya da servo PWM olarak verir.

**Web'den yükleme:** https://banneta.github.io/ChiplessLRS-4/

> Deneysel yazılım. Uçmadan önce failsafe ve menzil testi yapın.

## Aslından farkları

- ExpressLRS 4.x
- Waveshare ESP32-S3-Zero: CRSF ya da PWM, 250 Hz ya da 50 Hz
- ESP32-C3 SuperMini: CRSF ya da PWM, 250 Hz
- Ters IQ düzeltmesi: bağlama şifresine göre sinyal ters gelebilir, alıcı artık iki yönü de dener

## Bağlantı

### CRSF (uçuş kartı)

| Zero | C3 SuperMini | Uçuş kartı |
| --- | --- | --- |
| 1 numaralı pin | 4 numaralı pin | UART RX |
| GND | GND | GND |

Betaflight: o UART için "Serial RX" açın, alıcı protokolü olarak CRSF seçin.

### PWM (servo, ESC)

| Zero pini | C3 pini | Kanal | Sinyal kopunca |
| --- | --- | --- | --- |
| 1 | 0 | 1 | 1500 µs |
| 2 | 1 | 2 | 1500 µs |
| 3 | 3 | 3 | 988 µs |
| 4 | 4 | 4 | 1500 µs |
| 5 | 5 | 5 | 1500 µs |
| 6 | 6 | 6 | 1500 µs |

Servoları ayrı 5 V ile besleyin, GND'lerini kartın GND'sine bağlayın.

**RC araba:** Gazı 3. kanala vermeyin. İleri-geri ESC'de 988 µs tam geri demektir. Gazı 2. kanala (1500 µs = dur) bağlayın.

## Yükleme

En kolayı yukarıdaki web sayfası: kartı, hızı ve çıkışı seçip **Install** (yeni kart, şifre silinir) ya da **Update** (şifre kalır).

Elle yüklemek için dosyalar `release/` içinde: `ChiplessLRS-[C3-]CRSF|PWM-250Hz|50Hz-full.bin` ve `-app.bin` (C3 dosyalarında `C3-` vardır).

Switch mode: **Wide**.

BOOT tuşunu basılı tutarak USB'yi takın. [esptool-js](https://espressif.github.io/esptool-js/) sitesinde
`full` dosyasını `0x0`, `app` dosyasını `0x10000` adresine yükleyin.

Sonra seri monitörden (satır sonu "New Line") bağlama şifrenizi girin:

```
ELRSPHRASE sifreniz
```

## Bilinen sınırlar

- S3: kumandaya telemetri gönderilmez, CRSF'de RSSI/LQ yoktur.
- C3: yalnızca 250 Hz. Kumandaya sinyal kalitesi ve gücünü geri gönderir (düşük güçte). Kapatmak için seri monitöre `ELRSTLM OFF` yazın.
- Model Match yok sayılır.
- Kart çalışırken ısınabilir.
- `esp32c3-reader/` klasörü aslındaki gibidir, bu sürüme uyarlanmadı.

## Derleme

ESP-IDF 6.2 (`release/v6.2`) ile `esp-sdr-main` içinde, S3 için:

```
idf.py -DIDF_TARGET=esp32s3 "-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.defaults.iqb" build
```

C3 için:

```
idf.py -B build-c3 -DSDKCONFIG=build-c3/sdkconfig -DIDF_TARGET=esp32c3 build
```

Çıkış türü ve paket hızı `main/targets/esp32s3/elrs_config.h` içinden seçilir (iki kart için de).
CRSF pini S3'te `elrs_crsf.h`, C3'te `targets/esp32c3/elrs_output.h` içindedir. PWM pinleri `elrs_servo.h` içindedir.

## Katkı ve lisans

Asıl proje: HoarderSam. Temeli: ESPARGOS [ESP-SDR](https://espargos.net/espsdr/). Protokol:
[ExpressLRS](https://github.com/ExpressLRS/ExpressLRS). ExpressLRS ile resmi bir bağı yoktur.

GPL-3.0, bkz. [LICENSE](LICENSE). Bu sürüm Aralık 2026'da değiştirildi.
