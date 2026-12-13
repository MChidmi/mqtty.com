# Connect an ESP32 to MQTTY.com over TLS (Arduino)

PubSubClient over `WiFiClientSecure` on port 8883. Full sketch: [`examples/esp32-arduino`](../examples/esp32-arduino/mqtty_esp32.ino).

## Certificate

The chain validates against **ISRG Root X1** ([isrgrootx1.pem](https://letsencrypt.org/certs/isrgrootx1.pem), valid until 2035). Paste it into the sketch as `ROOT_CA`.

`net.setInsecure()` works for a first test: still encrypted, but the broker isn't verified, so anyone on the network can impersonate it and read the password. Don't ship it.

## Connect

```cpp
WiFiClientSecure net;
PubSubClient mqtt(net);

net.setCACert(ROOT_CA);                       // ISRG Root X1 (or net.setInsecure(); for a first test)
mqtt.setServer("broker.mqtty.com", 8883);
mqtt.connect("esp32-kitchen", MQTT_USER, MQTT_PASS);   // a fixed, unique client ID
mqtt.publish("home/kitchen/temp", "21.4");
mqtt.subscribe("home/kitchen/led");
```

Call `mqtt.loop()` on every pass and reconnect when `mqtt.connected()` is false, with a few seconds' back-off: a tight reconnect loop gets the device [timed out](https://mqtty.com/docs/rules/#reconnect-loop).

[Retained](topics-and-access.md#retained-messages) state: `mqtt.publish("home/kitchen/led/state", "on", true);`. Update the same topic freely; don't mint new retained topics in a loop.

## Common errors

| `mqtt.state()` | Meaning | Fix |
|---|---|---|
| `-2` | Network or TLS | Root certificate, port 8883, clock (NTP) |
| `4`, `5` | Bad credentials or not authorized | Re-copy username and password; check the credential exists and the device isn't blocked (**Devices**) |
| `3` | Server unavailable | All device slots in use ([more](troubleshooting.md#the-device-doesnt-connect)) |

Connected but nothing arrives: the topic is probably outside the [credential's prefix](topics-and-access.md#credential-access) (⊘ in **Messages**).
