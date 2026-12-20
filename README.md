# ESP32-CAM live video streaming with OV2640

**AI-Thinker · OV2640 · MJPEG**

Stream MJPEG video or capture a JPEG photo from an AI-Thinker ESP32-CAM using a browser on your local Wi-Fi network.

[Project guide](https://aadhivlsi-cell.github.io/projects/esp32-cam.html) · [Source code](firmware/esp32_cam_stream.ino) · [Wiring guide](hardware/wiring_guide.txt)

**Before powering up**, replace the example hotspot password in your local `config.h`. Keep credentials out of commits. The stream has no login. Use an isolated trusted network and keep it off the public internet.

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

## Which URL should you open?

Open the IP address printed in Serial Monitor to see the controls. Append /capture for a single JPEG, or /stream for a continuous sequence of frames. The camera serves the video directly.

## Try your own version

Measure latency at two frame sizes and share your camera model and results. Fork the repository to experiment and open an issue with your findings. If this guide helped you build the project, a star helps others find it.
