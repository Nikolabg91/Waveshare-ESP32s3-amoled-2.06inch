# ESP32-S3 AMOLED 2.06" Smartwatch

Custom smartwatch firmware for the **Waveshare ESP32-S3-Touch-AMOLED-2.06** board, built with the Arduino IDE and LVGL 9.

<p align="center">
  <img src="docs/images/app-icons.png" alt="App launcher icons" width="520">
</p>

<!--
  PHOTOS: put your own pictures in docs/images/ and uncomment, e.g.
  <p align="center"><img src="docs/images/watch-clock.jpg" width="260"> <img src="docs/images/watch-apps.jpg" width="260"></p>
-->

## Special thanks

Big thanks to **JWP van Renen ([@Melaja](https://github.com/Melaja))** and the
[ESP32-S3-Smartwatch](https://github.com/Melaja/ESP32-S3-Smartwatch) project.

- The **base of this firmware** comes from that project: the display, touch, PMU and LVGL setup, and the original UI the watch started from.
- The **hardware specifications** and pin configuration used here are also taken from it.
- The SquareLine Studio export in `extras/squareline-ui/` is part of that original base.

This repository builds on that work with new screens, the Bluetooth remote, FIGHT mode, the rendering and power-saving changes. Please check out and star the original project.

---

## Features

- **Clock**: big centered HH/MM digits (New Rocker font) with day and date. The battery level is shown as a colored frame around the whole screen. Time is synced over WiFi/NTP and kept by the onboard PCF85063 RTC.
- **Bluetooth remote**: the watch pairs as a BLE keyboard.
  - *Music*: play/pause, previous/next track, volume
  - *Remote*: arrow keys, OK, Back, Home, Esc (for Android TV boxes and phones)
- **Apps launcher** (iOS-style, animated):
  - *Flashlight*: full-white screen
  - *Dice*: tap to roll
  - *Repo*: QR code that opens this repository
  - *Schedule*: weekly class timetable with morning/afternoon shift and current-period highlight
- **FIGHT mode** (swipe up from the clock): the IMU detects arm swings and the speaker plays a synthesized "whoosh" (ES8311 codec + NS4150B amp)
- **Power saving**: the screen dims after 15 s and the watch goes into deep sleep after 30 s. WiFi runs only during NTP sync, the BLE intervals are tuned for low power, and LVGL renders partially with flushing on a second core for smooth ~60 fps transitions.

### Controls

| Input | Action |
|---|---|
| **BOOT** button (GPIO0) | Lock (deep sleep) / wake |
| **PWR** button | Back |
| Swipe left (on clock) | Bluetooth screen (swipe right to return) |
| Swipe right (on clock) | Apps screen (swipe left to return) |
| Swipe up (on clock) | FIGHT mode |
| Swipe left / right (Schedule) | Previous / next day |

---

## Hardware

| Part | Details |
|---|---|
| Board | [Waveshare ESP32-S3-Touch-AMOLED-2.06](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-2.06) |
| MCU | ESP32-S3R8 (8 MB OPI PSRAM) + 32 MB flash |
| Display | 2.06" AMOLED, 410 × 502, CO5300 driver (QSPI) |
| Touch | FT3168 (I²C) |
| PMU | AXP2101 |
| RTC | PCF85063 |
| IMU | QMI8658 |
| Audio | ES8311 codec + NS4150B amplifier |
| Battery | optional Li-Po, MX1.25 connector |

All pin assignments are in [`firmware/AmoledWatch/pin_config.h`](firmware/AmoledWatch/pin_config.h).

---

## Repository structure

```
.
├── README.md
├── .gitignore                     # keeps wifi_config.h and build files out of git
├── firmware/
│   └── AmoledWatch/               # ← open this folder in Arduino IDE
│       ├── AmoledWatch.ino        # main sketch (all screens and logic)
│       ├── pin_config.h           # board pin definitions
│       ├── wifi_config.example.h  # WiFi/NTP template (committed)
│       └── wifi_config.h          # your real credentials (NOT committed, you create it)
├── config/
│   └── lv_conf.h                  # LVGL configuration → copy into your Arduino libraries folder
├── docs/
│   └── images/                    # README images
└── extras/
    └── squareline-ui/             # old SquareLine Studio export, not used by the sketch
```

> The Arduino IDE requires the `.ino` file to be inside a folder with the same name, so keep `AmoledWatch.ino` inside `AmoledWatch/`.

---

## Setup (Arduino IDE)

### 1. Install the Arduino IDE and the ESP32 core

1. Install [Arduino IDE 2.x](https://www.arduino.cc/en/software).
2. Open **File → Preferences**. Under *Additional boards manager URLs*, add:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. Go to **Tools → Board → Boards Manager**, search for **esp32** and install **esp32 by Espressif Systems**, **v3.2.0 or newer**.

### 2. Install the libraries

| Library | Used for | Where to get it |
|---|---|---|
| **lvgl** (v9.3.x) | UI framework | Library Manager → search `lvgl` |
| **GFX Library for Arduino** (v1.6.0 or newer) | CO5300 AMOLED driver | Library Manager → search `GFX Library for Arduino` |
| **XPowersLib** | AXP2101 power management (battery, charging) | Library Manager → search `XPowersLib` |
| **NimBLE-Arduino** | Bluetooth LE stack | Library Manager → search `NimBLE-Arduino` |
| **ESP32 BLE Keyboard** | BLE HID keyboard (music and remote control) | **Not in Library Manager.** Download the ZIP from [T-vK/ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard), then **Sketch → Include Library → Add .ZIP Library**. See the NimBLE note below. |
| **Arduino_DriveBus** | FT3168 touch driver (I²C) | **Not in Library Manager.** It ships with the Waveshare example package: download it from the [Waveshare Arduino guide](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-2.06/Development-Environment-Setup-Arduino), then copy `examples/arduino/libraries/Arduino_DriveBus` into your Arduino `libraries` folder. |

Included with the ESP32 core (nothing to install): `WiFi`, `Wire`, `Preferences`, `ESP_I2S`, FreeRTOS, `esp_sleep`, `esp_sntp`.

> **NimBLE note:** the sketch uses the NimBLE stack. With T-vK's library, open `BleKeyboard.h` in your libraries folder and uncomment or add `#define USE_NIMBLE` at the top. If you have **NimBLE-Arduino 2.x** and the keyboard library doesn't compile, use a NimBLE-2.x compatible fork such as [ESP32-NIMBLE-Keyboard](https://github.com/Berg0162/ESP32-NIMBLE-Keyboard).

**Arduino libraries folder location:**
- Windows: `Documents\Arduino\libraries\`
- macOS: `~/Documents/Arduino/libraries/`
- Linux: `~/Arduino/libraries/`

### 3. Install the LVGL configuration

Copy [`config/lv_conf.h`](config/lv_conf.h) into the **libraries folder itself**, next to the `lvgl` folder (not inside it):

```
Arduino/libraries/
├── lvgl/
├── lv_conf.h          ← here
├── GFX_Library_for_Arduino/
├── Arduino_DriveBus/
└── ...
```

This config enables 16-bit color and the Montserrat font sizes the UI uses.

### 4. Add your WiFi credentials

WiFi is used only to sync the clock (NTP). Your credentials stay on your computer and are never committed:

1. In `firmware/AmoledWatch/`, copy `wifi_config.example.h` to **`wifi_config.h`**.
2. Edit `wifi_config.h`:
   ```cpp
   const char *WIFI_SSID     = "YourNetworkName";
   const char *WIFI_PASSWORD = "YourPassword";
   const char *NTP_SERVER    = "pool.ntp.org";
   const char *TZ_INFO       = "CET-1CEST,M3.5.0,M10.5.0/3";   // your time zone
   ```

If `wifi_config.h` is missing, the build stops with a clear error telling you to create it.

### 5. Board settings

Open `firmware/AmoledWatch/AmoledWatch.ino`, then set these in the **Tools** menu:

| Setting | Value |
|---|---|
| Board | ESP32S3 Dev Module |
| USB CDC On Boot | **Enabled** (critical!) |
| USB DFU On Boot | Disabled |
| Flash Mode | QIO 80MHz |
| Flash Size | 16MB (128Mb) |
| Partition Scheme | app3M_fat9M_16MB |
| PSRAM | **OPI PSRAM** |
| CPU Frequency | 240MHz (WiFi) |
| Upload Speed | 921600 |
| USB Mode | Hardware CDC and JTAG |

### 6. Upload

1. Connect the watch over USB-C and select its port under **Tools → Port**.
2. Click **Upload**.
3. If the port doesn't show up or the upload fails, hold **BOOT**, plug in the cable (or press reset), release BOOT, and upload again.

Open the Serial Monitor at **115200 baud** to see log messages.

---

## Updating WiFi credentials

The credentials are compiled into the firmware. To change networks:

1. Edit `firmware/AmoledWatch/wifi_config.h` (SSID, password, and time zone if needed).
2. Upload the sketch again.

Notes:
- **Never commit `wifi_config.h`.** It is already listed in `.gitignore`. Only `wifi_config.example.h` (with placeholders) belongs in the repository.
- If credentials were ever pushed to GitHub by mistake, deleting the file doesn't remove them from the git history. Change your WiFi password.
- Time zone strings use the POSIX format. You can look yours up in [this list](https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv).

---

## Customization

All user settings are near the top of `AmoledWatch.ino` or in clearly marked sections:

| What | Where |
|---|---|
| Bluetooth name shown on your phone | `#define BLE_NAME "AMOLED Watch"` |
| Dim / sleep timeouts | `DIM_TIMEOUT`, `SLEEP_TIMEOUT`, `QR_AWAKE_MS` |
| Display bus speed (lower to `40000000` if you see glitches) | `LCD_QSPI_HZ` |
| Class timetable (example data) | `SCHED_TIME`, `SCHED_MIN`, `SCHED_SUBJ` in the *EKRAN RASPORED* section |
| QR code target | `QR_ROWS` in the *EKRAN REPO QR* section (instructions in the comment) |
| FIGHT mode sensitivity and volume | `FIGHT_*` constants |

The on-screen UI text is in Serbian. Every label is a plain string in the sketch, so it's easy to translate.

### Changing the QR code

The QR screen links to this repository:

<p align="center"><img src="docs/images/repo-qr.png" alt="QR code to this repository" width="180"></p>

To point it elsewhere, generate a 33×33 matrix (QR version 4, error level M, URLs up to 62 characters) and replace `QR_ROWS`:

```python
# pip install segno
import segno
q = segno.make("https://your-link-here", error="m", version=4, boost_error=False)
for row in q.matrix:
    v = sum(1 << j for j, b in enumerate(row) if b)
    print(f"    0x{v:09X}ULL,")
```

---

## Credits

- [ESP32-S3-Smartwatch](https://github.com/Melaja/ESP32-S3-Smartwatch) by JWP van Renen (@Melaja): original base firmware and hardware specs
- [LVGL](https://lvgl.io/): graphics library
- [GFX Library for Arduino](https://github.com/moononournation/Arduino_GFX): display driver
- [XPowersLib](https://github.com/lewisxhe/XPowersLib): PMU driver
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) and [ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard): Bluetooth
- Waveshare: board, pin definitions and the Arduino_DriveBus library
- *New Rocker* font by Impallari Type, SIL Open Font License 1.1 (embedded as bitmaps)
