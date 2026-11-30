# Connect an ESP32 to mqtty over TLS (Arduino)

This guide connects an ESP32 to the mqtty MQTT broker on port 8883 with the **PubSubClient** library, publishes a reading every 10 seconds and listens for a command.

The full sketch is in [`examples/esp32-arduino`](../examples/esp32-arduino/mqtty_esp32.ino).

## What you need

- An ESP32 board, and the Arduino IDE or PlatformIO with the ESP32 core.
- The **PubSubClient** library by Nick O'Leary (Library Manager).
- A credential from the [mqtty dashboard](https://mqtty.com/dashboard/), with access **Only its own topics** and the prefix `home/kitchen`.

## The certificate

Port 8883 is MQTT over TLS. The ESP32 must trust the broker's certificate authority: mqtty uses Let's Encrypt and serves a chain that validates against **ISRG Root X1** on its MQTT ports. Download [isrgrootx1.pem](https://letsencrypt.org/certs/isrgrootx1.pem) and paste it into the sketch. It is valid until 2035.

**Quick test without a certificate.** Replace `net.setCACert(ROOT_CA);` with `net.setInsecure();` and leave out `ROOT_CA`. The connection is still encrypted, but the board no longer checks that it is talking to mqtty, so someone on the same network could pretend to be the broker and read its password. Fine for a first try on your own Wi-Fi; use the certificate for a board that stays installed.

## The essentials

```cpp
WiFiClientSecure net;
PubSubClient mqtt(net);

net.setCACert(ROOT_CA);                       // ISRG Root X1 (or net.setInsecure(); for a quick test)
mqtt.setServer("broker.mqtty.com", 8883);
mqtt.connect("esp32-kitchen", MQTT_USER, MQTT_PASS);   // a fixed, unique client ID
mqtt.publish("home/kitchen/temp", "21.4");
mqtt.subscribe("home/kitchen/led");
```

Call `mqtt.loop()` often (every pass of `loop()`), and reconnect when `mqtt.connected()` is false. Wait a few seconds between reconnect attempts: a device that reconnects in a tight loop is blocked for a while.

## Retained messages

Publish a device's state with the retain flag, so a dashboard that connects later sees the last value at once:

```cpp
mqtt.publish("home/kitchen/led/state", "on", true);   // true = retained
```

Update the same topic as often as you like. Don't create new retained topics in a loop.

## Common errors

| `mqtt.state()` | Meaning | Fix |
|---|---|---|
| `-2` | Network or TLS failed | Check the root certificate, port 8883, and that the clock is set (some setups need NTP) |
| `4` or `5` | Bad credentials, or not allowed | Copy the username and password again; check the credential still exists and the device is not blocked (dashboard, Devices) |
| `3` | Server unavailable | All device slots of the account are in use: disconnect one |

If the board connects but messages never arrive, check that the topic starts with the credential's prefix. The dashboard shows refused messages with ⊘ and the reason.

## No MQTT library?

Send with one HTTPS request instead: see the [HTTP API](http-api.md).
