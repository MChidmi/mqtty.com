// ESP32: publish over the MQTTY.com HTTP API, without an MQTT library.
// Docs: docs/http-api.md in the mqtty.com repository
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

const char* WIFI_SSID = "your-wifi";
const char* WIFI_PASS = "your-wifi-password";
const char* TOKEN     = "mqh_YOUR_TOKEN";   // Dashboard → Credentials → HTTP tokens

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}

void loop() {
  WiFiClientSecure client;
  client.setInsecure();   // encrypted, no certificate check: use a CA bundle for devices you ship
  HTTPClient http;
  http.begin(client, "https://mqtty.com/api/v1/publish/home/temp");
  http.addHeader("Authorization", String("Bearer ") + TOKEN);
  int code = http.POST(String(temperatureRead(), 1));
  Serial.printf("HTTP %d\n", code);   // 200 = sent, 429 = too fast
  http.end();
  delay(60000);
}
