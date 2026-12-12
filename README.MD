# ESPHome Vento Eco Driver

ESPHome firmware for controlling a Blauberg Vento Eco recuperator with an ESP8266 chip. The project exposes power, fan mode, fan speed, recirculation timing, and diagnostic status to Home Assistant, and also provides physical controls and an SSD1306 OLED display.

> **Beta hardware status:** fan pulse-based failure detection was added in v1.1.0 and has not yet been fully tested on real hardware.

## Features

- ESP8266 firmware
- ESPHome API and OTA integration
- Home Assistant controls:
  - On/off switch
  - Fan speed from 1 to 5
  - Inflow, outflow, and recirculation modes
  - Recirculation period and break duration
  - Configurable PWM duty boundaries
- Physical mode and speed buttons
- PWM fan-direction control
- Motor pulse monitoring and automatic shutdown on detected fan failure
- 128x64 I2C SSD1306 status display
- Wi-Fi signal indicator and RSSI diagnostic
- Persistent configuration for power, mode, speed, and timing values

## Repository layout

| Path | Description |
| --- | --- |
| `source/main.yaml` | Main ESPHome configuration, hardware pins, display, and firmware metadata |
| `source/scripts.yaml` | Home Assistant entities and fan-control scripts |
| `source/resources.yaml` | Display fonts |
| `packages/*.yaml` | Shared Wi-Fi, API, logging, I2C, OTA, and sensor packages |
| `packages/wifi_strength_sensor.h` | OLED Wi-Fi signal icon renderer |
| `fonts/` | Font files used by the OLED display |
| `icons/` | Wi-Fi status icons |
| `_project.code-workspace` | VS Code workspace and ESPHome task buttons |

## Hardware

The firmware targets `esp8266` with the `nodemcuv2` board or compatible.

| Function | GPIO |
| --- | --- |
| Mode button | GPIO13 |
| Speed button | GPIO12 |
| PWM output | GPIO16 |
| Fan pulse feedback | GPIO14 |
| OLED I2C SDA | GPIO4 |
| OLED I2C SCL | GPIO5 |
| OLED I2C address | `0x3C` |

The pulse meter on fan feedback pin is configured for 3000-18000 pulses per minute. A reading outside this range is treated as a fan failure.

## Controls

### Physical buttons

- A short press of the mode button cycles: inflow -> outflow -> recirculation -> inflow.
- Holding the mode button for at least 2 seconds toggles power.
- A press of the speed button changes fan speed from 1 through 5, then wraps to 1.

The physical controls are ignored while the recuperator is powered off.

### Home Assistant

The ESPHome native API exposes:

- `Recuperator` switch
- `Fan mode` select
- `Fan speed` number
- `Recirculation cycle period` number
- `Recirculation break between cycles` number
- `Speed 1 duty cycle` number
- `Speed 5 duty cycle` number
- `Wi-Fi Signal dB` sensor
- `Fan failure` diagnostic sensor

## Recirculation behavior

At the configured fan speed, the firmware interpolates an inflow PWM duty cycle between the Speed 1 and Speed 5 duty settings. Outflow uses the complementary duty cycle (`1 - inflow duty`).

Recirculation alternates between:

1. Inflow for the configured cycle period.
2. Break-off for the configured break duration.
3. Outflow for the configured cycle period.
4. Break-off for the configured break duration.

Turning power off stops the recirculation timer and sets PWM to zero.

## Setup

1. Install ESPHome and a compatible USB serial driver.
2. Open `_project.code-workspace` in VS Code.
3. Create `source/secrets.yaml` and add:

   ```yaml
   wifi_ssid: "YOUR_WIFI_SSID"
   wifi_password: "YOUR_WIFI_PASSWORD"
   ip_address: "IP_OF_YOUR_TARGET_DEVICE"
   ip_gateway: "IP_OF_GATEWAY_IN_YOUR_LAN"
   ip_subnet: "SUBNET_MASK_OF_YOUR_LAN"
   ```

4. Validate and compile:

   ```bash
   esphome config source/main.yaml
   esphome compile source/main.yaml
   ```

5. Upload through USB or OTA:

   ```bash
   esphome run source/main.yaml
   ```

The repository also provides VS Code tasks for validate, compile, upload/run, clean, and logs.