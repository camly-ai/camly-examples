// ESP32-CAM (AI-Thinker) + Camly: one picture every five minutes, checked by a saved agent.
// Arduino IDE, board "AI Thinker ESP32-CAM", library ArduinoJson 7.
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "esp_camera.h"

const char* WIFI_SSID = "your-network";
const char* WIFI_PASS = "your-password";
const char* API_HOST  = "api.camly.ai";
const char* API_KEY   = "cmly_sk_test_...";   // a Run only key; a test key while you build
const char* AGENT_ID  = "agt_...";            // the saved agent this camera runs
const char* DEVICE_ID = "doormat";            // names this camera in the Idempotency-Key
// GTS Root R1 (Google Trust Services), the root of api.camly.ai, valid until 2036-06-22.
const char* ROOT_CA   = R"(-----BEGIN CERTIFICATE-----
MIIFVzCCAz+gAwIBAgINAgPlk28xsBNJiGuiFzANBgkqhkiG9w0BAQwFADBHMQsw
CQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2VzIExMQzEU
MBIGA1UEAxMLR1RTIFJvb3QgUjEwHhcNMTYwNjIyMDAwMDAwWhcNMzYwNjIyMDAw
MDAwWjBHMQswCQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZp
Y2VzIExMQzEUMBIGA1UEAxMLR1RTIFJvb3QgUjEwggIiMA0GCSqGSIb3DQEBAQUA
A4ICDwAwggIKAoICAQC2EQKLHuOhd5s73L+UPreVp0A8of2C+X0yBoJx9vaMf/vo
27xqLpeXo4xL+Sv2sfnOhB2x+cWX3u+58qPpvBKJXqeqUqv4IyfLpLGcY9vXmX7w
Cl7raKb0xlpHDU0QM+NOsROjyBhsS+z8CZDfnWQpJSMHobTSPS5g4M/SCYe7zUjw
TcLCeoiKu7rPWRnWr4+wB7CeMfGCwcDfLqZtbBkOtdh+JhpFAz2weaSUKK0Pfybl
qAj+lug8aJRT7oM6iCsVlgmy4HqMLnXWnOunVmSPlk9orj2XwoSPwLxAwAtcvfaH
szVsrBhQf4TgTM2S0yDpM7xSma8ytSmzJSq0SPly4cpk9+aCEI3oncKKiPo4Zor8
Y/kB+Xj9e1x3+naH+uzfsQ55lVe0vSbv1gHR6xYKu44LtcXFilWr06zqkUspzBmk
MiVOKvFlRNACzqrOSbTqn3yDsEB750Orp2yjj32JgfpMpf/VjsPOS+C12LOORc92
wO1AK/1TD7Cn1TsNsYqiA94xrcx36m97PtbfkSIS5r762DL8EGMUUXLeXdYWk70p
aDPvOmbsB4om3xPXV2V4J95eSRQAogB/mqghtqmxlbCluQ0WEdrHbEg8QOB+DVrN
VjzRlwW5y0vtOUucxD/SVRNuJLDWcfr0wbrM7Rv1/oFB2ACYPTrIrnqYNxgFlQID
AQABo0IwQDAOBgNVHQ8BAf8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAdBgNVHQ4E
FgQU5K8rJnEaK0gnhS9SZizv8IkTcT4wDQYJKoZIhvcNAQEMBQADggIBAJ+qQibb
C5u+/x6Wki4+omVKapi6Ist9wTrYggoGxval3sBOh2Z5ofmmWJyq+bXmYOfg6LEe
QkEzCzc9zolwFcq1JKjPa7XSQCGYzyI0zzvFIoTgxQ6KfF2I5DUkzps+GlQebtuy
h6f88/qBVRRiClmpIgUxPoLW7ttXNLwzldMXG+gnoot7TiYaelpkttGsN/H9oPM4
7HLwEXWdyzRSjeZ2axfG34arJ45JK3VmgRAhpuo+9K4l/3wV3s6MJT/KYnAK9y8J
ZgfIPxz88NtFMN9iiMG1D53Dn0reWVlHxYciNuaCp+0KueIHoI17eko8cdLiA6Ef
MgfdG+RCzgwARWGAtQsgWSl4vflVy2PFPEz0tv/bal8xa5meLMFrUKTX5hgUvYU/
Z6tGn6D/Qqc6f1zLXbBwHSs09dR2CQzreExZBfMzQsNhFRAbd03OIozUhfJFfbdT
6u9AWpQKXCBfTkBdYiJ23//OYb2MI3jSNwLgjt7RETeJ9r/tSQdirpLsQBqvFAnZ
0E6yove+7u7Y/9waLd64NnHi/Hm3lCXRSHNboTXns5lndcEZOitHTtNCjv0xyBZm
2tIMPNuzjsmhDYAPexZ3FL//2wmUspO8IFgV6dtxQ/PeEMMA3KgqlbbC1j+Qa3bb
bP6MvPJwNQzcmRk13NfIRmPVNnGuV/u3gm3c
-----END CERTIFICATE-----)";
const unsigned long EVERY_MS = 300UL * 1000;
const int LED_PIN = 4;                        // the board's white LED: lit while flagged

bool startCamera() {
  camera_config_t c = {};
  c.pin_pwdn = 32;  c.pin_reset = -1; c.pin_xclk = 0;
  c.pin_sccb_sda = 26; c.pin_sccb_scl = 27;
  c.pin_d7 = 35; c.pin_d6 = 34; c.pin_d5 = 39; c.pin_d4 = 36;
  c.pin_d3 = 21; c.pin_d2 = 19; c.pin_d1 = 18; c.pin_d0 = 5;
  c.pin_vsync = 25; c.pin_href = 23; c.pin_pclk = 22;
  c.xclk_freq_hz = 20000000;
  c.ledc_timer = LEDC_TIMER_0; c.ledc_channel = LEDC_CHANNEL_0;
  c.pixel_format = PIXFORMAT_JPEG;
  c.frame_size = FRAMESIZE_SVGA;              // 800 x 600 is plenty: larger sides are scaled to 1280
  c.jpeg_quality = 12;
  c.fb_count = 1;
  c.fb_location = CAMERA_FB_IN_PSRAM;
  c.grab_mode = CAMERA_GRAB_LATEST;
  return esp_camera_init(&c) == ESP_OK;
}

// Sends one picture. Returns the HTTP status (0 when the connection failed); sets flagged and,
// on a 429, retryAfter in seconds.
int sendFrame(uint32_t n, bool& flagged, int& retryAfter) {
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) return 0;
  WiFiClientSecure tls;
  tls.setCACert(ROOT_CA);
  tls.setTimeout(60);
  if (!tls.connect(API_HOST, 443)) { esp_camera_fb_return(fb); return 0; }

  String boundary = "camly" + String(esp_random(), HEX);
  String head = "--" + boundary + "\r\n"
                "Content-Disposition: form-data; name=\"agent\"\r\n\r\n" + AGENT_ID + "\r\n"
                "--" + boundary + "\r\n"
                "Content-Disposition: form-data; name=\"image\"; filename=\"frame.jpg\"\r\n"
                "Content-Type: image/jpeg\r\n\r\n";
  String tail = "\r\n--" + boundary + "--\r\n";

  // HTTP/1.0: the answer comes back in one piece, never chunked.
  tls.printf("POST /v1/runs HTTP/1.0\r\nHost: %s\r\n", API_HOST);
  tls.printf("Authorization: Bearer %s\r\n", API_KEY);
  tls.printf("Idempotency-Key: %s-%lu\r\n", DEVICE_ID, (unsigned long)n);
  tls.printf("Content-Type: multipart/form-data; boundary=%s\r\n", boundary.c_str());
  tls.printf("Content-Length: %u\r\n\r\n", (unsigned)(head.length() + fb->len + tail.length()));
  tls.print(head);
  for (size_t i = 0; i < fb->len; i += 1024) tls.write(fb->buf + i, std::min<size_t>(1024, fb->len - i));
  tls.print(tail);
  esp_camera_fb_return(fb);

  int status = tls.readStringUntil('\n').substring(9, 12).toInt();
  while (tls.connected() || tls.available()) {
    String line = tls.readStringUntil('\n');
    if (line.startsWith("Retry-After:")) retryAfter = line.substring(12).toInt();
    if (line == "\r") break;                  // end of the headers
  }
  String body = tls.readString();
  tls.stop();

  JsonDocument run;
  if (status == 200 && !deserializeJson(run, body)) flagged = run["result"]["flagged"] | false;
  else Serial.printf("Camly answered %d: %s\n", status, body.c_str());
  return status;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  if (!startCamera()) { Serial.println("Camera failed to start"); ESP.restart(); }
}

void loop() {
  static uint32_t n = 0;
  n++;                                        // one number per picture, kept across retries
  for (int attempt = 0; attempt < 3; attempt++) {
    bool flagged = false; int retryAfter = 0;
    int status = sendFrame(n, flagged, retryAfter);
    if (status == 200) { digitalWrite(LED_PIN, flagged ? HIGH : LOW); break; }
    if (status == 429) { delay(1000UL * (retryAfter > 0 ? retryAfter : 10)); continue; }
    if (status == 0 || status >= 500) { delay(2000UL << attempt); continue; }   // never charged: retry
    Serial.println("Fix the key, the balance or the agent before sending more.");
    while (true) delay(60000);                // 401, 402, 403, 404, 422: retrying will not help
  }
  delay(EVERY_MS);
}
