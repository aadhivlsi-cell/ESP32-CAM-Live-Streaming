# ESP32-CAM Wireless Live Streaming System

A complete project build package for an **ESP32-CAM (AI-Thinker + OV2640)** wireless MJPEG live video streaming server. It supports both **STA mode** (connecting to a 2.4 GHz Wi-Fi router) and **AP fallback mode**, provides a browser-based live stream viewer (`/stream`), still-frame snapshot capture (`/capture`), optional flash LED control (`/flash?state=on|off`), and an external dashboard viewer.

## Directory Structure
```
esp32_cam_live_streaming/
├── README.md
├── firmware/
│   ├── esp32_cam_stream.ino
│   └── config.h
├── dashboard/
│   └── index.html
└── hardware/
    ├── bill_of_materials.csv
    └── wiring_guide.txt
```

## Key Features
- **MJPEG Live Streaming (`/stream`)**: Uses `multipart/x-mixed-replace` HTTP streaming for real-time browser viewing.
- **Snapshot Endpoint (`/capture`)**: Returns a single JPEG frame for inspection or integration.
- **Flash LED Control (`/flash`)**: Toggles the onboard GPIO 4 flash lamp safely (note: GPIO 4 is shared with SD data line 1).
- **PSRAM-Aware Buffering**: Automatically selects frame size and JPEG quality based on whether PSRAM is detected.
- **Wi-Fi Fallback**: Starts a local SoftAP hotspot if station Wi-Fi connection times out.

## Quick Start
1. Wire the ESP32-CAM using `hardware/wiring_guide.txt` (or snap onto an ESP32-CAM-MB programmer).
2. Open `firmware/esp32_cam_stream.ino` in Arduino IDE with the **Espressif ESP32** board package installed.
3. Update Wi-Fi SSID/password and optional AP fallback credentials in `firmware/config.h`.
4. Select **AI Thinker ESP32-CAM**, enable **PSRAM** if required by your core version, and upload (with `IO0` grounded during flashing if using an FTDI adapter).
5. Open Serial Monitor at `115200` baud, disconnect `IO0` from GND, press Reset, and open the printed IP address in your browser.
