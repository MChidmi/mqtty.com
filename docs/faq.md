# FAQ

**Is mqtty free?**
Yes, free for hobby projects. The current limits are on [mqtty.com](https://mqtty.com).

**Which MQTT versions?**
MQTT 3.1, 3.1.1 and 5.

**Can I use plain MQTT on port 1883?**
No. Connections are always encrypted: MQTT over TLS on 8883, or secure WebSockets on 8884 (path `/mqtt`).

**Which certificate do I need on my device?**
ISRG Root X1 from Let's Encrypt: [letsencrypt.org/certs/isrgrootx1.pem](https://letsencrypt.org/certs/isrgrootx1.pem). Most computers and libraries trust it already.

**Can others see my topics?**
No. Every account has its own private topic space.

**Does it work with ESP32, ESP8266, Arduino, Raspberry Pi, Home Assistant, Node-RED, Tasmota, ESPHome?**
Yes: any standard MQTT client with TLS. See the [guides](../README.md#documentation).

**Can a device send without an MQTT library?**
Yes, with the [HTTP API](http-api.md): one HTTPS `POST` or `GET` per message.

**Does mqtty store my messages?**
Messages pass through to their subscribers. Only retained messages, and messages queued for offline devices with a persistent session, are kept for a while. See the [Privacy Policy](https://mqtty.com/privacy/).

**Can I delete my account?**
Yes, in the dashboard under **Account**, where you can also download all your data.

**How do I move from HiveMQ Cloud or another broker?**
Create a credential, then change the host to `broker.mqtty.com` and the username and password. Ports 8883 and 8884 (`/mqtt`) are the usual ones, and your topics stay as they are.
