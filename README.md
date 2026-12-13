# mqtty: free hosted MQTT broker for IoT, ESP32 and Home Assistant

**[MQTTY.com](https://mqtty.com)** is a hosted MQTT broker with a live dashboard. Sign up, create a credential, and your ESP32, Raspberry Pi, Home Assistant or Node-RED can publish and subscribe over TLS in two minutes. No server to install, no credit card.

This repository holds the documentation and ready-to-run examples. The service itself runs at [MQTTY.com](https://mqtty.com).

## Why MQTTY.com

- **MQTT over TLS** on port 8883, **secure WebSockets** on port 8884 (path `/mqtt`). Works with firmware that pins ISRG Root X1 (Let's Encrypt).
- **MQTT 3.1, 3.1.1 and 5**: any standard client works: PubSubClient, ESP-IDF, Tasmota, ESPHome, Home Assistant, Node-RED, MQTT.js, Paho, MQTTX, `mosquitto_pub`.
- **Private topics per account**: nobody else can see or publish to your topics.
- **Credentials per device** with their own access: full access, only the topics under a prefix, or read only.
- **Live dashboard**: devices online, every message as it arrives, retained messages, usage.
- **HTTP API** for devices and scripts that can't speak MQTT: one `POST` or `GET` publishes a message.
- **Protection built in**: a flood guard, and alerts in your dashboard when a device misbehaves.

Current limits: [MQTTY.com](https://mqtty.com).

## Quick start

1. Sign in at [MQTTY.com](https://mqtty.com) with Google or email.
2. In the [dashboard](https://mqtty.com/dashboard/), open **Credentials** and click **+ New credential**. Keep **Only its own topics** and type the start of its topics, for example `home/kitchen`.
3. Connect with the username and password:

| Setting | Value |
|---|---|
| Host | `broker.mqtty.com` |
| Port (MQTT over TLS) | `8883` |
| Port (WebSocket over TLS) | `8884`, path `/mqtt` (`wss://broker.mqtty.com:8884/mqtt`) |
| Username / password | from the credential |
| Client ID | any, but give every device its own and keep it fixed |

Try it from a computer with Mosquitto:

```sh
mosquitto_sub -h broker.mqtty.com -p 8883 --tls-use-os-certs -u USER -P PASS -t 'home/#' -v
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs -u USER -P PASS -t home/kitchen/temp -m 21.4
```

`--tls-use-os-certs` uses the certificates your computer already trusts (Mosquitto 2.0 or newer), so there is nothing to download. The message shows up live in your dashboard under **Messages**.

## Documentation

| Guide | What it covers |
|---|---|
| [Getting started](docs/getting-started.md) | Account, credentials, topics, your first message |
| [ESP32 (Arduino)](docs/esp32-arduino.md) | PubSubClient over TLS, publish and subscribe |
| [ESP8266 (Arduino)](docs/esp8266-arduino.md) | BearSSL, certificate, memory tips |
| [MicroPython](docs/micropython.md) | ESP32 and Raspberry Pi Pico W with `umqtt.simple` |
| [Python](docs/python.md) | paho-mqtt, publish and subscribe |
| [Node.js and the browser](docs/javascript.md) | MQTT.js over TLS and WebSockets |
| [Home Assistant](docs/home-assistant.md) | The MQTT integration with MQTTY.com |
| [Node-RED](docs/node-red.md) | MQTT in and out nodes |
| [Command line](docs/command-line.md) | mosquitto_pub, mosquitto_sub, MQTTX |
| [HTTP API](docs/http-api.md) | Publish with `POST` or `GET`, tokens, ESP32 and curl |
| [Topics and access](docs/topics-and-access.md) | Topic design, wildcards, credential access, retained messages |
| [Troubleshooting](docs/troubleshooting.md) | Connection refused, TLS errors, messages that don't arrive |
| [FAQ](docs/faq.md) | Common questions |

The same HTTP API reference is on the site: [mqtty.com/docs/http/](https://mqtty.com/docs/http/).

## Examples

Copy, fill in your credential, run:

- [`examples/esp32-arduino`](examples/esp32-arduino): ESP32 sensor publishing over TLS, with a command topic
- [`examples/esp8266-arduino`](examples/esp8266-arduino): the same for ESP8266
- [`examples/micropython`](examples/micropython): ESP32 or Pico W in MicroPython
- [`examples/python`](examples/python): publish and subscribe with paho-mqtt
- [`examples/nodejs`](examples/nodejs): MQTT.js
- [`examples/browser`](examples/browser): a web page that subscribes over secure WebSockets
- [`examples/http`](examples/http): curl, Python and ESP32 over the HTTP API
- [`examples/home-assistant`](examples/home-assistant): configuration snippets

## Help

- Questions and ideas: [support@mqtty.com](mailto:support@mqtty.com).
- Follow mqtty: [Instagram @mqttycom](https://www.instagram.com/mqttycom/) and [X @mqttycom](https://x.com/mqttycom).
- Found a mistake in these docs? Open an issue or a pull request.

## License

The documentation and examples in this repository are under the [MIT License](LICENSE). Use the examples in your own projects freely.
