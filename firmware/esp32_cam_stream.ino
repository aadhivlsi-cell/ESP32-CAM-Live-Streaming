/*
 * ESP32-CAM Wireless Live Streaming System
 * Target Board: AI-Thinker ESP32-CAM (OV2640)
 * Endpoints:
 *   GET /                 -> Built-in web viewer
 *   GET /stream           -> Continuous MJPEG stream
 *   GET /capture          -> Single JPEG snapshot
 *   GET /flash?state=on|off -> Toggle onboard flash LED
 */

#include "esp_camera.h"
#include <WiFi.h>
#include <WebServer.h>
#include "config.h"

// AI-Thinker ESP32-CAM pin definitions
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

WebServer server(80);
bool flashOn = false;

static const char* STREAM_BOUNDARY = "123456789000000000000987654321";

bool initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  if (psramFound()) {
    config.frame_size   = FRAME_SIZE_DEFAULT;
    config.jpeg_quality = JPEG_QUALITY_VAL;
    config.fb_count     = FB_COUNT_PSRAM;
    config.grab_mode    = CAMERA_GRAB_LATEST;
  } else {
    config.frame_size   = FRAMESIZE_QVGA;
    config.jpeg_quality = 16;
    config.fb_count     = FB_COUNT_NO_PSRAM;
    config.grab_mode    = CAMERA_GRAB_WHEN_EMPTY;
  }

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return false;
  }
  return true;
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>ESP32-CAM Live Stream</title>
  <style>
    body { font-family: system-ui, sans-serif; background: #0f172a; color: #f8fafc; text-align: center; padding: 20px; }
    img { max-width: 100%; width: 640px; border-radius: 10px; border: 2px solid #334155; }
    button { margin: 10px 6px; padding: 10px 16px; border: none; border-radius: 6px; font-weight: 700; cursor: pointer; background: #38bdf8; color: #0f172a; }
  </style>
</head>
<body>
  <h2>ESP32-CAM Wireless Live Stream</h2>
  <img id="stream" src="/stream" alt="Live Stream">
  <div>
    <button onclick="fetch('/flash?state=on')">Flash ON</button>
    <button onclick="fetch('/flash?state=off')">Flash OFF</button>
    <a href="/capture" target="_blank"><button>Snapshot</button></a>
  </div>
</body>
</html>
)rawliteral";
  server.send(200, "text/html", html);
}

void handleCapture() {
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    server.send(500, "text/plain", "Camera capture failed");
    return;
  }
  server.sendHeader("Content-Type", "image/jpeg");
  server.sendHeader("Content-Disposition", "inline; filename=capture.jpg");
  server.send_P(200, "image/jpeg", (const char*)fb->buf, fb->len);
  esp_camera_fb_return(fb);
}

void handleStream() {
  WiFiClient client = server.client();
  String header = "HTTP/1.1 200 OK\r\n";
  header += "Content-Type: multipart/x-mixed-replace; boundary=";
  header += STREAM_BOUNDARY;
  header += "\r\nAccess-Control-Allow-Origin: *\r\n\r\n";
  client.print(header);

  while (client.connected()) {
    camera_fb_t* fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Frame grab failed");
      delay(50);
      continue;
    }
    client.printf("--%s\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n",
                  STREAM_BOUNDARY, fb->len);
    client.write(fb->buf, fb->len);
    client.print("\r\n");
    esp_camera_fb_return(fb);
    delay(20);
  }
}

void handleFlash() {
  if (server.hasArg("state")) {
    String state = server.arg("state");
    flashOn = (state == "on" || state == "1");
    digitalWrite(FLASH_LED_PIN, flashOn ? HIGH : LOW);
  }
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", flashOn ? "{"flash":true}" : "{"flash":false}");
}

void setup() {
  Serial.begin(115200);
  pinMode(FLASH_LED_PIN, OUTPUT);
  digitalWrite(FLASH_LED_PIN, LOW);

  if (!initCamera()) {
    delay(3000);
    ESP.restart();
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 24) {
    delay(500);
    Serial.print(".");
    tries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nSTA IP: http://" + WiFi.localIP().toString());
  } else {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    Serial.println("\nFallback AP IP: http://" + WiFi.softAPIP().toString());
  }

  server.on("/", handleRoot);
  server.on("/capture", handleCapture);
  server.on("/stream", handleStream);
  server.on("/flash", handleFlash);
  server.begin();
  Serial.println("HTTP Camera Server started.");
}

void loop() {
  server.handleClient();
}
