# Getting started with MQTTY.com

A hosted MQTT broker, TLS only. Sign in, create a credential, connect any MQTT 3.1, 3.1.1 or 5 client.

## Connection settings

| Setting | Value |
|---|---|
| Host | `broker.mqtty.com` |
| Port | `8883` (MQTT over TLS), `8884` (WebSocket over TLS, path `/mqtt`) |
| TLS | Required. Let's Encrypt, chains to ISRG Root X1 |
| Username / password | From a [credential](#credentials) |
| Client ID | Unique per device and fixed across reconnects ([why](troubleshooting.md#the-device-doesnt-connect)) |

No plain MQTT on 1883 ([FAQ](faq.md)).

## Credentials

In the [dashboard](https://mqtty.com/dashboard/), **Credentials → + New credential**. One per device or group of devices. [Access](topics-and-access.md#credential-access):

| Access | Use it for |
|---|---|
| **Only its own topics** (a prefix, like `home/kitchen`) | Devices |
| **Its own topics, and read everything** | Displays |
| **Read only** | Dashboards, loggers |
| **Full access** | Home Assistant, Node-RED |

The password can be shown again on the credential's card. Topics are [private to your account](topics-and-access.md#private-topic-space): no username prefix needed.

## First message

```sh
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/temp -m 21.4

mosquitto_sub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t 'home/#' -v
```

It shows up live under **Messages** in the dashboard. `--tls-use-os-certs` needs Mosquitto 2.0+; on older versions use `--capath /etc/ssl/certs` (Linux) or `--cafile /etc/ssl/cert.pem` (macOS).

## Next

- Boards: [ESP32](esp32-arduino.md), [ESP8266](esp8266-arduino.md), [MicroPython](micropython.md).
- Software: [Home Assistant](home-assistant.md), [Node-RED](node-red.md), [Python](python.md), [JavaScript](javascript.md).
- No MQTT client: [HTTP API](http-api.md).
- Topic layout and access: [Topics and access](topics-and-access.md).
