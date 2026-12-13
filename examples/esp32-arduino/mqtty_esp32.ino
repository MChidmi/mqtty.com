// ESP32 + mqtty: publish a reading every 10 s over TLS, and switch an LED from the dashboard.
// Docs: docs/esp32-arduino.md in the mqtty.com repository
// Needs the PubSubClient library (Nick O'Leary).
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "your-wifi";
const char* WIFI_PASS = "your-wifi-password";
const char* MQTT_HOST = "broker.mqtty.com";
const int   MQTT_PORT = 8883;
const char* MQTT_USER = "mq-xxxxxxxxxx";        // a credential from https://mqtty.com/dashboard/
const char* MQTT_PASS = "your-credential-password";
const char* CLIENT_ID = "esp32-kitchen";        // fixed and unique per device
const int   LED_PIN   = 2;

// ISRG Root X1 (Let's Encrypt), valid until 2035: https://letsencrypt.org/certs/isrgrootx1.pem
const char* ROOT_CA = R"PEM(
-----BEGIN CERTIFICATE-----
paste the certificate here
-----END CERTIFICATE-----
)PEM";

WiFiClientSecure net;
PubSubClient mqtt(net);
unsigned long lastSend = 0;
unsigned long lastTry = 0;

void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg;
  for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  if (String(topic) == "home/kitchen/led") {
    bool on = msg == "on";
    digitalWrite(LED_PIN, on ? HIGH : LOW);
    mqtt.publish("home/kitchen/led/state", on ? "on" : "off", true);  // retained state
  }
}

void connectMqtt() {
  if (mqtt.connected() || millis() - lastTry < 5000) return;  // never reconnect in a tight loop
  lastTry = millis();
  Serial.print("Connecting to MQTTY.com... ");
  // A last will: if the board drops off, the broker publishes "offline" for it.
  if (mqtt.connect(CLIENT_ID, MQTT_USER, MQTT_PASS, "home/kitchen/status", 1, true, "offline")) {
    Serial.println("ok");
    mqtt.publish("home/kitchen/status", "online", true);
    mqtt.subscribe("home/kitchen/led");
  } else {
    Serial.printf("failed, state %d\n", mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  net.setCACert(ROOT_CA);   // or net.setInsecure(); for a quick test: encrypted, but no check it is really mqtty
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
}

void loop() {
  connectMqtt();
  mqtt.loop();
  if (mqtt.connected() && millis() - lastSend > 10000) {
    lastSend = millis();
    float t = temperatureRead();  // the chip's own sensor: replace with yours
    mqtt.publish("home/kitchen/temp", String(t, 1).c_str());
  }
}
