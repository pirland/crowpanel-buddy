# crowpanel-buddy

A port of [claude-desktop-buddy](https://github.com/anthropics/claude-desktop-buddy) for the **CrowPanel Elecrow 1.28" Rotary Knob Display** (ESP32-S3R8, 240×240 round GC9A01 display).

Connects to Claude desktop over Bluetooth LE and shows live session status, transcript snippets, and permission prompts. Approve or deny tool-use requests directly from the knob.

## Hardware

| Component | Details |
|-----------|---------|
| MCU | ESP32-S3R8 @ 240MHz, 8MB PSRAM, 16MB Flash |
| Display | 1.28" IPS round LCD, 240×240, GC9A01 controller |
| Input | Rotary encoder (CLK=45, DT=42, SW=41) |
| LEDs | 5× RGB NeoPixel (GPIO 48) |
| Touch | CST816D capacitive (not used in this firmware) |

## Building & Flashing

Requires [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html).

```sh
cd crowpanel-buddy
pio run -t upload --upload-port COM6   # replace COM6 with your port
```

First build downloads all libraries automatically (~2 min). Subsequent builds are fast.

To open a serial monitor:
```sh
pio device monitor --port COM6
```

## Controls

| Input | Action |
|-------|--------|
| Rotate CW | Next screen / next menu item |
| Rotate CCW | Previous screen / previous menu item |
| Short push | Confirm selection / scroll transcript up |
| Hold push (0.6s) | Open / close menu |
| **When a prompt arrives:** | |
| Rotate CW or short push | Approve |
| Rotate CCW | Deny |

## Connecting to Claude Desktop

1. Open Claude desktop → **Developer** → **Hardware Buddy**
2. The device advertises as `Claude-XXXX` (last two bytes of its BT MAC)
3. Click Connect — a 6-digit passkey appears on the device display
4. Enter the passkey on the desktop to complete pairing

The connection is BLE-encrypted (LE Secure Connections, passkey entry). Pairing is remembered after the first time.

## Screens

Rotate CW/CCW to cycle between three screens:

- **Normal** — animated pet + live transcript / approval prompt at the bottom
- **Pet** — stats (mood, fed, energy, level, approvals/denials/tokens)
- **Info** — six pages: About, Controls, Claude status, Device, Bluetooth, Credits

## ASCII Pets

18 built-in species (cat, dog, owl, capybara, axolotl, …). Cycle through them via **Menu → Settings → ascii pet**.

## GIF Character Packs

Once paired, drag a character pack folder onto the Hardware Buddy window in Claude desktop. The pack transfers over BLE and is stored in LittleFS (~12.9MB available). After install the device switches to GIF mode automatically.

Character pack format is identical to the upstream project — see the original repo's `tools/prep_character.py` for resizing source GIFs to the required 96px-wide, 64-color format.

## Menu

Hold the push button for 0.6s to open the menu:

| Item | Action |
|------|--------|
| settings | Brightness, BLE, LED, transcript HUD, ascii pet, reset |
| restart | Soft-reset the device |
| help | Controls reference |
| about | Project info |
| demo | Toggle fake scenario cycling |
| close | Dismiss menu |

## LED States

| State | NeoPixels |
|-------|-----------|
| Attention (prompt waiting) | Pulsing orange |
| Celebrate (session completed) | Solid green |
| All other states | Off |

The LED can be disabled in **Settings → led**.

## Differences from the M5StickC Plus Original

| Feature | Original | This port |
|---------|----------|-----------|
| Display | 135×240 portrait | 240×240 round |
| Input | 3 buttons | Rotary encoder + push |
| LED | 1× red | 5× RGB NeoPixel |
| IMU | MPU6050 (shake/face-down) | None — nap and shake features removed |
| RTC | Hardware RTC (clock face) | None — clock face removed |
| Speaker | Piezo beeper | None |
| PSRAM | None | 8MB OPI PSRAM |
| Flash | 4MB | 16MB |

## Project Structure

```
crowpanel-buddy/
├── platformio.ini              # Build config (ESP32-S3, LovyanGFX, etc.)
├── partitions_crowpanel.csv    # 3MB app + 12.9MB LittleFS
└── src/
    ├── main.cpp                # State machine, UI, input handling
    ├── lgfx_setup.h            # LovyanGFX display config (GC9A01)
    ├── input.h                 # Rotary encoder driver
    ├── leds.h                  # NeoPixel helper
    ├── ble_bridge.cpp/h        # Nordic UART Service BLE transport
    ├── character.cpp/h         # GIF character renderer (LittleFS + AnimatedGIF)
    ├── buddy.cpp/h             # ASCII pet renderer
    ├── buddy_common.h          # Shared geometry/color constants
    ├── buddies/                # 18 species animation files
    ├── data.h                  # JSON parser, BLE/USB data polling
    ├── xfer.h                  # GIF character pack transfer protocol
    └── stats.h                 # NVS-backed persistent stats + settings
```

## Credits

Original firmware by **Felix Rieseberg** — [github.com/anthropics/claude-desktop-buddy](https://github.com/anthropics/claude-desktop-buddy)

CrowPanel port by pirland.
