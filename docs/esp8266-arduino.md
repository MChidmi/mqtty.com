# Connect an ESP8266 to MQTTY.com over TLS (Arduino)

BearSSL needs the root certificate **and the current time** before it will verify the broker. Full sketch: [`examples/esp8266-arduino`](../examples/esp8266-arduino/mqtty_esp8266.ino).

## Connect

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

`net.setInsecure()` skips both the certificate and the clock for a first test. The broker isn't verified, so don't ship it.

## Notes

- **RAM:** TLS takes about 20 KB. Keep buffers small; avoid `String` concatenation in the loop.
- **Clock:** without NTP the certificate is "not yet valid" and `state()` returns `-2`.
- **Client ID:** two boards sharing one keep kicking each other off, and end up [timed out](https://mqtty.com/docs/rules/#reconnect-loop).
- Topics, retain and error codes: as in the [ESP32 guide](esp32-arduino.md).
