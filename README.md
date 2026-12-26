# esp32-feeder

Prototype pakan ikan otomatis berbasis ESP32-C3 SuperMini, RTC DS3231, dan servo.

## Fitur

- Hotspot Wi-Fi dan web dashboard di `http://192.168.4.1`
- Jam RTC DS3231 melalui I2C
- Sinkronisasi waktu RTC dari browser
- Pemberian pakan manual dari web
- Jadwal pakan otomatis sampai 5 jadwal
- Jadwal bawaan pukul 07:00 dan 16:00
- LED onboard sebagai indikator proses pemberian pakan

## Wiring

| Komponen | ESP32-C3 SuperMini |
|---|---|
| Servo signal | GPIO4 |
| Servo VCC | 5V adaptor |
| Servo GND | GND |
| DS3231 VCC | 3V3 |
| DS3231 GND | GND |
| DS3231 SDA | GPIO6 |
| DS3231 SCL | GPIO7 |
| LED onboard | GPIO8 |

Gunakan adaptor regulated **5V 2A**. Semua GND harus terhubung bersama.

## Build dan upload

```bash
pio run
pio run --target upload
pio run --target monitor
```

Di mesin pengembangan proyek ini, PlatformIO tersedia pada:

```bash
~/.platformio/penv/bin/pio run
~/.platformio/penv/bin/pio run --target upload
~/.platformio/penv/bin/pio run --target monitor
```

Port serial yang dipakai adalah `/dev/ttyACM0` pada 115200 baud.
