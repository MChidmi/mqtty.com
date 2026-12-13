// ESP8266 + MQTTY.com over TLS (BearSSL). Docs: docs/esp8266-arduino.md in the mqtty.com repository
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <time.h>

const char* WIFI_SSID = "your-wifi";
const char* WIFI_PASS = "your-wifi-password";
const char* MQTT_USER = "mq-xxxxxxxxxx";
const char* MQTT_PASS = "your-credential-password";
const char* CLIENT_ID = "esp8266-hall";

// ISRG Root X1: https://letsencrypt.org/certs/isrgrootx1.pem
const char ROOT_CA[] PROGMEM = R"PEM(
-----BEGIN CERTIFICATE-----
paste the certificate here
-----END CERTIFICATE-----
)PEM";

BearSSL::X509List rootCA(ROOT_CA);
BearSSL::WiFiClientSecure net;
PubSubClient mqtt(net);
unsigned long lastSend = 0, lastTry = 0;

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  configTime(0, 0, "pool.ntp.org");               // BearSSL checks certificate dates
  while (time(nullptr) < 1700000000) delay(200);
  net.setTrustAnchors(&rootCA);   // or net.setInsecure(); for a quick test (no certificate, no clock), but no check it is really mqtty
  mqtt.setServer("broker.mqtty.com", 8883);
}

void loop() {
  if (!mqtt.connected() && millis() - lastTry > 5000) {
    lastTry = millis();
    if (mqtt.connect(CLIENT_ID, MQTT_USER, MQTT_PASS)) Serial.println("connected");
    else Serial.printf("failed, state %d\n", mqtt.state());
  }
  mqtt.loop();
  if (mqtt.connected() && millis() - lastSend > 30000) {
    lastSend = millis();
    mqtt.publish("home/hall/rssi", String(WiFi.RSSI()).c_str());
  }
}
