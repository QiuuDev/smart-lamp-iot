# Smart Lamp IoT (ESP8266 + Adafruit IO MQTT)

Proyek kendali lampu pintar berbasis **IoT (Internet of Things)** menggunakan mikrokontroler **ESP8266 (NodeMCU)** yang terhubung ke broker MQTT **Adafruit IO** untuk menyalakan dan mematikan modul relay dari jarak jauh. Proyek ini juga menjadi materi praktik pada kegiatan *Workshop Smartlamp Berbasis IoT* bersama Bebras Biro UBG.

## Fitur Utama

- **Kontrol Jarak Jauh via MQTT:** ESP8266 melakukan *subscribe* ke feed Adafruit IO (`io.adafruit.com:1883`) dan membaca nilai perintah (`0` / `1`) secara real-time.
- **Kendali Modul Relay:** menggerakkan pin `D1 (GPIO5)` dengan kondisi awal aman (`LOW` / lampu mati saat perangkat pertama kali menyala).
- **Auto-Reconnect MQTT:** dilengkapi fungsi `MQTT_connect()` dengan mekanisme percobaan ulang otomatis saat koneksi terputus.

## Komponen & Pinout

| Komponen | Koneksi / Pin |
|----------|---------------|
| Mikrokontroler | NodeMCU ESP8266 |
| Modul Relay (IN) | `D1` (`GPIO5`) |
| Lampu AC/DC | Terminal Relay (COM & NO) |

### Wiring Diagram

![Wiring Diagram Smart Lamp](wiring_diagram_Smart_Lamp%20.png)

## Dependensi Arduino IDE

Install library berikut melalui Library Manager Arduino IDE:
- Board package **ESP8266** (`ESP8266WiFi.h`)
- **Adafruit MQTT Library** (`Adafruit_MQTT.h`, `Adafruit_MQTT_Client.h`)

## Cara Menggunakan

1. Buka `kode_smart_lamp.ino` di Arduino IDE.
2. Isi konfigurasi WiFi dan akun Adafruit IO Anda pada bagian konstanta:
   ```cpp
   #define WLAN_SSID "<nama_wifi>"
   #define WLAN_PASS "<password_wifi>"
   #define AIO_USERNAME "<username_adafruit>"
   #define AIO_KEY "<key_adafruit>"
   ```
3. Ganti `<nama_feed>` sesuai nama feed sakelar (Toggle) yang dibuat di dashboard Adafruit IO.
4. Pilih board **NodeMCU 1.0 (ESP-12E Module)** dan upload program ke perangkat.
5. Pantau log koneksi pada Serial Monitor dengan baud rate `115200`.

> **Catatan Keselamatan:** Berhati-hatilah saat menghubungkan relay ke jalur listrik AC 220V. Pastikan seluruh kabel terisolasi dengan baik sebelum menyalakan sumber listrik.

---

Proyek oleh [Muhammad Qodri (@QiuuDev)](https://github.com/QiuuDev)
