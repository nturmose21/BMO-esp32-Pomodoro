# ESP32 BMO Pomodoro Companion

A small handheld BMO-inspired desktop companion built around an ESP32-C3 Super Mini, a 0.96 inch SSD1306 OLED display, two tactile buttons, a LiPo charging module, and a power switch.

The firmware plays a 128 x 64 animated BMO face on the OLED and overlays a simple Pomodoro timer. It is designed as a compact rechargeable desk gadget, fidget build, or beginner-friendly ESP32 enclosure project.

> <img width="1244" height="926" alt="BMO schematic" src="https://github.com/user-attachments/assets/d62a287d-cc77-4ceb-b6cf-f772a387cb05" />
>
> 
>
> <img width="1290" height="854" alt="IMG_0771" src="https://github.com/user-attachments/assets/752987aa-8ba0-41eb-a6c8-73f23f260ee8" />
>
> 

## Features

- ESP32-C3 Super Mini based firmware
- 0.96 inch 128 x 64 SSD1306 I2C OLED display
- 196-frame BMO face animation stored in flash memory
- Pomodoro overlay with work and break modes
- Adjustable work timer from 5 to 120 minutes
- 5 minute automatic break timer
- Two-button control scheme
- Rechargeable LiPo/Li-ion power through a TP4056 charging module
- Physical power switch
- Designed for a custom 3D printed BMO-style enclosure

## Hardware

### Main Components

| Part | Quantity | Notes |
| --- | ---: | --- |
| ESP32-C3 Super Mini | 1 | Main microcontroller |
| SSD1306 OLED, 0.96 inch, 128 x 64, I2C | 1 | Usually address `0x3C` |
| TP4056 LiPo/Li-ion charging module | 1 | Use a protected module if your battery does not include protection |
| 3.7 V LiPo/Li-ion battery | 1 | Capacity depends on enclosure size |
| Tactile push buttons | 2 | Momentary buttons |
| Slide or toggle power switch | 1 | For cutting battery power to the device |
| Hookup wire | As needed | Thin flexible silicone wire works well |
| 3D printed BMO enclosure | 1 set | Body, back cover, buttons, and face/display mount |

> Note: The charging board is commonly called `TP4056`. If your module is labelled differently, confirm its pinout before wiring.

## Pinout

The current firmware uses the following ESP32-C3 Super Mini pins:

| Function | ESP32-C3 GPIO | Module Pin |
| --- | ---: | --- |
| OLED SDA | GPIO 8 | `SDA` |
| OLED SCL | GPIO 9 | `SCL` |
| Button 1 | GPIO 3 | One side of tactile button |
| Button 2 | GPIO 4 | One side of tactile button |
| OLED VCC | 3V3 | `VCC` |
| OLED GND | GND | `GND` |

The buttons use the ESP32 internal pull-up resistors. Wire each button between its GPIO pin and GND.

### Button Wiring

| Button | One Side | Other Side |
| --- | --- | --- |
| Button 1 | GPIO 3 | GND |
| Button 2 | GPIO 4 | GND |

No external pull-up resistors are required because the sketch uses `INPUT_PULLUP`.

## Power Wiring

Typical battery-powered wiring:

| TP4056 Pin | Connects To |
| --- | --- |
| `B+` | Battery positive |
| `B-` | Battery negative |
| `OUT+` | Power switch input |
| `OUT-` | ESP32 GND |
| Power switch output | ESP32 `5V`/`VBUS` input, depending on your ESP32-C3 Super Mini board |

Important power notes:

- Check your exact ESP32-C3 Super Mini board before connecting power. Many boards accept 5 V on a `5V` or `VBUS` pin and regulate it to 3.3 V, but pin names vary.
- Do not connect a bare LiPo battery directly to a 3.3 V pin.
- Use a TP4056 module with battery protection, or use a protected battery cell.
- Verify polarity before plugging in the battery.
- The OLED should be powered from the ESP32 3.3 V rail unless your display module specifically requires otherwise.

## Controls

| Action | Button |
| --- | --- |
| Increase work timer by 5 minutes | Short press Button 1 while timer is stopped |
| Start timer | Hold Button 1 for about 1 second |
| Stop/reset timer | Hold Button 1 for about 1 second while timer is running |
| Decrease work timer by 5 minutes | Hold Button 2 for about 1 second while timer is stopped |
| Show/hide Pomodoro overlay | Short press Button 2 |

Timer behavior:

- Default work session: 30 minutes
- Maximum work session: 120 minutes
- Minimum work session: 5 minutes
- Break session: 5 minutes
- When a work session ends, the break timer starts automatically.
- When the break timer ends, the timer returns to the stopped/ready state.

## Firmware Overview

The firmware is split into two files:

| File | Purpose |
| --- | --- |
| `ESP32_BMO.ino` | Main Arduino sketch, display setup, animation loop, button handling, and Pomodoro timer |
| `bitmaps.h` | 196 BMO animation frames stored in program memory |

The OLED is updated at a target frame rate of 60 FPS:

```cpp
const uint32_t FRAME_TIME_US = 1000000UL / 60;
```

Each frame is drawn from `epd_bitmap_allArray`, then the Pomodoro overlay is drawn on top when enabled.

## Required Libraries

Install these libraries in the Arduino IDE Library Manager:

- Adafruit GFX Library
- Adafruit SSD1306
- Adafruit BusIO

The sketch also uses the built-in Arduino `Wire` library.

## Arduino IDE Setup

1. Install the Arduino IDE.
2. Install ESP32 board support:
   - Open `File > Preferences`.
   - Add the ESP32 boards URL to "Additional Boards Manager URLs":

     ```text
     https://espressif.github.io/arduino-esp32/package_esp32_index.json
     ```

   - Open `Tools > Board > Boards Manager`.
   - Search for `esp32` and install the Espressif ESP32 package.
3. Install the required Adafruit libraries from Library Manager.
4. Open `ESP32_BMO.ino`.
5. Select an ESP32-C3 board target. For many Super Mini boards, `ESP32C3 Dev Module` works.
6. Recommended board settings:

| Setting | Value |
| --- | --- |
| Board | `ESP32C3 Dev Module` or your ESP32-C3 Super Mini board |
| USB CDC On Boot | Enabled, if your board requires it for serial upload |
| Flash Size | Match your board |
| Partition Scheme | Default is usually fine |
| Upload Speed | 460800 or lower if uploads fail |

7. Connect the ESP32-C3 Super Mini over USB.
8. Upload the sketch.

If the upload fails, hold the board's `BOOT` button while starting upload, then release it when the IDE begins writing.

## File Structure

```text
ESP32_BMO/
├── ESP32_BMO.ino
├── bitmaps.h
├── README.md
├── docs/
│   ├── schematic.png
│   └── build-photo.jpg
└── 3d-models/
    ├── bmo-body.stl
    ├── bmo-back-cover.stl
    ├── bmo-buttons.stl
    └── bmo-faceplate.stl
```

The `docs/` and `3d-models/` folders are suggested locations. Add your schematic, build photos, STL files, STEP files, or Fusion/FreeCAD files there when they are ready.

## 3D Printed Enclosure

This project is intended to fit inside a small BMO-style enclosure.

Recommended model parts:

- Main body shell
- Back cover or battery access panel
- OLED faceplate/display bracket
- Two button caps
- Power switch opening
- USB-C charging/programming access
- Internal mounts for the ESP32-C3 Super Mini, TP4056 module, battery, and OLED

Suggested print settings:

| Setting | Recommendation |
| --- | --- |
| Layer height | 0.16 mm to 0.2 mm |
| Walls/perimeters | 3 |
| Infill | 15% to 25% |
| Supports | As required by your model |
| Material | PLA, PETG, or similar |

Before final assembly, test fit the OLED, buttons, switch, charging board, and ESP32. Small ESP32-C3 Super Mini boards vary slightly between manufacturers, so tolerances may need adjustment.

## Customization

### Change OLED Pins

Edit these lines in `ESP32_BMO.ino`:

```cpp
#define SDA_PIN 8
#define SCL_PIN 9
```

### Change Button Pins

Edit these lines:

```cpp
#define BTN1_PIN 3
#define BTN2_PIN 4
```

### Change Default Work Timer

Edit this value:

```cpp
uint32_t workMinutes = 30;
```

### Change Break Timer

Edit this value:

```cpp
const uint32_t breakMinutes = 5;
```

### Change OLED Address

Most SSD1306 I2C displays use `0x3C`, but some use `0x3D`.

```cpp
#define OLED_ADDR 0x3C
```

## Troubleshooting

### OLED stays blank

- Check that the display is an SSD1306 I2C 128 x 64 module.
- Confirm SDA is connected to GPIO 8.
- Confirm SCL is connected to GPIO 9.
- Confirm the OLED address is `0x3C` or change it to `0x3D`.
- Check power and ground.

### Buttons do not respond

- Confirm each button connects the GPIO pin to GND when pressed.
- Confirm Button 1 is on GPIO 3 and Button 2 is on GPIO 4.
- Do not wire the buttons to 3.3 V when using this firmware.

### Upload fails

- Select an ESP32-C3 board profile.
- Try a lower upload speed.
- Use a data-capable USB cable.
- Hold `BOOT` during upload if your board requires manual bootloader mode.

### Timer text is hard to read

The firmware draws black Pomodoro text over the white BMO bitmap frames. If you change the animation artwork, you may need to change the overlay color or add a small background area behind the timer.

## Safety

This project uses a rechargeable lithium battery. Be careful when wiring and charging.

- Never short the battery terminals.
- Do not charge damaged or swollen cells.
- Confirm battery polarity before powering the circuit.
- Use a protected cell or a TP4056 module with protection circuitry.
- Do not leave early prototypes charging unattended.

## Future Ideas

- Add battery voltage monitoring
- Add low-battery icon or warning screen
- Add buzzer or vibration motor for timer completion
- Add sleep mode for longer battery life
- Add more BMO expressions
- Add a menu for changing work and break durations
- Add USB-C charging access in the enclosure

## Credits

Built as a DIY BMO-inspired ESP32 companion project using:

- ESP32-C3 Super Mini
- Adafruit GFX
- Adafruit SSD1306
- SSD1306 OLED display
- TP4056 charging module

This is a fan-made educational electronics project and is not affiliated with Cartoon Network, Adventure Time, or the creators of BMO.

## License

Add your preferred license here.

Suggested options:

- MIT License for the firmware
- Creative Commons license for the 3D models
- Personal/non-commercial license if you want to restrict reuse of the enclosure files

