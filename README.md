# BEKANT Smart Controller

**English** | [한국어](README.ko.md)

An ESP32 project working toward a smart controller for the IKEA BEKANT sit/stand desk. Adjust the height with buttons or a web page, and save two favorite heights.

> **This is currently a simulator.** It only changes a virtual height value. It does not yet communicate with a real desk or drive any motors.

## Features

- Height adjustment with buttons (65–125 cm)
- Two saved heights (M1, M2) that survive a power cycle
- OLED display showing the current height, saved heights, status and IP address
- Control from a browser on the same network at `http://bekant.local`
- JSON API

The current height is not saved. It starts at 72 cm after every restart.

## Hardware

You need an ESP32 DevKit, an SSD1306 OLED (128×64, I2C address `0x3C`) and four push buttons.

| Part | ESP32 pin |
|---|---|
| UP button | GPIO 32 |
| DOWN button | GPIO 33 |
| M1 button | GPIO 25 |
| M2 button | GPIO 26 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| OLED VCC | 3V3 |

Connect the other side of each button and the OLED GND to ESP32 GND. The buttons use internal pull-ups, so no external resistors are needed. See [diagram.json](diagram.json) for the full wiring.

## Getting started

You need [PlatformIO](https://platformio.org/).

1. Clone the repository.

   ```sh
   git clone https://github.com/Young9789/bekant-smart-controller.git
   cd bekant-smart-controller
   ```

2. Create the Wi-Fi settings file, then enter your Wi-Fi name and password in `include/secrets.h`. Git ignores this file.

   ```sh
   cp include/secrets.example.h include/secrets.h
   ```

3. Build and upload the firmware, then open the serial monitor.

   ```sh
   pio run -t upload
   pio device monitor
   ```

4. On a device connected to the same Wi-Fi, open <http://bekant.local> in a browser. If it does not load, use the IP address shown on the OLED or in the serial monitor. Some networks and devices do not support `.local` addresses (mDNS).

The web page is in Korean.

### Running in Wokwi

If you don't have a board, you can use the Wokwi extension for VS Code. Build with `pio run`, then start the simulator. Keys `1` to `4` press UP, DOWN, M1 and M2.

To connect to the virtual Wi-Fi, set the name in `secrets.h` to `Wokwi-GUEST` and the password to an empty string. This project does not configure the port forwarding needed to open the web page in your computer's browser.

## Using the buttons

| Action | Result |
|---|---|
| Hold UP / DOWN | Moves while held, stops on release |
| Press M1 / M2 briefly | Moves to the saved height |
| Hold M1 / M2 for at least 3 seconds, then release | Saves the current height |
| Press any button while moving to a saved height | Cancels the movement |

## API

| Method | Path | Description |
|---|---|---|
| GET | `/api/status` | Current state |
| GET | `/api/presets` | Saved heights |
| POST | `/api/up` | Move up 5 mm |
| POST | `/api/down` | Move down 5 mm |
| POST | `/api/stop` | Stop |
| POST | `/api/memory/1`, `/api/memory/2` | Move to a saved height |

All heights are in millimeters. POST requests need the `X-Desk: sim` header and must be addressed to `bekant.local` or the device's IP address.

```sh
curl http://bekant.local/api/status
curl -X POST -H "X-Desk: sim" http://bekant.local/api/up
```

- `403`: The header is missing, or the address is not `bekant.local` or the device's IP.
- `409`: A button on the device is being held. Stop requests still work.

Heights can only be saved with the buttons on the device.

## Security

The web page and API have no login. Anyone on the same network can control the device, so use it only on a network you trust and do not expose it to the internet.

## Code layout

| File | Contents |
|---|---|
| [src/main.cpp](src/main.cpp) | Buttons, height movement, saved heights, OLED display |
| [src/DeskWifi.h](src/DeskWifi.h) | Wi-Fi connection, mDNS, web server, API |
| [src/page.h](src/page.h) | Web page |
| [include/secrets.example.h](include/secrets.example.h) | Example Wi-Fi settings |

## License

This project is released under the [MIT License](LICENSE).
