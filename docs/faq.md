# FAQ

**Is MQTTY.com free?**
Yes. There are no plans or tiers. Every account gets 20 connected devices, 20 messages a second per device and 16 KB per message. The current limits are on [MQTTY.com](https://mqtty.com).

**Which MQTT versions?**
MQTT 3.1, 3.1.1 and 5.

**Plain MQTT on 1883?**
No. TLS on 8883, or secure WebSockets on 8884 (`/mqtt`).

**Which root certificate?**
ISRG Root X1 ([isrgrootx1.pem](https://letsencrypt.org/certs/isrgrootx1.pem)). Most OSes and libraries already trust it.

**Can others see my topics?**
No. Each account has its own topic namespace.

**Does it work with Tasmota, ESPHome, Zigbee2MQTT…?**
Any standard MQTT client with TLS. See the [guides](../README.md#documentation).

**Without an MQTT library?**
The [HTTP API](http-api.md): one HTTPS `POST` or `GET` per message.

**Are messages stored?**
Only retained messages (up to 7 days) and queued messages for offline persistent sessions (up to 3 days). See the [Privacy Policy](https://mqtty.com/privacy/).

**Deleting the account?**
Dashboard → **Account**, which also exports all your data.

**Moving from HiveMQ Cloud or another broker?**
Swap host, username and password (see [Getting started](getting-started.md)). Ports 8883 / 8884 (`/mqtt`) and your topics stay the same.
