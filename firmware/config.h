#ifndef CONFIG_H
#define CONFIG_H

// -------- Wi-Fi Station (STA) Settings --------
#define WIFI_SSID          "YOUR_WIFI_SSID"
#define WIFI_PASSWORD      "YOUR_WIFI_PASSWORD"

// -------- Fallback SoftAP Settings --------
#define AP_SSID            "ESP32-CAM-STREAM"
#define AP_PASSWORD        "12345678"

// -------- Camera & Flash Settings --------
#define FLASH_LED_PIN      4          // AI-Thinker onboard flash LED
#define FRAME_SIZE_DEFAULT FRAMESIZE_VGA
#define JPEG_QUALITY_VAL   12         // 0-63 (lower = higher quality, larger payload)
#define FB_COUNT_PSRAM     2
#define FB_COUNT_NO_PSRAM  1

#endif // CONFIG_H
