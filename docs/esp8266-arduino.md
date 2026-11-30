# Connect an ESP8266 to mqtty over TLS (Arduino)

The ESP8266 uses BearSSL for TLS. It needs the root certificate **and the current time** to check the broker's certificate.

The full sketch is in [`examples/esp8266-arduino`](../examples/esp8266-arduino/mqtty_esp8266.ino).

## The essentials

```cpp
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <time.h>

BearSSL::X509List rootCA(ROOT_CA);   // ISRG Root X1
BearSSL::WiFiClientSecure net;
PubSubClient mqtt(net);

configTime(0, 0, "pool.ntp.org");    // BearSSL checks dates: set the clock first
while (time(nullptr) < 1700000000) delay(200);
net.setTrustAnchors(&rootCA);
mqtt.setServer("broker.mqtty.com", 8883);
mqtt.connect("esp8266-hall", MQTT_USER, MQTT_PASS);
```

**Quick test without a certificate.** Replace `net.setTrustAnchors(&rootCA);` with `net.setInsecure();`: no certificate and no clock needed. The connection is still encrypted, but the board no longer checks that it is talking to mqtty, so someone on the same network could pretend to be the broker and read its password. Use the certificate for a board that stays installed.

## Tips

- **Memory**: TLS takes about 20 KB of RAM on an ESP8266. Keep other buffers small, and avoid `String` concatenation in the loop.
- **Clock**: without NTP the certificate looks "not yet valid" and the connection fails with `state() = -2`.
- **Client ID**: fixed and unique per board. Two boards with the same ID keep disconnecting each other.
- Everything else (topics, retained messages, errors) is as in the [ESP32 guide](esp32-arduino.md).
