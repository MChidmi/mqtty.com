# Getting started with mqtty

mqtty is a hosted MQTT broker. Your devices connect to it, publish messages to topics, and subscribe to the topics they care about. This guide takes you from a new account to your first message.

## 1. Create an account

Go to [mqtty.com](https://mqtty.com) and sign in with Google or with your email. Your account comes with a private topic space: topics you publish are only visible to your own devices and dashboard.

## 2. Create a credential

A credential is the username and password a device connects with. Give each device, or each group of devices, its own.

1. Open the [dashboard](https://mqtty.com/dashboard/) and go to **Credentials**.
2. Click **+ New credential** and give it a label, like `Kitchen ESP32`.
3. Choose its access:
   - **Only its own topics**: it may publish and subscribe only under a prefix you type, like `home/kitchen`. Best for devices.
   - **Its own topics, and read everything**: writes under its prefix, reads all your topics. Good for displays.
   - **Read only**: subscribes to everything, publishes nothing. Good for dashboards and loggers.
   - **Full access**: everything in your account. Good for Home Assistant or Node-RED.
4. Click **Create** and copy the username and password. You can show the password again later on the credential's card.

## 3. Connect

| Setting | Value |
|---|---|
| Host | `broker.mqtty.com` |
| Port | `8883` (MQTT over TLS) or `8884` (WebSocket over TLS, path `/mqtt`) |
| TLS | required. The certificate is from Let's Encrypt and validates against ISRG Root X1 |
| Username / password | from the credential |
| Client ID | unique per device, and fixed (the same on every connect) |
| MQTT version | 3.1, 3.1.1 or 5 |

Plain MQTT on port 1883 is not offered: your passwords and data always travel encrypted.

## 4. Publish your first message

From any computer with Mosquitto installed:

```sh
mosquitto_pub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t home/kitchen/temp -m 21.4
```

Open **Messages** in the dashboard: the message appears live, marked ▲. Subscribe from another terminal to see it delivered:

```sh
mosquitto_sub -h broker.mqtty.com -p 8883 --tls-use-os-certs \
  -u YOUR_USER -P YOUR_PASS -t 'home/#' -v
```

`--tls-use-os-certs` uses the certificates your computer already trusts, so there is no certificate to download. It needs Mosquitto 2.0 or newer; on an older one use `--capath /etc/ssl/certs` (Linux) or `--cafile /etc/ssl/cert.pem` (macOS).

## 5. Next steps

- Connect a board: [ESP32](esp32-arduino.md), [ESP8266](esp8266-arduino.md), [MicroPython](micropython.md).
- Connect your software: [Home Assistant](home-assistant.md), [Node-RED](node-red.md), [Python](python.md), [JavaScript](javascript.md).
- No MQTT library on your device? Use the [HTTP API](http-api.md).
- Plan your topics: [Topics and access](topics-and-access.md).
