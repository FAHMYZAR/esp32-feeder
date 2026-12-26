# ESP32 Feeder — Pakan Ikan Otomatis

Prototype pakan ikan otomatis berbasis **ESP32-C3 SuperMini**, modul RTC **DS3231**, dan servo. ESP32 membuat hotspot Wi-Fi sendiri, lalu jadwal dan pemberian pakan dikontrol dari web dashboard di HP.

URL dashboard: <http://192.168.4.1>

## Fitur

- Hotspot Wi-Fi `esp32-ku` dengan web dashboard
- Jam RTC DS3231 melalui I2C
- Sinkronisasi waktu RTC dari waktu HP/browser
- Tombol **Beri Pakan Sekarang** untuk pemberian pakan manual
- Jadwal pakan otomatis, maksimal 5 jadwal
- Jadwal bawaan: **07:00** dan **16:00**
- LED onboard ESP32-C3 sebagai indikator saat servo bergerak
- Gerakan servo halus secara bertahap untuk mengurangi lonjakan arus

> Catatan: jadwal saat ini masih disimpan di RAM. Setelah ESP32 restart, jadwal kembali ke bawaan `07:00` dan `16:00`.

---

## 1. Komponen yang dibutuhkan

### Elektronik

| Komponen | Keterangan |
|---|---|
| ESP32-C3 SuperMini | Controller utama |
| DS3231 RTC module | Jam real-time, antarmuka I2C |
| Servo SG90 / MG90S | Membuka/menutup saluran pakan |
| Adaptor 5V 2A | Sumber daya utama ESP32, servo, dan RTC |
| Breadboard mini 170 titik | Prototyping |
| Kabel jumper | Merah, hitam, oranye/kuning, biru, hijau, dll. |
| Kabel USB-C | Kabel data, bukan sekadar kabel charger |

Tidak diperlukan komponen berikut untuk prototype ini:

- LED eksternal dan resistor — indikator memakai LED onboard ESP32
- Kapasitor — belum wajib untuk pengujian awal
- Stepdown LM2596S — tidak dipakai karena adaptor sudah mengeluarkan 5V

### Software

- Visual Studio Code (VS Code)
- Ekstensi **PlatformIO IDE**
- Git

---

## 2. Wiring

Gunakan adaptor regulated **5V 2A**. Semua pin GND harus terhubung bersama.

### ESP32-C3 SuperMini ke servo

| Servo | Sambungkan ke |
|---|---|
| Merah / VCC | +5V adaptor |
| Cokelat atau hitam / GND | GND |
| Oranye atau kuning / signal | **GPIO4** ESP32 |

Pada pinout ESP32-C3 SuperMini yang dipakai proyek ini, GPIO4 adalah pin bertuliskan `4`, tepat di bawah pin `3.3` pada sisi kiri board.

### ESP32-C3 SuperMini ke DS3231

| DS3231 | ESP32-C3 SuperMini |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO6 |
| SCL | GPIO7 |

### Distribusi daya

```text
Adaptor 5V 2A (+5V)
├── ESP32-C3 SuperMini pin 5V
└── Servo VCC (kabel merah)

Adaptor GND
├── ESP32-C3 SuperMini GND
├── Servo GND (kabel cokelat/hitam)
└── DS3231 GND

ESP32-C3 SuperMini 3V3
└── DS3231 VCC

ESP32-C3 SuperMini GPIO4 ── Servo signal
ESP32-C3 SuperMini GPIO6 ── DS3231 SDA
ESP32-C3 SuperMini GPIO7 ── DS3231 SCL
ESP32-C3 SuperMini GPIO8 ── LED onboard
```

### Peringatan daya

1. Jangan beri daya servo dari pin `3V3`. Servo harus dari adaptor 5V.
2. Jangan masukkan 5V ke pin `3V3` atau pin GPIO.
3. Semua GND wajib menjadi satu titik bersama.
4. Saat flashing, ESP32 cukup diberi daya dari USB laptop.
5. **Jangan menyalakan adaptor 5V dan USB laptop secara bersamaan** selama prototype ini. Cabut salah satu sumber sebelum mengganti mode.
6. Periksa kembali label pin fisik pada board. Urutan pin ESP32-C3 SuperMini dapat sedikit berbeda antarprodusen.

---

## 3. Setup dari awal di VS Code

### Langkah 1 — Clone repository

Buka terminal, lalu jalankan:

```bash
git clone https://github.com/FAHMYZAR/esp32-feeder.git
cd esp32-feeder
code .
```

Perintah terakhir membuka folder proyek di VS Code.

Alternatif tanpa terminal:

1. Buka VS Code.
2. Pilih **File > Open Folder**.
3. Pilih folder hasil clone/download proyek.
4. Jika VS Code menanyakan trust penulis, pilih folder ini sebagai *trusted* agar PlatformIO dapat berjalan.

### Langkah 2 — Install ekstensi PlatformIO IDE

1. Buka panel Extensions di VS Code (`Ctrl+Shift+X`).
2. Cari **PlatformIO IDE** dari publisher PlatformIO.
3. Klik **Install**.
4. Setelah selesai, reload VS Code bila diminta.

Buka folder proyek sekali lagi bila perlu. File proyek juga merekomendasikan ekstensi yang sama ketika VS Code membaca `.vscode/extensions.json`.

### Langkah 3 — Tunggu PlatformIO selesai menyiapkan proyek

Saat folder pertama dibuka, PlatformIO akan mengunduh platform dan library yang diperlukan, misalnya:

- Espressif32 platform
- Arduino framework untuk ESP32-C3
- Library `ESP32Servo`

Proses pertama dapat memerlukan waktu beberapa menit dan koneksi internet. Jangan menutup VS Code selama proses inisialisasi berlangsung.

Folder `.pio/` akan dibuat untuk hasil build. Folder tersebut sudah masuk `.gitignore` dan tidak perlu di-commit.

### Langkah 4 — Build proyek

Ada dua cara.

**Cara A — toolbar bawah VS Code**

Klik ikon **Check** pada toolbar PlatformIO di bagian bawah VS Code untuk menjalankan build.

**Cara B — sidebar PlatformIO**

1. Buka ikon PlatformIO di sidebar kiri.
2. Pilih environment `esp32-c3-devkitm-1`.
3. Buka bagian **General**.
4. Klik **Build**.

Nama environment tetap `esp32-c3-devkitm-1` karena board fisik ESP32-C3 SuperMini memakai chip ESP32-C3 yang sama. Nama board PlatformIO tersebut bukan berarti harus memakai board DevKitM-1 secara fisik.

**Cara C — terminal terintegrasi VS Code**

Buka terminal terintegrasi VS Code, lalu jalankan:

```bash
~/.platformio/penv/bin/pio run
```

Di laptop pengembangan proyek ini, gunakan path PlatformIO tersebut jika perintah `pio` biasa dari `/usr/bin/pio` bermasalah.

Build berhasil ditandai tulisan:

```text
========================= [SUCCESS] =========================
```

---

## 4. Flash firmware ke ESP32

### Persiapan

1. Pastikan wiring sudah benar.
2. **Cabut adaptor 5V dari stopkontak.**
3. Lepaskan ESP32 dari sumber daya adaptor.
4. Colokkan kabel USB-C dari laptop ke ESP32-C3 SuperMini.
5. Pastikan memakai kabel USB data yang dapat mengirim data serial, bukan kabel charger saja.

Modul ESP32 tidak perlu dicabut dari breadboard untuk flashing, selama tidak ada tegangan adaptor 5V yang masuk bersamaan dengan USB.

### Upload dari VS Code

Pilih salah satu cara berikut.

**Toolbar VS Code:** klik ikon panah kanan (**Upload**) pada toolbar PlatformIO di bawah.

**Sidebar PlatformIO:**

1. Buka environment `esp32-c3-devkitm-1`.
2. Buka **General**.
3. Klik **Upload**.

**Terminal VS Code:**

```bash
~/.platformio/penv/bin/pio run --target upload
```

Proyek sudah dikonfigurasi untuk port Linux berikut pada `platformio.ini`:

```ini
upload_port = /dev/ttyACM0
monitor_port = /dev/ttyACM0
monitor_speed = 115200
```

Tunggu proses selesai:

```text
========================= [SUCCESS] =========================
```

### Melihat log serial

Di VS Code, klik ikon **Plug** pada toolbar PlatformIO untuk membuka serial monitor.

Atau dari terminal:

```bash
~/.platformio/penv/bin/pio run --target monitor
```

Keluar dari monitor dengan `Ctrl+C`.

Log awal yang diharapkan antara lain:

```text
[SERVO] Attach GPIO4: BERHASIL
[BOOT] Feeder siap
```

---

## 5. Menjalankan alat setelah flashing

1. Setelah upload selesai, cabut kabel USB dari ESP32.
2. Sambungkan kembali adaptor 5V 2A.
3. Pastikan semua GND tetap terhubung.
4. LED onboard dan hotspot Wi-Fi akan aktif.

### Membuka dashboard dari HP

1. Di HP, sambungkan Wi-Fi ke:

   ```text
   SSID:     esp32-ku
   Password: 123456711
   ```

2. Jika HP sebelumnya pernah tersambung dengan pengaturan lama, pilih **Forget/Lupakan jaringan**, lalu sambungkan ulang.
3. Buka browser dan akses:

   ```text
   http://192.168.4.1
   ```

### Kalibrasi jam RTC

Waktu RTC harus disinkronkan sekali, terutama setelah baterai RTC diganti atau modul baru dipasang.

1. Buka dashboard.
2. Tekan **Sinkronkan Jam HP ke RTC**.
3. Periksa jam dan tanggal di dashboard.
4. Tekan **Beri Pakan Sekarang** untuk menguji servo.
5. Tambahkan jadwal makan melalui kolom jam pada dashboard.

---

## 6. Konfigurasi penting

Konfigurasi utama berada di [`include/config.h`](include/config.h).

```cpp
constexpr char AP_SSID[] = "esp32-ku";
constexpr char AP_PASSWORD[] = "123456711";
constexpr uint8_t AP_CHANNEL = 6;

constexpr uint8_t SERVO_PIN = 4;
constexpr int SERVO_LEFT_ANGLE = 20;
constexpr int SERVO_RIGHT_ANGLE = 160;

constexpr uint8_t STATUS_LED_PIN = 8;
constexpr bool STATUS_LED_ACTIVE_LOW = true;
```

Ubah SSID/password hotspot dan pin bila diperlukan, lalu **build dan upload ulang**.

Konfigurasi build berada di [`platformio.ini`](platformio.ini). Jika port serial di komputer berubah, sesuaikan `upload_port` dan `monitor_port`.

---

## 7. Struktur proyek

```text
esp32-feeder/
├── include/
│   ├── config.h
│   ├── feed_scheduler.h
│   ├── rtc_clock.h
│   ├── servo_feeder.h
│   ├── status_led.h
│   └── web_page.h
├── src/
│   ├── feed_scheduler.cpp
│   ├── main.cpp
│   ├── rtc_clock.cpp
│   ├── servo_feeder.cpp
│   └── status_led.cpp
├── platformio.ini
└── README.md
```

Kode menggunakan pendekatan OOP:

- `RtcClock` — komunikasi dengan DS3231
- `ServoFeeder` — kontrol pergerakan servo
- `FeedScheduler` — jadwal pemberian pakan
- `StatusLed` — LED onboard
- `WebPage` — halaman dashboard embedded
- `FeederApp` di `src/main.cpp` — Wi-Fi, web server, dan integrasi modul

---

## 8. Troubleshooting

### Build gagal saat download package

- Pastikan terhubung ke internet.
- Pastikan ruang disk cukup.
- Tutup dan buka kembali VS Code, lalu jalankan build lagi.
- Di laptop proyek ini, kegagalan `/usr/bin/pio` dapat terjadi karena ketidakcocokan versi Click. Gunakan `~/.platformio/penv/bin/pio`.

### Port upload tidak ditemukan

1. Pastikan kabel USB mendukung data.
2. Cabut dan colok kembali kabel.
3. Periksa port yang tersedia:

   ```bash
   ls /dev/ttyACM* /dev/ttyUSB*
   ```

4. Pastikan user Linux memiliki izin port serial. Pada distribusi berbasis Debian/Ubuntu, user umumnya perlu berada di grup `dialout`; setelah mengubah grup, logout lalu login kembali.
5. Jika port berbeda dari `/dev/ttyACM0`, sesuaikan `upload_port` dan `monitor_port` di `platformio.ini`.

### Dashboard tidak bisa dibuka

- Pastikan HP terhubung ke SSID `esp32-ku`.
- Gunakan alamat `http://192.168.4.1`, bukan HTTPS.
- Lupakan jaringan lama lalu sambungkan ulang.
- Pastikan adaptor 5V menyala dan ESP32 tidak sedang ditenagai USB untuk mode penggunaan normal.

### Waktu RTC salah

- Tekan **Sinkronkan Jam HP ke RTC** di dashboard.
- Periksa DS3231 VCC masuk ke `3V3`, bukan `5V`.
- Periksa SDA ke GPIO6 dan SCL ke GPIO7.
- Pastikan GND DS3231 terhubung ke GND ESP32.
- Periksa baterai RTC bila tersedia.

### Servo tidak bergerak

1. Periksa signal servo masuk ke pin bertuliskan `4` / GPIO4.
2. Pastikan VCC servo mendapat sekitar 5V dari adaptor. Ukur juga antara VCC dan GND servo dengan multimeter.
3. Pastikan GND adaptor, ESP32, RTC, dan servo terhubung bersama.
4. Pastikan urutan kabel servo benar: merah = VCC, cokelat/hitam = GND, oranye/kuning = signal.
5. Buka serial monitor dan tekan **Beri Pakan Sekarang**. Log yang diharapkan:

   ```text
   [WEB] Tombol beri pakan ditekan!
   [SERVO] Feed dipanggil -> gerak ke 160 lalu 20
   ```

6. Pada web, status harus berubah menjadi `Beri Pakan` dan sudut servo bergerak dari `20°` ke `160°`.
7. Jika log dan sudut web berubah tetapi servo fisik tetap diam, curigai kabel daya/common ground, konektor servo, servo macet, atau servo rusak.

### ESP32 restart saat servo bergerak

- Pastikan USB dan adaptor 5V tidak menyala bersamaan.
- Pastikan servo mendapat daya langsung dari adaptor 5V, bukan pin `3V3`.
- Gunakan adaptor regulated 5V 2A asli, bukan adaptor 5V berarus kecil.
- Dekatkan sambungan daya servo dengan sumber 5V dan persingkat kabel.
- Jika gejala masih muncul, tambahkan kapasitor elektrolit opsional `470uF–1000uF / 10V` paralel dengan daya servo: kaki `+` ke +5V dan kaki `−` ke GND. Perhatikan polaritas kapasitor.

---

## 9. Perintah utama

Di terminal VS Code:

```bash
# Build saja
~/.platformio/penv/bin/pio run

# Build dan upload
~/.platformio/penv/bin/pio run --target upload

# Serial monitor
~/.platformio/penv/bin/pio run --target monitor
```

Pada instalasi PlatformIO normal, perintah `pio run`, `pio run --target upload`, dan `pio run --target monitor` juga dapat dipakai.
